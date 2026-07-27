import fs from 'fs';
import os from 'os';
import path from 'path';
import Database from 'better-sqlite3';

import { createLogger, type Logger } from './logger.js';

export interface UsageSummary {
  userId: string;
  sessionsStarted: number;
  firstEventAt: string | null;
  lastEventAt: string | null;
}

/**
 * Persists per-user usage events (runtime session starts) to
 * ~/.cui/usage-stats.db so team quotas and reporting survive restarts.
 */
export class UsageStatsService {
  private logger: Logger;
  private db!: Database.Database;
  private dbPath: string;
  private configDir: string;
  private isInitialized = false;

  private insertStmt!: Database.Statement;
  private countTodayStmt!: Database.Statement;
  private summaryStmt!: Database.Statement;
  private summaryForUserStmt!: Database.Statement;

  constructor(customConfigDir?: string) {
    this.logger = createLogger('UsageStatsService');
    if (customConfigDir === ':memory:') {
      this.configDir = ':memory:';
      this.dbPath = ':memory:';
    } else {
      this.configDir = customConfigDir || path.join(os.homedir(), '.cui');
      this.dbPath = path.join(this.configDir, 'usage-stats.db');
    }
  }

  initialize(): void {
    if (this.isInitialized) return;
    try {
      if (this.dbPath !== ':memory:' && !fs.existsSync(this.configDir)) {
        fs.mkdirSync(this.configDir, { recursive: true });
      }
      this.db = new Database(this.dbPath);
      this.db.pragma('journal_mode = WAL');
      this.db.exec(`
        CREATE TABLE IF NOT EXISTS usage_events (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          user_id TEXT NOT NULL,
          session_id TEXT NOT NULL DEFAULT '',
          kind TEXT NOT NULL,
          created_at TEXT NOT NULL,
          day TEXT NOT NULL
        );
        CREATE INDEX IF NOT EXISTS idx_usage_user_day ON usage_events(user_id, day);
      `);

      this.insertStmt = this.db.prepare(
        'INSERT INTO usage_events (user_id, session_id, kind, created_at, day) VALUES (?, ?, ?, ?, ?)'
      );
      this.countTodayStmt = this.db.prepare(
        "SELECT COUNT(*) as count FROM usage_events WHERE user_id = ? AND day = ? AND kind = 'session_start'"
      );
      this.summaryStmt = this.db.prepare(`
        SELECT user_id as userId,
               COUNT(*) as sessionsStarted,
               MIN(created_at) as firstEventAt,
               MAX(created_at) as lastEventAt
        FROM usage_events
        WHERE kind = 'session_start'
        GROUP BY user_id
        ORDER BY sessionsStarted DESC
      `);
      this.summaryForUserStmt = this.db.prepare(`
        SELECT user_id as userId,
               COUNT(*) as sessionsStarted,
               MIN(created_at) as firstEventAt,
               MAX(created_at) as lastEventAt
        FROM usage_events
        WHERE kind = 'session_start' AND user_id = ?
        GROUP BY user_id
      `);
      this.isInitialized = true;
    } catch (error) {
      this.logger.error('Failed to initialize usage stats database', error);
      throw new Error(`Usage stats database initialization failed: ${error instanceof Error ? error.message : String(error)}`);
    }
  }

  recordSessionStart(userId: string, sessionId: string): void {
    this.initialize();
    const now = new Date();
    this.insertStmt.run(userId, sessionId, 'session_start', now.toISOString(), this.dayOf(now));
  }

  countSessionsToday(userId: string): number {
    this.initialize();
    const row = this.countTodayStmt.get(userId, this.dayOf(new Date())) as { count: number };
    return row?.count || 0;
  }

  getSummaries(userId?: string): UsageSummary[] {
    this.initialize();
    const rows = userId !== undefined
      ? this.summaryForUserStmt.all(userId)
      : this.summaryStmt.all();
    return rows as UsageSummary[];
  }

  private dayOf(date: Date): string {
    return date.toISOString().slice(0, 10);
  }
}
