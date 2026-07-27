import { promises as fs } from 'fs';
import os from 'os';
import path from 'path';

import { createLogger, type Logger } from './logger.js';

/**
 * Per-user settings for team deployments, stored under
 * ~/.cui/users/<userId>/. Each user gets:
 * - claude/         isolated CLAUDE_CONFIG_DIR for their Claude processes
 * - config.json     optional provider overrides ({ "env": { ... } })
 *
 * Only ANTHROPIC_* / CLAUDE_* keys from config.json are injected into
 * spawned processes so a user config cannot override PATH or other
 * process-behavior variables.
 */
export class UserSettingsService {
  private baseDir: string;
  private logger: Logger;

  constructor(baseDir?: string) {
    this.baseDir = baseDir || path.join(os.homedir(), '.cui', 'users');
    this.logger = createLogger('UserSettingsService');
  }

  getUserDataDir(userId: string): string {
    const dataDir = path.join(this.baseDir, this.sanitizeUserId(userId));
    const resolved = path.resolve(dataDir);
    const root = path.resolve(this.baseDir);
    if (!resolved.startsWith(root + path.sep)) {
      throw new Error('User data dir escapes base directory');
    }
    return resolved;
  }

  getClaudeConfigDir(userId: string): string {
    return path.join(this.getUserDataDir(userId), 'claude');
  }

  async ensureClaudeConfigDir(userId: string): Promise<string> {
    const dir = this.getClaudeConfigDir(userId);
    await fs.mkdir(dir, { recursive: true });
    return dir;
  }

  /**
   * Provider env overrides for the user (e.g. their own ANTHROPIC_API_KEY),
   * filtered to provider-related keys.
   */
  async getUserEnvOverrides(userId: string): Promise<Record<string, string>> {
    const configPath = path.join(this.getUserDataDir(userId), 'config.json');
    let raw: string;
    try {
      raw = await fs.readFile(configPath, 'utf-8');
    } catch {
      return {};
    }

    try {
      const parsed = JSON.parse(raw) as { env?: Record<string, unknown> };
      const env = parsed.env || {};
      const filtered: Record<string, string> = {};
      for (const [key, value] of Object.entries(env)) {
        if (typeof value !== 'string') continue;
        if (key.startsWith('ANTHROPIC_') || key.startsWith('CLAUDE_')) {
          filtered[key] = value;
        }
      }
      return filtered;
    } catch (error) {
      this.logger.warn('Invalid user config.json, ignoring', {
        userId,
        error: error instanceof Error ? error.message : String(error)
      });
      return {};
    }
  }

  private sanitizeUserId(userId: string): string {
    const sanitized = userId.replace(/[^A-Za-z0-9._@-]/g, '_');
    if (!sanitized || sanitized === '.' || sanitized === '..') {
      throw new Error('Invalid userId');
    }
    return sanitized;
  }
}
