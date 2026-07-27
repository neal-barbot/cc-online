import { Request, Response, NextFunction } from 'express';
import crypto from 'crypto';
import { ConfigService } from '@/services/config-service.js';
import { createLogger } from '@/services/logger.js';
import type { AuthenticatedRequest } from '@/types/express.js';

const logger = createLogger('AuthMiddleware');

// Rate limiting storage (in-memory for simplicity)
const rateLimitStore = new Map<string, { attempts: number; resetTime: number }>();
const RATE_LIMIT_WINDOW = 1000; // 1 second
const MAX_ATTEMPTS = 10;

/**
 * Clean up expired rate limit entries
 */
function cleanupRateLimit(): void {
  const now = Date.now();
  for (const [ip, data] of rateLimitStore.entries()) {
    if (now >= data.resetTime) {
      rateLimitStore.delete(ip);
    }
  }
}

/**
 * Clear all rate limit entries (for testing)
 */
export function clearRateLimitStore(): void {
  rateLimitStore.clear();
}

/**
 * Check if IP has exceeded rate limit
 */
function isRateLimited(ip: string): boolean {
  cleanupRateLimit();

  const data = rateLimitStore.get(ip);
  if (!data) {
    return false;
  }

  return data.attempts >= MAX_ATTEMPTS && Date.now() < data.resetTime;
}

/**
 * Record failed auth attempt
 */
function recordFailedAttempt(ip: string): void {
  cleanupRateLimit();

  const now = Date.now();
  const data = rateLimitStore.get(ip);

  if (!data || now >= data.resetTime) {
    rateLimitStore.set(ip, {
      attempts: 1,
      resetTime: now + RATE_LIMIT_WINDOW
    });
  } else {
    data.attempts++;
  }
}

/**
 * Constant-time token comparison to avoid timing side channels
 */
export function tokensEqual(provided: string, expected: string): boolean {
  const providedBuf = Buffer.from(provided);
  const expectedBuf = Buffer.from(expected);
  if (providedBuf.length !== expectedBuf.length) {
    return false;
  }
  return crypto.timingSafeEqual(providedBuf, expectedBuf);
}

/**
 * Extract a Bearer token from the Authorization header, or null if absent
 */
export function extractBearerToken(req: Request): string | null {
  const authHeader = req.headers.authorization;
  if (!authHeader || !authHeader.startsWith('Bearer ')) {
    return null;
  }
  return authHeader.substring(7);
}

export interface AuthMiddlewareOptions {
  /** Token to use instead of the config authToken */
  tokenOverride?: string;
  /**
   * Returns extra tokens accepted as 'internal' callers (e.g. the per-run
   * token injected into the MCP permission server). Evaluated per request so
   * tokens generated after middleware creation are honored.
   */
  getInternalTokens?: () => string[];
}

/**
 * Creates authentication middleware for API endpoints
 */
export function createAuthMiddleware(tokenOverrideOrOptions?: string | AuthMiddlewareOptions): (req: Request, res: Response, next: NextFunction) => void {
  const options: AuthMiddlewareOptions =
    typeof tokenOverrideOrOptions === 'string'
      ? { tokenOverride: tokenOverrideOrOptions }
      : tokenOverrideOrOptions || {};
  return (req: Request, res: Response, next: NextFunction): void => {
    authMiddlewareImpl(req, res, next, options);
  };
}

/**
 * Authentication middleware for API endpoints
 * Validates Bearer token against config
 * Disabled in test environment unless ENABLE_AUTH_IN_TESTS is set
 */
export function authMiddleware(req: Request, res: Response, next: NextFunction): void {
  authMiddlewareImpl(req, res, next, {});
}

function authMiddlewareImpl(req: Request, res: Response, next: NextFunction, options: AuthMiddlewareOptions): void {
  // Skip auth in test environment unless explicitly enabled for auth tests
  if (process.env.NODE_ENV === 'test' && !process.env.ENABLE_AUTH_IN_TESTS) {
    (req as AuthenticatedRequest).authKind = 'user';
    next();
    return;
  }
  const clientIp = req.ip || req.connection.remoteAddress || 'unknown';

  // Check rate limiting
  if (isRateLimited(clientIp)) {
    logger.warn('Rate limit exceeded', { ip: clientIp });
    res.status(429).json({ error: 'Too many authentication attempts. Try again later.' });
    return;
  }

  try {
    const token = extractBearerToken(req);
    if (!token) {
      recordFailedAttempt(clientIp);
      logger.debug('Missing or invalid Authorization header', { ip: clientIp });
      res.status(401).json({ error: 'Unauthorized' });
      return;
    }

    const expectedToken = options.tokenOverride ?? ConfigService.getInstance().getConfig().authToken;

    if (tokensEqual(token, expectedToken)) {
      (req as AuthenticatedRequest).authKind = 'user';
      logger.debug('Authentication successful', { ip: clientIp });
      next();
      return;
    }

    // Internal tokens (e.g. MCP permission server callbacks)
    const internalTokens = options.getInternalTokens?.() || [];
    if (internalTokens.some(internal => internal && tokensEqual(token, internal))) {
      (req as AuthenticatedRequest).authKind = 'internal';
      logger.debug('Internal authentication successful', { ip: clientIp });
      next();
      return;
    }

    recordFailedAttempt(clientIp);
    logger.warn('Invalid auth token', { ip: clientIp });
    res.status(401).json({ error: 'Unauthorized' });
  } catch (error) {
    recordFailedAttempt(clientIp);
    logger.error('Authentication error', { error, ip: clientIp });
    res.status(401).json({ error: 'Unauthorized' });
  }
}
