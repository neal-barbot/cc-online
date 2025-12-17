import { promises as fs } from 'fs';
import path from 'path';

import { envConfigs } from '@/config';
import { getUuid } from '@/shared/lib/hash';
import {
  createKbDocument,
  KbDocument,
  NewKbDocument,
} from '@/shared/models/kb_document';

type DbClient = Parameters<typeof createKbDocument>[1];

const DEFAULT_STORE_DIR =
  envConfigs.local_kb_store_dir || path.join(process.cwd(), 'local-kb-store');

function assertMarkdown(file: File) {
  const filename = file.name || '';
  if (!filename.toLowerCase().endsWith('.md')) {
    throw new Error('Only .md files are allowed');
  }
}

export async function saveMarkdownToLocalStore(
  file: File,
  options: { storageDir?: string; database?: DbClient } = {}
): Promise<KbDocument> {
  if (!file) {
    throw new Error('File is required');
  }

  assertMarkdown(file);

  const storageDir = options.storageDir || DEFAULT_STORE_DIR;
  const documentId = getUuid();
  const storageKey = `kb/${documentId}.md`;
  const targetPath = path.join(storageDir, storageKey);

  await fs.mkdir(path.dirname(targetPath), { recursive: true });

  const buffer = Buffer.from(await file.arrayBuffer());
  await fs.writeFile(targetPath, buffer);

  const now = new Date();
  const newDocument: NewKbDocument = {
    id: documentId,
    filename: file.name,
    storageKey,
    status: 'uploaded',
    createdAt: now,
    updatedAt: now,
  };

  const document = await createKbDocument(
    newDocument,
    options.database ?? undefined
  );

  return document;
}
