/**
 * Configuration types for CUI
 */
import { RouterConfiguration } from './router-config.js';

export interface ServerConfig {
  host: string;
  port: number;
}

export interface GeminiConfig {
  /**
   * Google API key for Gemini
   * Can also be set via GOOGLE_API_KEY environment variable
   */
  apiKey?: string;
  
  /**
   * Gemini model to use
   * Default: 'gemini-2.5-flash'
   */
  model?: string;
}

export interface TeamConfig {
  /**
   * Tool names auto-approved without prompting (e.g. ["Read", "Grep"]).
   * Applied to every session's permission requests.
   */
  autoApproveTools?: string[];

  /**
   * Tool names always denied, regardless of who asks.
   */
  autoDenyTools?: string[];

  /**
   * Max runtime sessions a user may start per UTC day. 0/undefined = unlimited.
   */
  dailySessionQuota?: number;
}

export interface InterfaceConfig {
  colorScheme: 'light' | 'dark' | 'system';
  language: string;
  notifications?: {
    enabled: boolean;
    ntfyUrl?: string;
    webPush?: {
      subject?: string; // e.g. mailto:you@example.com
      vapidPublicKey?: string;
      vapidPrivateKey?: string;
    };
  };
}

export interface CUIConfig {
  /**
   * Unique machine identifier
   * Format: {hostname}-{16char_hash}
   * Example: "wenbomacbook-a1b2c3d4e5f6g7h8"
   */
  machine_id: string;
  
  /**
   * Server configuration
   */
  server: ServerConfig;

  /**
   * Authentication token for API access
   * 32-character random string generated on first run
   */
  authToken: string;

  /**
   * Service token for trusted server-to-server callers (e.g. the shipany
   * orchestrator). Callers presenting this token may assert a user identity
   * via the x-cui-user-id header. Generated on first run.
   */
  serviceToken: string;

  /**
   * Gemini API configuration (optional)
   */
  gemini?: GeminiConfig;

  /**
   * Optional router configuration for Claude Code Router
   */
  router?: RouterConfiguration;

  /**
   * Interface preferences and settings
   */
  interface: InterfaceConfig;

  /**
   * Team policies: tool approval rules and per-user quotas
   */
  team?: TeamConfig;
}

/**
 * Default configuration values
 */
export const DEFAULT_CONFIG: Omit<CUIConfig, 'machine_id' | 'authToken' | 'serviceToken'> = {
  server: {
    host: 'localhost',
    port: 3001
  },
  interface: {
    colorScheme: 'system',
    language: 'en'
  }
};