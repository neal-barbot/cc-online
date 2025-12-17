import { EventEmitter } from 'events';
import { v4 as uuidv4 } from 'uuid';

import { ClaudeProcessManager } from './claude-process-manager.js';
import { ConversationStatusManager } from './conversation-status-manager.js';
import { LocalStoreService, LocalDocument } from './local-store-service.js';
import { createLogger, type Logger } from './logger.js';

export interface StartRuntimeSessionRequest {
  userId: string;
  question: string;
  documents: LocalDocument[];
}

interface RuntimeSession {
  sessionId: string;
  streamingId: string;
  userId: string;
}

interface RuntimeSessionOptions {
  globalLimit: number;
  perUserLimit: number;
  sessionTimeoutMs: number;
  allowedTools: string[];
  disallowedTools: string[];
  systemPrompt: string;
}

export class RuntimeSessionService extends EventEmitter {
  private processManager: ClaudeProcessManager;
  private conversationStatusManager: ConversationStatusManager;
  private localStoreService: LocalStoreService;
  private options: RuntimeSessionOptions;
  private logger: Logger;

  private sessionToStreaming = new Map<string, RuntimeSession>();
  private streamingToSession = new Map<string, string>();
  private sessionTimers = new Map<string, NodeJS.Timeout>();
  private userSessions = new Map<string, string>();

  constructor(
    processManager: ClaudeProcessManager,
    conversationStatusManager: ConversationStatusManager,
    localStoreService: LocalStoreService,
    options?: Partial<RuntimeSessionOptions>
  ) {
    super();
    this.processManager = processManager;
    this.conversationStatusManager = conversationStatusManager;
    this.localStoreService = localStoreService;
    this.logger = createLogger('RuntimeSessionService');

    this.options = {
      globalLimit: 20,
      perUserLimit: 1,
      sessionTimeoutMs: 120_000,
      allowedTools: ['Read', 'Grep', 'Glob', 'LS'],
      disallowedTools: [
        'Write',
        'Edit',
        'Run',
        'Execute',
        'Search',
        'Install',
        'Delete',
      ],
      systemPrompt:
        'You are a read-only runtime. Use only knowledge base markdown files under kb/. Do not write to disk, do not execute code, and do not access the network. Answer concisely based solely on the provided kb content.',
      ...options,
    };

    this.processManager.on('process-closed', ({ streamingId }) =>
      this.handleProcessClosed(streamingId)
    );
  }

  getStreamingId(sessionId: string): string | undefined {
    return this.sessionToStreaming.get(sessionId)?.streamingId;
  }

  getActiveSessionCount(): number {
    return this.sessionToStreaming.size;
  }

  async startSession(
    request: StartRuntimeSessionRequest
  ): Promise<{ sessionId: string; streamingId: string }> {
    this.ensureLimits(request.userId);

    const workspaceId = uuidv4();
    const workspacePath = await this.localStoreService.prepareWorkspace(
      workspaceId,
      request.documents || []
    );

    const { streamingId, systemInit } =
      await this.processManager.startConversation({
        workingDirectory: workspacePath,
        initialPrompt: request.question,
        allowedTools: this.options.allowedTools,
        disallowedTools: this.options.disallowedTools,
        systemPrompt: this.options.systemPrompt,
        permissionMode: 'default',
      });

    const sessionId = systemInit.session_id;
    this.registerSession({
      sessionId,
      streamingId,
      userId: request.userId,
    });

    this.conversationStatusManager.registerActiveSession(streamingId, sessionId, {
      initialPrompt: request.question,
      workingDirectory: workspacePath,
      model: systemInit.model,
    });

    const timer = setTimeout(() => {
      this.stopSession(sessionId).catch((error) => {
        this.logger.error('Failed to stop session on timeout', error, {
          sessionId,
        });
      });
    }, this.options.sessionTimeoutMs);

    this.sessionTimers.set(sessionId, timer);

    return { sessionId, streamingId };
  }

  async stopSession(sessionId: string): Promise<boolean> {
    const runtimeSession = this.sessionToStreaming.get(sessionId);
    if (!runtimeSession) {
      return false;
    }

    this.logger.debug('Stopping runtime session', {
      sessionId,
      streamingId: runtimeSession.streamingId,
    });

    try {
      await this.processManager.stopConversation(runtimeSession.streamingId);
    } catch (error) {
      this.logger.error('Failed to stop conversation', error, {
        sessionId,
        streamingId: runtimeSession.streamingId,
      });
    } finally {
      this.conversationStatusManager.unregisterActiveSession(
        runtimeSession.streamingId
      );
      this.cleanupSession(sessionId);
    }

    return true;
  }

  private registerSession(session: RuntimeSession) {
    this.sessionToStreaming.set(session.sessionId, session);
    this.streamingToSession.set(session.streamingId, session.sessionId);
    this.userSessions.set(session.userId, session.sessionId);
  }

  private cleanupSession(sessionId: string): void {
    const session = this.sessionToStreaming.get(sessionId);
    if (session) {
      this.streamingToSession.delete(session.streamingId);
      this.userSessions.delete(session.userId);
    }
    this.sessionToStreaming.delete(sessionId);

    const timer = this.sessionTimers.get(sessionId);
    if (timer) {
      clearTimeout(timer);
      this.sessionTimers.delete(sessionId);
    }
  }

  private ensureLimits(userId: string) {
    if (this.userSessions.has(userId)) {
      const existingSession = this.userSessions.get(userId);
      throw new Error(
        `User already has an active session (${existingSession})`
      );
    }

    if (this.sessionToStreaming.size >= this.options.globalLimit) {
      throw new Error('Global session limit reached');
    }
  }

  private handleProcessClosed(streamingId: string) {
    const sessionId = this.streamingToSession.get(streamingId);
    if (!sessionId) {
      return;
    }
    this.logger.debug('Cleaning up session after process closed', {
      sessionId,
      streamingId,
    });
    this.cleanupSession(sessionId);
  }
}
