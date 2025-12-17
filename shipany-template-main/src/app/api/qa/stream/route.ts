import { envConfigs } from '@/config';
import { respErr } from '@/shared/lib/resp';

export const runtime = 'nodejs';
export const dynamic = 'force-dynamic';

export async function GET(req: Request) {
  try {
    const { searchParams } = new URL(req.url);
    const sessionId = searchParams.get('sessionId');

    if (!sessionId) {
      return respErr('sessionId is required');
    }

    const runtimeBase = envConfigs.runtime_base_url || 'http://localhost:3101';
    const response = await fetch(
      `${runtimeBase}/sessions/${sessionId}/stream`
    );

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
