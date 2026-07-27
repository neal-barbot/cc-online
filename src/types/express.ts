import { Request } from 'express';

/** How the current request was authenticated */
export type AuthKind = 'user' | 'internal' | 'service';

export interface RequestWithRequestId extends Request {
  requestId?: string;
}

export interface AuthenticatedRequest extends RequestWithRequestId {
  /** Set by auth middlewares after a successful check */
  authKind?: AuthKind;
  /** Verified user identity, only set for service-authenticated requests */
  cuiUserId?: string;
}
