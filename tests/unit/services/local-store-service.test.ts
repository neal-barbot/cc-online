import { promises as fs } from 'fs';
import os from 'os';
import path from 'path';
import { afterEach, beforeEach, describe, expect, it } from 'vitest';

import { LocalStoreService } from '@/services/local-store-service.js';

describe('LocalStoreService', () => {
  let storageRoot: string;
  let workspaceRoot: string;

  beforeEach(async () => {
    storageRoot = await fs.mkdtemp(path.join(os.tmpdir(), 'kb-store-'));
    workspaceRoot = await fs.mkdtemp(path.join(os.tmpdir(), 'workspace-'));
  });

  afterEach(async () => {
    await fs.rm(storageRoot, { recursive: true, force: true });
    await fs.rm(workspaceRoot, { recursive: true, force: true });
  });

  it('copies markdown files into session workspace', async () => {
    const sourcePath = path.join(storageRoot, 'kb', 'doc.md');
    await fs.mkdir(path.dirname(sourcePath), { recursive: true });
    await fs.writeFile(sourcePath, '# Hello KB');

    const service = new LocalStoreService({ storageRoot, workspaceRoot });
    const workspace = await service.prepareWorkspace('session-1', [
      { storageKey: 'kb/doc.md', filename: 'note.md' },
    ]);

    const copiedPath = path.join(workspace, 'kb', 'note.md');
    const content = await fs.readFile(copiedPath, 'utf8');
    expect(content).toBe('# Hello KB');
  });

  it('rejects non-markdown sources', async () => {
    const sourcePath = path.join(storageRoot, 'kb', 'doc.txt');
    await fs.mkdir(path.dirname(sourcePath), { recursive: true });
    await fs.writeFile(sourcePath, 'plain text');

    const service = new LocalStoreService({ storageRoot, workspaceRoot });

    await expect(
      service.prepareWorkspace('session-1', [
        { storageKey: 'kb/doc.txt', filename: 'note.txt' },
      ])
    ).rejects.toThrow('Only markdown files are supported');
  });

  it('prevents path traversal in storageKey', async () => {
    const service = new LocalStoreService({ storageRoot, workspaceRoot });

    await expect(
      service.prepareWorkspace('session-1', [
        { storageKey: '../secret.md', filename: 'note.md' },
      ])
    ).rejects.toThrow('storageKey');
  });
});
