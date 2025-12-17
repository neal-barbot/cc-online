import { PERMISSIONS } from '@/core/rbac';
import { respData, respErr } from '@/shared/lib/resp';
import { getUserInfo } from '@/shared/models/user';
import { hasPermission } from '@/shared/services/rbac';
import { saveMarkdownToLocalStore } from '@/shared/services/kb-local-store';

export const runtime = 'nodejs';

export async function POST(req: Request) {
  try {
    const user = await getUserInfo();
    if (!user) {
      return respErr('no auth, please sign in');
    }

    const isAdmin = await hasPermission(user.id, PERMISSIONS.ADMIN_ACCESS);
    if (!isAdmin) {
      return respErr('permission denied');
    }

    const formData = await req.formData();
    const file = formData.get('file');

    if (!(file instanceof File)) {
      return respErr('file is required');
    }

    const document = await saveMarkdownToLocalStore(file);

    return respData({ document });
  } catch (error: any) {
    console.error('upload markdown failed:', error);
    return respErr(error?.message || 'upload markdown failed');
  }
}
