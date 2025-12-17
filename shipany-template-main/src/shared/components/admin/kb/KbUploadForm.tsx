'use client';

import { FormEvent, useMemo, useState } from 'react';

import { Button } from '@/shared/components/ui/button';
import { Card, CardContent, CardHeader, CardTitle } from '@/shared/components/ui/card';
import { Input } from '@/shared/components/ui/input';
import { Label } from '@/shared/components/ui/label';

export function KbUploadForm() {
  const [file, setFile] = useState<File | null>(null);
  const [status, setStatus] = useState<string | null>(null);
  const [error, setError] = useState<string | null>(null);
  const [isSubmitting, setIsSubmitting] = useState(false);

  const fileName = useMemo(() => file?.name ?? '', [file]);

  const onSubmit = async (event: FormEvent) => {
    event.preventDefault();
    setError(null);
    setStatus(null);

    if (!file) {
      setError('请选择一个 .md 文件');
      return;
    }

    const formData = new FormData();
    formData.append('file', file);

    setIsSubmitting(true);
    try {
      const response = await fetch('/api/kb/upload-md', {
        method: 'POST',
        body: formData,
      });
      const result = await response.json();
      if (result.code !== 0) {
        setError(result.message || '上传失败');
        return;
      }
      setStatus('上传成功');
      setFile(null);
    } catch (err: any) {
      setError(err?.message || '上传失败');
    } finally {
      setIsSubmitting(false);
    }
  };

  return (
    <Card className="max-w-xl">
      <CardHeader>
        <CardTitle>上传 Markdown 到知识库</CardTitle>
      </CardHeader>
      <CardContent>
        <form className="space-y-4" onSubmit={onSubmit}>
          <div className="space-y-2">
            <Label htmlFor="kb-file">选择文件</Label>
            <Input
              id="kb-file"
              type="file"
              accept=".md,text/markdown"
              onChange={(e) => setFile(e.target.files?.[0] ?? null)}
            />
            {fileName ? (
              <p className="text-sm text-muted-foreground">已选择: {fileName}</p>
            ) : null}
          </div>
          <div className="flex items-center gap-3">
            <Button type="submit" disabled={isSubmitting}>
              {isSubmitting ? '上传中…' : '上传'}
            </Button>
            {status && <span className="text-sm text-green-600">{status}</span>}
            {error && <span className="text-sm text-red-600">{error}</span>}
          </div>
        </form>
      </CardContent>
    </Card>
  );
}
