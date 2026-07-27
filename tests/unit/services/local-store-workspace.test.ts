import { promises as fs } from 'fs';
import os from 'os';
import path from 'path';
import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest';

import { LocalStoreService } from '@/services/local-store-service.js';

vi.mock('@/services/logger.js', () => ({
  createLogger: vi.fn(() => ({
    debug: vi.fn(),
    warn: vi.fn(),
    error: vi.fn(),
  })),
}));

describe('LocalStoreService per-user workspaces', () => {
  let tempRoot: string;
  let storageRoot: string;
  let workspaceRoot: string;
  let service: LocalStoreService;

  beforeEach(async () => {
    tempRoot = await fs.mkdtemp(path.join(os.tmpdir(), 'cui-workspace-test-'));
    storageRoot = path.join(tempRoot, 'store');
    workspaceRoot = path.join(tempRoot, 'workspaces');
    await fs.mkdir(storageRoot, { recursive: true });
    await fs.writeFile(path.join(storageRoot, 'doc.md'), '# hello');
    service = new LocalStoreService({ storageRoot, workspaceRoot });
  });

  afterEach(async () => {
    await fs.rm(tempRoot, { recursive: true, force: true });
  });

  it('creates workspaces under the user directory', async () => {
    const workspacePath = await service.prepareWorkspace(
      'session-1',
      [{ storageKey: 'doc.md' }],
      'user-1'
    );

    expect(workspacePath).toBe(path.join(workspaceRoot, 'user-1', 'session-1'));
    const copied = await fs.readFile(path.join(workspacePath, 'kb', 'doc.md'), 'utf-8');
    expect(copied).toBe('# hello');
  });

  it('keeps different users in different jails', async () => {
    const a = await service.prepareWorkspace('s1', [], 'user-a');
    const b = await service.prepareWorkspace('s1', [], 'user-b');

    expect(a).not.toBe(b);
    expect(service.isInsideUserWorkspace(a, 'user-a')).toBe(true);
    expect(service.isInsideUserWorkspace(a, 'user-b')).toBe(false);
  });

  it('sanitizes hostile user ids instead of escaping the root', async () => {
    const workspacePath = await service.prepareWorkspace('s1', [], 'user/../../x');

    expect(workspacePath.startsWith(path.resolve(workspaceRoot) + path.sep)).toBe(true);
  });

  it('removes workspaces on cleanup', async () => {
    const workspacePath = await service.prepareWorkspace('s1', [], 'user-1');
    await service.cleanupWorkspace(workspacePath);

    await expect(fs.access(workspacePath)).rejects.toThrow();
  });

  it('refuses to clean paths outside the workspace root', async () => {
    await expect(service.cleanupWorkspace(storageRoot)).rejects.toThrow(/outside workspace root/);
  });
});
