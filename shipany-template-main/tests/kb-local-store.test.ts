import { promises as fs } from 'fs';
import os from 'os';
import path from 'path';
import { afterEach, beforeEach, describe, expect, it, vi } from 'vitest';

import { kbDocument } from '../src/config/db/schema';
import { getUuid } from '../src/shared/lib/hash';
import { saveMarkdownToLocalStore } from '../src/shared/services/kb-local-store';

vi.mock('../src/shared/lib/hash', async (importOriginal) => {
  const actual = await importOriginal<typeof import('../src/shared/lib/hash')>();
  return {
    ...actual,
    getUuid: vi.fn(actual.getUuid),
  };
});

describe('saveMarkdownToLocalStore', () => {
  let tempDir: string;

  beforeEach(async () => {
    tempDir = await fs.mkdtemp(path.join(os.tmpdir(), 'kb-store-'));
  });

  afterEach(async () => {
    vi.restoreAllMocks();
    await fs.rm(tempDir, { recursive: true, force: true });
  });

  it('writes markdown file and creates db record', async () => {
    vi.mocked(getUuid).mockReturnValue('doc-123');
    const file = new File(['# Title'], 'note.md', { type: 'text/markdown' });

    const returning = vi.fn().mockResolvedValue([
      {
        id: 'doc-123',
        filename: 'note.md',
        storageKey: 'kb/doc-123.md',
        status: 'uploaded',
        createdAt: new Date(),
        updatedAt: new Date(),
      },
    ]);
    const values = vi.fn().mockReturnValue({ returning });
    const insert = vi.fn().mockReturnValue({ values });
    const mockDb = { insert } as any;

    const document = await saveMarkdownToLocalStore(file, {
      storageDir: tempDir,
      database: mockDb,
    });

    expect(insert).toHaveBeenCalledWith(kbDocument);
    expect(values).toHaveBeenCalledWith(
      expect.objectContaining({
        id: 'doc-123',
        filename: 'note.md',
        storageKey: 'kb/doc-123.md',
        status: 'uploaded',
      })
    );
    expect(document.id).toBe('doc-123');

    const storedContent = await fs.readFile(
      path.join(tempDir, 'kb', 'doc-123.md'),
      'utf8'
    );
    expect(storedContent).toBe('# Title');
  });

  it('rejects non-markdown files', async () => {
    const file = new File(['hello'], 'note.txt', { type: 'text/plain' });

    await expect(
      saveMarkdownToLocalStore(file, {
        storageDir: tempDir,
      })
    ).rejects.toThrow('Only .md files are allowed');
  });
});
