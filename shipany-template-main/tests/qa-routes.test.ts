import { describe, expect, it, vi, beforeEach } from 'vitest';

import { POST as startHandler } from '../src/app/api/qa/start/route';
import { GET as streamHandler } from '../src/app/api/qa/stream/route';

vi.mock('../src/shared/models/user', async (importOriginal) => {
  const actual = await importOriginal<typeof import('../src/shared/models/user')>();
  return {
    ...actual,
    getUserInfo: vi.fn(),
  };
});

vi.mock('../src/shared/models/kb_document', async (importOriginal) => {
  const actual = await importOriginal<typeof import('../src/shared/models/kb_document')>();
  return {
    ...actual,
    listKbDocuments: vi.fn(),
  };
});

const { getUserInfo } = await import('../src/shared/models/user');
const { listKbDocuments } = await import('../src/shared/models/kb_document');

describe('QA runtime routes', () => {
  beforeEach(() => {
    vi.clearAllMocks();
    global.fetch = vi.fn();
  });

  it('starts a runtime session', async () => {
    (getUserInfo as any).mockResolvedValue({ id: 'user-1' });
    (listKbDocuments as any).mockResolvedValue([
      { storageKey: 'kb/doc.md', filename: 'doc.md', status: 'uploaded' },
    ]);
    (global.fetch as any).mockResolvedValue(
      new Response(JSON.stringify({ sessionId: 'session-123' }), {
        status: 200,
        headers: { 'Content-Type': 'application/json' },
      })
    );

    const res = await startHandler(
      new Request('http://localhost/api/qa/start', {
        method: 'POST',
        body: JSON.stringify({ question: 'hello' }),
        headers: { 'Content-Type': 'application/json' },
      })
    );

    const body = await res.json();
    expect(body.code).toBe(0);
    expect(body.data.sessionId).toBe('session-123');
    expect(global.fetch).toHaveBeenCalledWith(
      expect.stringContaining('/sessions/start'),
      expect.objectContaining({
        method: 'POST',
        body: expect.stringContaining('"userId":"user-1"'),
      })
    );
  });

  it('returns error when not authenticated', async () => {
    (getUserInfo as any).mockResolvedValue(null);

    const res = await startHandler(
      new Request('http://localhost/api/qa/start', {
        method: 'POST',
        body: JSON.stringify({ question: 'hello' }),
        headers: { 'Content-Type': 'application/json' },
      })
    );

    const body = await res.json();
    expect(body.code).toBe(-1);
  });

  it('returns error when sessionId missing on stream', async () => {
    const res = await streamHandler(new Request('http://localhost/api/qa/stream'));
    const body = await res.json();
    expect(body.code).toBe(-1);
  });

  it('proxies stream body', async () => {
    (global.fetch as any).mockResolvedValue(
      new Response('chunk', {
        status: 200,
        headers: { 'Content-Type': 'text/event-stream' },
      })
    );

    const res = await streamHandler(
      new Request('http://localhost/api/qa/stream?sessionId=session-123')
    );

    const text = await res.text();
    expect(text).toBe('chunk');
    expect(res.status).toBe(200);
    expect(res.headers.get('Content-Type')).toBe('text/event-stream');
  });
});
