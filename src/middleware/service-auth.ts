import { Request, Response, NextFunction } from 'express';
import { ConfigService } from '@/services/config-service.js';
import { createLogger } from '@/services/logger.js';
import { extractBearerToken, tokensEqual } from './auth.js';
import type { AuthenticatedRequest } from '@/types/express.js';

const logger = createLogger('ServiceAuthMiddleware');

export const USER_ID_HEADER = 'x-cui-user-id';

const USER_ID_PATTERN = /^[A-Za-z0-9._@-]{1,128}$/;

/**
 * Authenticates trusted server-to-server callers (e.g. the shipany
 * orchestrator) using the config serviceToken. On success the verified user
 * identity from the x-cui-user-id header is attached as req.cuiUserId — this
 * is the only path through which a user identity may be asserted, so route
 * handlers must never read userId from request bodies.
 *
 * In test environments (without ENABLE_AUTH_IN_TESTS) the token check is
 * skipped but the user header is still honored when present.
 */
export function createServiceAuthMiddleware(): (req: Request, res: Response, next: NextFunction) => void {
  return (req: Request, res: Response, next: NextFunction): void => {
    const authedReq = req as AuthenticatedRequest;
    const userIdHeader = req.headers[USER_ID_HEADER];
    const userId = Array.isArray(userIdHeader) ? userIdHeader[0] : userIdHeader;

    if (process.env.NODE_ENV === 'test' && !process.env.ENABLE_AUTH_IN_TESTS) {
      authedReq.authKind = 'service';
      if (userId && USER_ID_PATTERN.test(userId)) {
        authedReq.cuiUserId = userId;
      }
      next();
      return;
    }

    const token = extractBearerToken(req);
    if (!token) {
      logger.debug('Missing service token', { path: req.path });
      res.status(401).json({ error: 'Unauthorized' });
      return;
    }

    let expectedToken: string | undefined;
    try {
      expectedToken = ConfigService.getInstance().getConfig().serviceToken;
    } catch (error) {
      logger.error('Config unavailable during service auth', { error });
    }

    if (!expectedToken || !tokensEqual(token, expectedToken)) {
      logger.warn('Invalid service token', { path: req.path });
      res.status(401).json({ error: 'Unauthorized' });
      return;
    }

    if (userId !== undefined) {
      if (!USER_ID_PATTERN.test(userId)) {
        res.status(400).json({ error: `Invalid ${USER_ID_HEADER} header` });
        return;
      }
      authedReq.cuiUserId = userId;
    }

    authedReq.authKind = 'service';
    next();
  };
}
