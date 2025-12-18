import { betterAuth } from 'better-auth';

import { getAllConfigs } from '@/shared/models/config';

import { getAuthOptions } from './config';

// get auth instance in server side
export async function getAuth() {
  const __agent_start = Date.now();
  // get configs from db and env
  const configs = await getAllConfigs();

  const authOptions = await getAuthOptions(configs);

  // #region agent log
  fetch('http://127.0.0.1:7242/ingest/a69aa34f-cdaf-4dc1-97d2-b6f86cf916bb', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({
      sessionId: 'debug-session',
      runId: 'run1',
      hypothesisId: 'H1',
      location: 'core/auth/index.ts:getAuth',
      message: 'getAuth completed',
      data: { durationMs: Date.now() - __agent_start },
      timestamp: Date.now(),
    }),
  }).catch(() => {});
  // #endregion

  return betterAuth(authOptions);
}
