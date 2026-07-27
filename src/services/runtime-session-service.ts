import { EventEmitter } from 'events';
import { v4 as uuidv4 } from 'uuid';

import { ClaudeProcessManager } from './claude-process-manager.js';
import { ConversationStatusManager } from './conversation-status-manager.js';
import { LocalStoreService, LocalDocument } from './local-store-service.js';
import { SessionInfoService } from './session-info-service.js';
import { UsageStatsService } from './usage-stats-service.js';
import { createLogger, type Logger } from './logger.js';

export interface StartRuntimeSessionRequest {
  userId: string;
  question: string;
  documents: LocalDocument[];
}

export interface RuntimeSession {
  sessionId: string;
  streamingId: string;
  userId: string;
  workspacePath: string;
  /** Shared sessions may be observed (read-only) by other team members */
  shared: boolean;
}

interface RuntimeSessionOptions {
  globalLimit: number;
  perUserLimit: number;
  sessionTimeoutMs: number;
  allowedTools: string[];
  disallowedTools: string[];
  systemPrompt: string;
  /** Live view of the team daily-quota setting; undefined/0 = unlimited */
  getDailyQuota?: () => number | undefined;
}

export class RuntimeSessionService extends EventEmitter {
  private processManager: ClaudeProcessManager;
  private conversationStatusManager: ConversationStatusManager;
  private localStoreService: LocalStoreService;
  private sessionInfoService?: SessionInfoService;
  private usageStatsService?: UsageStatsService;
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
    options?: Partial<RuntimeSessionOptions>,
    sessionInfoService?: SessionInfoService,
    usageStatsService?: UsageStatsService
  ) {
    super();
    this.processManager = processManager;
    this.conversationStatusManager = conversationStatusManager;
    this.localStoreService = localStoreService;
    this.sessionInfoService = sessionInfoService;
    this.usageStatsService = usageStatsService;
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

  getSession(sessionId: string): RuntimeSession | undefined {
    return this.sessionToStreaming.get(sessionId);
  }

  getOwnerByStreamingId(streamingId: string): string | undefined {
    const sessionId = this.streamingToSession.get(streamingId);
    if (!sessionId) {
      return undefined;
    }
    return this.sessionToStreaming.get(sessionId)?.userId;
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
      request.documents || [],
      request.userId
    );

    const { streamingId, systemInit } =
      await this.processManager.startConversation({
        workingDirectory: workspacePath,
        initialPrompt: request.question,
        allowedTools: this.options.allowedTools,
        disallowedTools: this.options.disallowedTools,
        systemPrompt: this.options.systemPrompt,
        permissionMode: 'default',
        userId: request.userId,
      });

    const sessionId = systemInit.session_id;
    this.registerSession({
      sessionId,
      streamingId,
      userId: request.userId,
      workspacePath,
      shared: false,
    });

    try {
      this.usageStatsService?.recordSessionStart(request.userId, sessionId);
    } catch (error) {
      this.logger.warn('Failed to record usage event', {
        sessionId,
        error: error instanceof Error ? error.message : String(error),
      });
    }

    if (this.sessionInfoService) {
      try {
        await this.sessionInfoService.updateSessionInfo(sessionId, {
          user_id: request.userId,
        });
      } catch (error) {
        this.logger.error('Failed to record session owner', error, {
          sessionId,
          userId: request.userId,
        });
      }
    }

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
      this.localStoreService
        .cleanupWorkspace(session.workspacePath)
        .catch((error) => {
          this.logger.warn('Failed to clean up workspace', {
            sessionId,
            workspacePath: session.workspacePath,
            error: error instanceof Error ? error.message : String(error),
          });
        });
    }
    this.sessionToStreaming.delete(sessionId);

    const timer = this.sessionTimers.get(sessionId);
    if (timer) {
      clearTimeout(timer);
      this.sessionTimers.delete(sessionId);
    }
  }

  /**
   * Mark a session as shared (observable by other team members) or private.
   */
  setShared(sessionId: string, shared: boolean): boolean {
    const session = this.sessionToStreaming.get(sessionId);
    if (!session) {
      return false;
    }
    this.sessionToStreaming.set(sessionId, { ...session, shared });
    return true;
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

    const quota = this.options.getDailyQuota?.();
    if (quota && quota > 0 && this.usageStatsService) {
      const usedToday = this.usageStatsService.countSessionsToday(userId);
      if (usedToday >= quota) {
        throw new Error(`Daily session limit reached (${usedToday}/${quota})`);
      }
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
