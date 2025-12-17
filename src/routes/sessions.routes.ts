import { Router } from 'express';

import { createLogger } from '@/services/logger.js';
import { RuntimeSessionService } from '@/services/runtime-session-service.js';
import { StreamManager } from '@/services/stream-manager.js';

export function createSessionsRoutes(
  runtimeSessionService: RuntimeSessionService,
  streamManager: StreamManager
): Router {
  const router = Router();
  const logger = createLogger('SessionsRoutes');

  router.post('/start', async (req, res) => {
    const { userId, question, documents = [] } = req.body || {};

    if (!userId || !question) {
      return res.status(400).json({ error: 'userId and question are required' });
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

  router.get('/:id/stream', (req, res) => {
    const sessionId = req.params.id;
    const streamingId = runtimeSessionService.getStreamingId(sessionId);

    if (!streamingId) {
      return res
        .status(404)
        .json({ error: 'session not found or not active' });
    }

    logger.debug('Attaching SSE client', { sessionId, streamingId });
    streamManager.addClient(streamingId, res);
  });

  router.post('/:id/stop', async (req, res) => {
    const sessionId = req.params.id;
    const stopped = await runtimeSessionService.stopSession(sessionId);

    if (!stopped) {
      return res.status(404).json({ error: 'session not found' });
    }

    return res.json({ ok: true });
  });

  return router;
}
