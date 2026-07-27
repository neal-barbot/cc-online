import { Router } from 'express';

import { createLogger } from '@/services/logger.js';
import { UsageStatsService } from '@/services/usage-stats-service.js';
import type { AuthenticatedRequest } from '@/types/express.js';

export function createTeamRoutes(usageStatsService: UsageStatsService): Router {
  const router = Router();
  const logger = createLogger('TeamRoutes');

  // Usage report: operator sees everyone, service callers see their own user
  router.get('/usage', (req: AuthenticatedRequest, res, next) => {
    try {
      const requestedUserId = typeof req.query.userId === 'string' ? req.query.userId : undefined;
      const scopedUserId = req.authKind === 'service' ? req.cuiUserId : requestedUserId;

      const summaries = usageStatsService.getSummaries(scopedUserId);
      res.json({ usage: summaries });
    } catch (error) {
      logger.error('Failed to get usage summaries', error);
      next(error);
    }
  });

  return router;
}
