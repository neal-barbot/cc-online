import { describe, expect, it, vi } from 'vitest';

import { kbDocument } from '../src/config/db/schema';
import {
  createKbDocument,
  findKbDocumentById,
  listKbDocuments,
  updateKbDocumentStatus,
} from '../src/shared/models/kb_document';

describe('kb_document model', () => {
  it('creates a kb document with provided db client', async () => {
    const now = new Date();
    const newDocument = {
      id: 'doc-1',
      filename: 'example.md',
      storageKey: 'kb/doc-1.md',
      status: 'uploaded',
      createdAt: now,
      updatedAt: now,
    };

    const returning = vi.fn().mockResolvedValue([newDocument]);
    const values = vi.fn().mockReturnValue({ returning });
    const insert = vi.fn().mockReturnValue({ values });
    const mockDb = { insert } as any;

    const result = await createKbDocument(newDocument, mockDb);

    expect(insert).toHaveBeenCalledWith(kbDocument);
    expect(values).toHaveBeenCalledWith(newDocument);
    expect(returning).toHaveBeenCalled();
    expect(result).toEqual(newDocument);
  });

  it('lists documents filtered by status and limit', async () => {
    const documents = [{ id: 'doc-1' }];
    const limit = vi.fn().mockResolvedValue(documents);
    const orderBy = vi.fn().mockReturnValue({ limit });
    const where = vi.fn().mockReturnValue({ orderBy, limit });
    const from = vi.fn().mockReturnValue({ where, orderBy, limit });
    const select = vi.fn().mockReturnValue({ from });
    const mockDb = { select } as any;

    const result = await listKbDocuments(
      { status: 'uploaded', limit: 5 },
      mockDb
    );

    expect(select).toHaveBeenCalled();
    expect(from).toHaveBeenCalledWith(kbDocument);
    expect(where).toHaveBeenCalledTimes(1);
    expect(orderBy).toHaveBeenCalled();
    expect(limit).toHaveBeenCalledWith(5);
    expect(result).toEqual(documents);
  });

  it('lists documents without status filter', async () => {
    const documents = [{ id: 'doc-1' }];
    const limit = vi.fn().mockResolvedValue(documents);
    const orderBy = vi.fn().mockReturnValue({ limit });
    const where = vi.fn().mockReturnValue({ orderBy, limit });
    const from = vi.fn().mockReturnValue({ where, orderBy, limit });
    const select = vi.fn().mockReturnValue({ from });
    const mockDb = { select } as any;

    const result = await listKbDocuments({}, mockDb);

    expect(where).not.toHaveBeenCalled();
    expect(orderBy).toHaveBeenCalled();
    expect(limit).toHaveBeenCalled();
    expect(result).toEqual(documents);
  });

  it('finds a document by id', async () => {
    const documents = [{ id: 'doc-1' }];
    const limit = vi.fn().mockResolvedValue(documents);
    const where = vi.fn().mockReturnValue({ limit });
    const from = vi.fn().mockReturnValue({ where, limit });
    const select = vi.fn().mockReturnValue({ from });
    const mockDb = { select } as any;

    const result = await findKbDocumentById('doc-1', mockDb);

    expect(select).toHaveBeenCalled();
    expect(from).toHaveBeenCalledWith(kbDocument);
    expect(where).toHaveBeenCalled();
    expect(limit).toHaveBeenCalledWith(1);
    expect(result).toEqual(documents[0]);
  });

  it('updates document status and timestamp', async () => {
    const updated = { id: 'doc-1', status: 'uploaded', updatedAt: new Date() };
    const returning = vi.fn().mockResolvedValue([updated]);
    const where = vi.fn().mockReturnValue({ returning });
    const set = vi.fn().mockReturnValue({ where });
    const update = vi.fn().mockReturnValue({ set });
    const mockDb = { update } as any;

    const result = await updateKbDocumentStatus('doc-1', 'uploaded', mockDb);

    expect(update).toHaveBeenCalledWith(kbDocument);
    expect(set).toHaveBeenCalled();
    expect(where).toHaveBeenCalled();
    expect(returning).toHaveBeenCalled();
    expect(result).toEqual(updated);
  });
});
