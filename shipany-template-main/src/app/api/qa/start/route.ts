import { envConfigs } from '@/config';
import { respData, respErr } from '@/shared/lib/resp';
import { listKbDocuments } from '@/shared/models/kb_document';
import { getUserInfo } from '@/shared/models/user';

export const runtime = 'nodejs';

export async function POST(req: Request) {
  try {
    const { question } = await req.json();

    if (!question || typeof question !== 'string') {
      return respErr('question is required');
    }

    const user = await getUserInfo();
    if (!user) {
      return respErr('no auth, please sign in');
    }

    const documents = await listKbDocuments({ status: 'uploaded', limit: 50 });
    const payload = {
      question,
      documents: documents.map((doc) => ({
        storageKey: doc.storageKey,
        filename: doc.filename,
      })),
    };

    const runtimeBase = envConfigs.runtime_base_url || 'http://localhost:3101';
    // The verified identity travels in headers over the service-token
    // authenticated hop; CUI ignores any userId in the body.
    const response = await fetch(`${runtimeBase}/sessions/start`, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
        Authorization: `Bearer ${envConfigs.runtime_service_token}`,
        'x-cui-user-id': user.id,
      },
      body: JSON.stringify(payload),
    });

    const data = await response.json();

    if (!response.ok) {
      return respErr(data?.error || 'failed to start runtime session');
    }

    return respData({ sessionId: data.sessionId });
  } catch (error: any) {
    console.error('qa start failed:', error);
    return respErr(error?.message || 'qa start failed');
  }
}
