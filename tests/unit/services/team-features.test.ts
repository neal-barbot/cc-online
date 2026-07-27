import { EventEmitter } from 'events';
import { beforeEach, describe, expect, it, vi } from 'vitest';

import { PermissionTracker } from '@/services/permission-tracker.js';
import { RuntimeSessionService } from '@/services/runtime-session-service.js';
import { UsageStatsService } from '@/services/usage-stats-service.js';

vi.mock('@/services/logger.js', () => {
  const noop = { debug: vi.fn(), info: vi.fn(), warn: vi.fn(), error: vi.fn() };
  return {
    createLogger: vi.fn(() => noop),
    logger: noop,
  };
});

describe('Team permission policy', () => {
  let tracker: PermissionTracker;

  beforeEach(() => {
    tracker = new PermissionTracker();
  });

  it('auto-approves tools allowed by policy', () => {
    tracker.setPolicy({ autoApproveTools: ['Read'] });
    const request = tracker.addPermissionRequest('Read', { file_path: '/x' }, 'stream-1');
    expect(request.status).toBe('approved');
  });

  it('auto-denies tools blocked by policy, deny wins over approve', () => {
    tracker.setPolicy({ autoApproveTools: ['Bash'], autoDenyTools: ['Bash'] });
    const request = tracker.addPermissionRequest('Bash', { command: 'rm -rf /' }, 'stream-1');
    expect(request.status).toBe('denied');
    expect(request.denyReason).toMatch(/team policy/);
  });

  it('leaves unlisted tools pending for human review', () => {
    tracker.setPolicy({ autoApproveTools: ['Read'] });
    const request = tracker.addPermissionRequest('Write', { file_path: '/x' }, 'stream-1');
    expect(request.status).toBe('pending');
  });
});

describe('Usage stats and quotas', () => {
  let usage: UsageStatsService;

  beforeEach(() => {
    usage = new UsageStatsService(':memory:');
  });

  it('counts session starts per user per day', () => {
    usage.recordSessionStart('user-a', 's1');
    usage.recordSessionStart('user-a', 's2');
    usage.recordSessionStart('user-b', 's3');

    expect(usage.countSessionsToday('user-a')).toBe(2);
    expect(usage.countSessionsToday('user-b')).toBe(1);
    expect(usage.countSessionsToday('user-c')).toBe(0);
  });

  it('aggregates summaries per user', () => {
    usage.recordSessionStart('user-a', 's1');
    usage.recordSessionStart('user-b', 's2');

    const all = usage.getSummaries();
    expect(all.length).toBe(2);

    const own = usage.getSummaries('user-a');
    expect(own.length).toBe(1);
    expect(own[0].userId).toBe('user-a');
    expect(own[0].sessionsStarted).toBe(1);
  });
});

describe('RuntimeSessionService quotas and sharing', () => {
  let processManager: EventEmitter & {
    startConversation: ReturnType<typeof vi.fn>;
    stopConversation: ReturnType<typeof vi.fn>;
  };
  let usage: UsageStatsService;
  let service: RuntimeSessionService;
  let sessionCounter: number;

  beforeEach(() => {
    sessionCounter = 0;
    processManager = Object.assign(new EventEmitter(), {
      startConversation: vi.fn().mockImplementation(async () => ({
        streamingId: `stream-${++sessionCounter}`,
        systemInit: {
          session_id: `session-${sessionCounter}`,
          cwd: '/tmp/ws',
          tools: [],
          mcp_servers: [],
          model: 'claude',
          permissionMode: 'default',
          apiKeySource: 'env',
        },
      })),
      stopConversation: vi.fn().mockResolvedValue(true),
    });
    usage = new UsageStatsService(':memory:');
    service = new RuntimeSessionService(
      processManager as any,
      { registerActiveSession: vi.fn(), unregisterActiveSession: vi.fn() } as any,
      {
        prepareWorkspace: vi.fn().mockResolvedValue('/tmp/ws'),
        cleanupWorkspace: vi.fn().mockResolvedValue(undefined),
      } as any,
      { sessionTimeoutMs: 10000, getDailyQuota: () => 2 },
      undefined,
      usage
    );
  });

  it('enforces the daily session quota', async () => {
    await service.startSession({ userId: 'user-a', question: 'q1', documents: [] });
    await service.stopSession('session-1');
    await service.startSession({ userId: 'user-a', question: 'q2', documents: [] });
    await service.stopSession('session-2');

    await expect(
      service.startSession({ userId: 'user-a', question: 'q3', documents: [] })
    ).rejects.toThrow(/Daily session limit/);
  });

  it('marks sessions shared and exposes the flag', async () => {
    await service.startSession({ userId: 'user-a', question: 'q1', documents: [] });

    expect(service.getSession('session-1')?.shared).toBe(false);
    expect(service.setShared('session-1', true)).toBe(true);
    expect(service.getSession('session-1')?.shared).toBe(true);
    expect(service.setShared('missing', true)).toBe(false);
  });

  it('records usage on session start', async () => {
    await service.startSession({ userId: 'user-a', question: 'q1', documents: [] });
    expect(usage.countSessionsToday('user-a')).toBe(1);
  });
});
