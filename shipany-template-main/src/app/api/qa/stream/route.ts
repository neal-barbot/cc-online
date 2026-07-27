import { envConfigs } from '@/config';
import { respErr } from '@/shared/lib/resp';
import { getUserInfo } from '@/shared/models/user';

export const runtime = 'nodejs';
export const dynamic = 'force-dynamic';

export async function GET(req: Request) {
  try {
    const { searchParams } = new URL(req.url);
    const sessionId = searchParams.get('sessionId');

    if (!sessionId) {
      return respErr('sessionId is required');
    }

    const user = await getUserInfo();
    if (!user) {
      return respErr('no auth, please sign in');
    }

    const runtimeBase = envConfigs.runtime_base_url || 'http://localhost:3101';
    // CUI verifies that the session belongs to the asserted user and returns
    // 404 otherwise, so one signed-in user cannot watch another's stream.
    const response = await fetch(`${runtimeBase}/sessions/${sessionId}/stream`, {
      headers: {
        Authorization: `Bearer ${envConfigs.runtime_service_token}`,
        'x-cui-user-id': user.id,
      },
    });

    if (!response.body) {
      return new Response('no stream body', { status: 500 });
    }

    const headers = new Headers(response.headers);
    headers.set('Content-Type', 'text/event-stream');
    headers.set('Cache-Control', 'no-cache');
    headers.set('X-Accel-Buffering', 'no');

    return new Response(response.body, {
      status: response.status,
      headers,
    });
  } catch (error: any) {
    console.error('qa stream failed:', error);
    return respErr(error?.message || 'qa stream failed');
  }
}
