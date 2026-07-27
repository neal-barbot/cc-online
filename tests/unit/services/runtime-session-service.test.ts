import { EventEmitter } from 'events';
import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest';

import { ConversationStatusManager } from '@/services/conversation-status-manager.js';
import { LocalStoreService } from '@/services/local-store-service.js';
import { RuntimeSessionService } from '@/services/runtime-session-service.js';

vi.mock('@/services/logger.js');

describe('RuntimeSessionService', () => {
  let processManager: EventEmitter & {
    startConversation: ReturnType<typeof vi.fn>;
    stopConversation: ReturnType<typeof vi.fn>;
  };
  let localStoreService: vi.Mocked<LocalStoreService>;
  let conversationStatusManager: vi.Mocked<ConversationStatusManager>;
  let service: RuntimeSessionService;

  beforeEach(() => {
    processManager = Object.assign(new EventEmitter(), {
      startConversation: vi.fn(),
      stopConversation: vi.fn(),
    });
    localStoreService = {
      prepareWorkspace: vi.fn(),
      cleanupWorkspace: vi.fn().mockResolvedValue(undefined),
    } as any;
    conversationStatusManager = {
      registerActiveSession: vi.fn(),
      unregisterActiveSession: vi.fn(),
    } as any;

    service = new RuntimeSessionService(
      processManager as any,
      conversationStatusManager as any,
      localStoreService,
      { sessionTimeoutMs: 10000 }
    );

    localStoreService.prepareWorkspace.mockResolvedValue('/tmp/workspace');
    processManager.startConversation.mockResolvedValue({
      streamingId: 'stream-1',
      systemInit: {
        session_id: 'session-1',
        cwd: '/tmp/workspace',
        tools: [],
        mcp_servers: [],
        model: 'claude',
        permissionMode: 'default',
        apiKeySource: 'env',
      },
    });
    processManager.stopConversation.mockResolvedValue(true);
  });

  afterEach(() => {
    vi.clearAllTimers();
  });

  it('starts a session and registers mappings', async () => {
    const result = await service.startSession({
      userId: 'user-1',
      question: 'What is KB?',
      documents: [],
    });

    expect(localStoreService.prepareWorkspace).toHaveBeenCalled();
    expect(processManager.startConversation).toHaveBeenCalledWith(
      expect.objectContaining({
        workingDirectory: '/tmp/workspace',
        allowedTools: expect.arrayContaining(['Read', 'Grep', 'Glob', 'LS']),
        systemPrompt: expect.stringContaining('kb'),
      })
    );
    expect(result.sessionId).toBe('session-1');
    expect(service.getStreamingId('session-1')).toBe('stream-1');
    expect(conversationStatusManager.registerActiveSession).toHaveBeenCalledWith(
      'stream-1',
      'session-1',
      expect.objectContaining({ workingDirectory: '/tmp/workspace' })
    );
  });

  it('enforces per-user session limit', async () => {
    await service.startSession({
      userId: 'user-1',
      question: 'first',
      documents: [],
    });

    await expect(
      service.startSession({
        userId: 'user-1',
        question: 'second',
        documents: [],
      })
    ).rejects.toThrow(/active session/);
  });

  it('stops a session and cleans mappings', async () => {
    await service.startSession({
      userId: 'user-1',
      question: 'first',
      documents: [],
    });

    const stopped = await service.stopSession('session-1');

    expect(stopped).toBe(true);
    expect(processManager.stopConversation).toHaveBeenCalledWith('stream-1');
    expect(conversationStatusManager.unregisterActiveSession).toHaveBeenCalledWith(
      'stream-1'
    );
    expect(service.getStreamingId('session-1')).toBeUndefined();
  });

  it('cleans up when process closes externally', async () => {
    await service.startSession({
      userId: 'user-1',
      question: 'first',
      documents: [],
    });

    processManager.emit('process-closed', { streamingId: 'stream-1' });

    expect(service.getStreamingId('session-1')).toBeUndefined();
  });
});
