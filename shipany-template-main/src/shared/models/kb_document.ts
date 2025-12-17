import { desc, eq } from 'drizzle-orm';

import { kbDocument } from '@/config/db/schema';
import { db } from '@/core/db';

export type KbDocument = typeof kbDocument.$inferSelect;
export type NewKbDocument = typeof kbDocument.$inferInsert;
export type KbDocumentStatus = KbDocument['status'];

type DbClient = ReturnType<typeof db>;

export async function createKbDocument(
  newDocument: NewKbDocument,
  database: DbClient = db()
): Promise<KbDocument> {
  const [result] = await database
    .insert(kbDocument)
    .values(newDocument)
    .returning();

  return result;
}

export async function listKbDocuments(
  {
    status,
    limit = 50,
  }: {
    status?: KbDocumentStatus;
    limit?: number;
  } = {},
  database: DbClient = db()
): Promise<KbDocument[]> {
  let selection = database.select().from(kbDocument);

  if (status) {
    selection = selection.where(eq(kbDocument.status, status));
  }

  const results = await selection
    .orderBy(desc(kbDocument.createdAt))
    .limit(limit);

  return results;
}

export async function findKbDocumentById(
  id: string,
  database: DbClient = db()
): Promise<KbDocument | undefined> {
  const [result] = await database
    .select()
    .from(kbDocument)
    .where(eq(kbDocument.id, id))
    .limit(1);

  return result;
}

export async function updateKbDocumentStatus(
  id: string,
  status: KbDocumentStatus,
  database: DbClient = db()
): Promise<KbDocument | undefined> {
  const [result] = await database
    .update(kbDocument)
    .set({ status, updatedAt: new Date() })
    .where(eq(kbDocument.id, id))
    .returning();

  return result;
}
