import { promises as fs } from 'fs';
import os from 'os';
import path from 'path';

import { createLogger, type Logger } from './logger.js';

export interface LocalDocument {
  storageKey: string;
  filename?: string;
}

/**
 * Handles preparing per-user session workspaces by copying markdown documents
 * from a local store. Workspaces live under workspaceRoot/<userId>/<sessionId>
 * and are removed when the session ends.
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
      path.join(os.homedir(), '.cui', 'workspaces');
    this.logger = createLogger('LocalStoreService');
  }

  getWorkspaceRoot(): string {
    return this.workspaceRoot;
  }

  /**
   * Copy provided markdown documents into a session workspace under kb/.
   * The workspace is jailed under workspaceRoot/<userId>.
   */
  async prepareWorkspace(
    sessionId: string,
    documents: LocalDocument[],
    userId = 'default'
  ): Promise<string> {
    const workspacePath = this.resolveWorkspacePath(userId, sessionId);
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

  /**
   * Remove a session workspace. Only paths inside workspaceRoot are removable.
   */
  async cleanupWorkspace(workspacePath: string): Promise<void> {
    const resolved = path.resolve(workspacePath);
    if (!this.isInsideWorkspaceRoot(resolved)) {
      throw new Error('Refusing to remove path outside workspace root');
    }
    await fs.rm(resolved, { recursive: true, force: true });
    this.logger.debug('Workspace removed', { workspacePath: resolved });
  }

  /**
   * Whether the given path is inside workspaceRoot/<userId> (the jail every
   * runtime session of that user must stay within).
   */
  isInsideUserWorkspace(candidatePath: string, userId: string): boolean {
    const userRoot = path.join(
      path.resolve(this.workspaceRoot),
      this.sanitizeUserId(userId)
    );
    const resolved = path.resolve(candidatePath);
    return resolved === userRoot || resolved.startsWith(userRoot + path.sep);
  }

  private resolveWorkspacePath(userId: string, sessionId: string): string {
    const workspacePath = path.join(
      this.workspaceRoot,
      this.sanitizeUserId(userId),
      this.sanitizePathSegment(sessionId)
    );
    const resolved = path.resolve(workspacePath);
    if (!this.isInsideWorkspaceRoot(resolved)) {
      throw new Error('Workspace path escapes workspace root');
    }
    return resolved;
  }

  private isInsideWorkspaceRoot(resolvedPath: string): boolean {
    const root = path.resolve(this.workspaceRoot);
    return resolvedPath.startsWith(root + path.sep);
  }

  private sanitizeUserId(userId: string): string {
    const sanitized = this.sanitizePathSegment(userId);
    if (!sanitized) {
      throw new Error('Invalid userId for workspace path');
    }
    return sanitized;
  }

  private sanitizePathSegment(segment: string): string {
    return segment.replace(/[^A-Za-z0-9._@-]/g, '_');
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
