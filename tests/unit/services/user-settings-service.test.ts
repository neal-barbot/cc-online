import { promises as fs } from 'fs';
import os from 'os';
import path from 'path';
import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest';

import { UserSettingsService } from '@/services/user-settings-service.js';

vi.mock('@/services/logger.js', () => ({
  createLogger: vi.fn(() => ({
    debug: vi.fn(),
    warn: vi.fn(),
    error: vi.fn(),
  })),
}));

describe('UserSettingsService', () => {
  let baseDir: string;
  let service: UserSettingsService;

  beforeEach(async () => {
    baseDir = await fs.mkdtemp(path.join(os.tmpdir(), 'cui-users-test-'));
    service = new UserSettingsService(baseDir);
  });

  afterEach(async () => {
    await fs.rm(baseDir, { recursive: true, force: true });
  });

  it('creates isolated claude config dirs per user', async () => {
    const dirA = await service.ensureClaudeConfigDir('user-a');
    const dirB = await service.ensureClaudeConfigDir('user-b');

    expect(dirA).toBe(path.join(baseDir, 'user-a', 'claude'));
    expect(dirA).not.toBe(dirB);
    await expect(fs.access(dirA)).resolves.toBeUndefined();
  });

  it('sanitizes hostile user ids', () => {
    const dir = service.getUserDataDir('a/../../etc');
    expect(dir.startsWith(path.resolve(baseDir) + path.sep)).toBe(true);
  });

  it('returns only provider env keys from user config', async () => {
    const userDir = path.join(baseDir, 'user-a');
    await fs.mkdir(userDir, { recursive: true });
    await fs.writeFile(
      path.join(userDir, 'config.json'),
      JSON.stringify({
        env: {
          ANTHROPIC_API_KEY: 'sk-user-key',
          CLAUDE_CODE_USE_BEDROCK: '1',
          PATH: '/evil/bin',
          GOOGLE_API_KEY: 'other',
        },
      })
    );

    const env = await service.getUserEnvOverrides('user-a');
    expect(env).toEqual({
      ANTHROPIC_API_KEY: 'sk-user-key',
      CLAUDE_CODE_USE_BEDROCK: '1',
    });
  });

  it('returns empty overrides when config is missing or invalid', async () => {
    expect(await service.getUserEnvOverrides('nobody')).toEqual({});

    const userDir = path.join(baseDir, 'user-bad');
    await fs.mkdir(userDir, { recursive: true });
    await fs.writeFile(path.join(userDir, 'config.json'), 'not-json');
    expect(await service.getUserEnvOverrides('user-bad')).toEqual({});
  });
});
