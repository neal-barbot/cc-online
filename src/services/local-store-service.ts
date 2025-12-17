import { promises as fs } from 'fs';
import path from 'path';

import { createLogger, type Logger } from './logger.js';

export interface LocalDocument {
  storageKey: string;
  filename?: string;
}

/**
 * Handles preparing workspaces by copying markdown documents from a local store
 */
export class LocalStoreService {
  private storageRoot: string;
  private workspaceRoot: string;
  private logger: Logger;

  constructor(options?: { storageRoot?: string; workspaceRoot?: string }) {
    this.storageRoot =
      options?.storageRoot ||
      process.env.LOCAL_KB_STORE_DIR ||
      path.join(process.cwd(), 'local-kb-store');
    this.workspaceRoot =
      options?.workspaceRoot ||
      process.env.WORKSPACE_ROOT ||
      '/tmp/cui-runtime';
    this.logger = createLogger('LocalStoreService');
  }

  /**
   * Copy provided markdown documents into a session workspace under kb/
   */
  async prepareWorkspace(
    sessionId: string,
    documents: LocalDocument[]
  ): Promise<string> {
    const workspacePath = path.join(this.workspaceRoot, sessionId);
    const kbPath = path.join(workspacePath, 'kb');

    await fs.mkdir(kbPath, { recursive: true });

    for (const doc of documents) {
      const sanitizedKey = this.sanitizeKey(doc.storageKey);
      const sourcePath = path.join(this.storageRoot, sanitizedKey);

      await this.assertMarkdownFile(sourcePath);

      const targetName =
        doc.filename && doc.filename.trim().length > 0
          ? path.basename(doc.filename)
          : path.basename(sanitizedKey);
      const targetPath = path.join(kbPath, targetName);

      await fs.mkdir(path.dirname(targetPath), { recursive: true });
      await fs.copyFile(sourcePath, targetPath);

      this.logger.debug('Document prepared for workspace', {
        sessionId,
        storageKey: doc.storageKey,
        sourcePath,
        targetPath,
      });
    }

    return workspacePath;
  }

  private sanitizeKey(storageKey: string): string {
    const normalized = path.normalize(storageKey);
    if (path.isAbsolute(normalized)) {
      throw new Error('storageKey must be relative');
    }
    if (normalized.startsWith('..')) {
      throw new Error('storageKey cannot traverse parent directories');
    }
    return normalized;
  }

  private async assertMarkdownFile(filePath: string): Promise<void> {
    await fs.access(filePath);
    if (!filePath.toLowerCase().endsWith('.md')) {
      throw new Error('Only markdown files are supported');
    }
  }
}
