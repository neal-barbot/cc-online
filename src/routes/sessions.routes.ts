import { Router } from 'express';

import { createLogger } from '@/services/logger.js';
import { RuntimeSessionService } from '@/services/runtime-session-service.js';
import { StreamManager } from '@/services/stream-manager.js';
import type { AuthenticatedRequest } from '@/types/express.js';

export function createSessionsRoutes(
  runtimeSessionService: RuntimeSessionService,
  streamManager: StreamManager
): Router {
  const router = Router();
  const logger = createLogger('SessionsRoutes');

  router.post('/start', async (req: AuthenticatedRequest, res) => {
    // Identity comes exclusively from the service-auth middleware; a
    // client-supplied userId in the body is ignored.
    const userId = req.cuiUserId;
    const { question, documents = [] } = req.body || {};

    if (!userId) {
      return res.status(400).json({ error: 'x-cui-user-id header is required' });
    }
    if (!question) {
      return res.status(400).json({ error: 'question is required' });
    }
    if (!Array.isArray(documents)) {
      return res.status(400).json({ error: 'documents must be an array' });
    }

    try {
      const { sessionId } = await runtimeSessionService.startSession({
        userId,
        question,
        documents,
      });
      return res.json({ sessionId });
    } catch (error: any) {
      logger.error('Failed to start runtime session', error, { userId });
      const message = error?.message || 'failed to start session';
      const status =
        message.includes('active session') || message.includes('limit')
          ? 429
          : 400;
      return res.status(status).json({ error: message });
    }
  });

  router.get('/:id/stream', (req: AuthenticatedRequest, res) => {
    const sessionId = req.params.id;
    const session = runtimeSessionService.getSession(sessionId);

    // Return 404 for both missing and foreign sessions to avoid ID probing
    if (!session || !canViewSession(req, session)) {
      return res
        .status(404)
        .json({ error: 'session not found or not active' });
    }

    logger.debug('Attaching SSE client', { sessionId, streamingId: session.streamingId });
    streamManager.addClient(session.streamingId, res);
  });

  // Owner (or operator) toggles whether teammates may observe the session
  router.post('/:id/share', (req: AuthenticatedRequest, res) => {
    const sessionId = req.params.id;
    const session = runtimeSessionService.getSession(sessionId);

    if (!session || !canManageSession(req, session.userId)) {
      return res.status(404).json({ error: 'session not found' });
    }

    const shared = req.body?.shared !== false;
    runtimeSessionService.setShared(sessionId, shared);
    return res.json({ ok: true, shared });
  });

  router.post('/:id/stop', async (req: AuthenticatedRequest, res) => {
    const sessionId = req.params.id;
    const session = runtimeSessionService.getSession(sessionId);

    if (!session || !canManageSession(req, session.userId)) {
      return res.status(404).json({ error: 'session not found' });
    }

    const stopped = await runtimeSessionService.stopSession(sessionId);
    if (!stopped) {
      return res.status(404).json({ error: 'session not found' });
    }

    return res.json({ ok: true });
  });

  return router;
}

/** Owner and operator can manage (stop/share) a session */
function canManageSession(req: AuthenticatedRequest, ownerUserId: string): boolean {
  if (req.authKind === 'user') {
    return true;
  }
  return !!req.cuiUserId && req.cuiUserId === ownerUserId;
}

/** Viewing additionally allows any authenticated teammate on shared sessions */
function canViewSession(req: AuthenticatedRequest, session: { userId: string; shared: boolean }): boolean {
  if (canManageSession(req, session.userId)) {
    return true;
  }
  return session.shared && !!req.cuiUserId;
}
