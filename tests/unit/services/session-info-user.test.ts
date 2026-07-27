import { beforeEach, describe, expect, it, vi } from 'vitest';

import { SessionInfoService } from '@/services/session-info-service.js';

vi.mock('@/services/logger.js', () => ({
  createLogger: vi.fn(() => ({
    debug: vi.fn(),
    info: vi.fn(),
    warn: vi.fn(),
    error: vi.fn(),
  })),
}));

describe('SessionInfoService user ownership', () => {
  let service: SessionInfoService;

  beforeEach(async () => {
    SessionInfoService.resetInstance();
    service = new SessionInfoService(':memory:');
    await service.initialize();
  });

  it('defaults user_id to empty string', async () => {
    const info = await service.getSessionInfo('session-1');
    expect(info.user_id).toBe('');
  });

  it('stores and returns the owning user', async () => {
    await service.updateSessionInfo('session-1', { user_id: 'user-42' });
    const info = await service.getSessionInfo('session-1');
    expect(info.user_id).toBe('user-42');
  });

  it('filters sessions by user', async () => {
    await service.updateSessionInfo('session-a', { user_id: 'user-a' });
    await service.updateSessionInfo('session-b', { user_id: 'user-b' });
    await service.updateSessionInfo('session-c', { user_id: 'user-a' });

    const forUserA = await service.getAllSessionInfo('user-a');
    expect(Object.keys(forUserA).sort()).toEqual(['session-a', 'session-c']);

    const all = await service.getAllSessionInfo();
    expect(Object.keys(all).length).toBe(3);
  });

  it('preserves user_id across unrelated updates', async () => {
    await service.updateSessionInfo('session-1', { user_id: 'user-42' });
    await service.updateSessionInfo('session-1', { custom_name: 'renamed' });

    const info = await service.getSessionInfo('session-1');
    expect(info.custom_name).toBe('renamed');
    expect(info.user_id).toBe('user-42');
  });
});
