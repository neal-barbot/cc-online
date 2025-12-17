import { setRequestLocale } from 'next-intl/server';

import { PERMISSIONS, requirePermission } from '@/core/rbac';
import { Header, Main, MainHeader } from '@/shared/blocks/dashboard';
import { KbUploadForm } from '@/shared/components/admin/kb/KbUploadForm';

export default async function KbUploadPage({
  params,
}: {
  params: Promise<{ locale: string }>;
}) {
  const { locale } = await params;
  setRequestLocale(locale);

  await requirePermission({
    code: PERMISSIONS.ADMIN_ACCESS,
    redirectUrl: '/admin/no-permission',
    locale,
  });

  return (
    <>
      <Header />
      <Main>
        <MainHeader
          title="知识库"
          description="上传 markdown 文件到本地知识库存储"
        />
        <KbUploadForm />
      </Main>
    </>
  );
}
