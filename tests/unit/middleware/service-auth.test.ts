import { describe, it, expect, vi, beforeEach, afterEach } from 'vitest';
import { Request, Response, NextFunction } from 'express';
import { createServiceAuthMiddleware, USER_ID_HEADER } from '@/middleware/service-auth';
import { ConfigService } from '@/services/config-service.js';
import type { AuthenticatedRequest } from '@/types/express.js';

vi.mock('@/services/logger.js', () => ({
  createLogger: vi.fn(() => ({
    debug: vi.fn(),
    warn: vi.fn(),
    error: vi.fn(),
  })),
}));

describe('Service Auth Middleware', () => {
  let req: Partial<Request>;
  let res: Partial<Response>;
  let next: NextFunction;
  let originalEnv: NodeJS.ProcessEnv;

  beforeEach(() => {
    originalEnv = { ...process.env };
    process.env.NODE_ENV = 'production';

    vi.spyOn(ConfigService, 'getInstance').mockReturnValue({
      getConfig: vi.fn(() => ({ serviceToken: 'service-token-abc' }))
    } as any);

    req = {
      headers: {},
      path: '/sessions/start',
    } as Partial<Request>;

    res = {
      status: vi.fn().mockReturnThis(),
      json: vi.fn().mockReturnThis(),
    } as Partial<Response>;

    next = vi.fn();
  });

  afterEach(() => {
    process.env = originalEnv;
    vi.restoreAllMocks();
  });

  it('rejects requests without a token', () => {
    const middleware = createServiceAuthMiddleware();
    middleware(req as Request, res as Response, next);

    expect(next).not.toHaveBeenCalled();
    expect(res.status).toHaveBeenCalledWith(401);
  });

  it('rejects requests with the wrong token', () => {
    req.headers!.authorization = 'Bearer wrong-token';
    const middleware = createServiceAuthMiddleware();
    middleware(req as Request, res as Response, next);

    expect(next).not.toHaveBeenCalled();
    expect(res.status).toHaveBeenCalledWith(401);
  });

  it('accepts the service token and attaches the verified user id', () => {
    req.headers!.authorization = 'Bearer service-token-abc';
    req.headers![USER_ID_HEADER] = 'user-42';
    const middleware = createServiceAuthMiddleware();
    middleware(req as Request, res as Response, next);

    expect(next).toHaveBeenCalled();
    expect((req as AuthenticatedRequest).authKind).toBe('service');
    expect((req as AuthenticatedRequest).cuiUserId).toBe('user-42');
  });

  it('rejects malformed user ids', () => {
    req.headers!.authorization = 'Bearer service-token-abc';
    req.headers![USER_ID_HEADER] = '../../etc/passwd';
    const middleware = createServiceAuthMiddleware();
    middleware(req as Request, res as Response, next);

    expect(next).not.toHaveBeenCalled();
    expect(res.status).toHaveBeenCalledWith(400);
  });

  it('does not accept the user authToken as a service token', () => {
    vi.spyOn(ConfigService, 'getInstance').mockReturnValue({
      getConfig: vi.fn(() => ({ serviceToken: 'service-token-abc', authToken: 'user-token' }))
    } as any);
    req.headers!.authorization = 'Bearer user-token';
    const middleware = createServiceAuthMiddleware();
    middleware(req as Request, res as Response, next);

    expect(next).not.toHaveBeenCalled();
    expect(res.status).toHaveBeenCalledWith(401);
  });

  it('honors the user header in test mode without a token', () => {
    process.env.NODE_ENV = 'test';
    delete process.env.ENABLE_AUTH_IN_TESTS;
    req.headers![USER_ID_HEADER] = 'user-7';
    const middleware = createServiceAuthMiddleware();
    middleware(req as Request, res as Response, next);

    expect(next).toHaveBeenCalled();
    expect((req as AuthenticatedRequest).cuiUserId).toBe('user-7');
  });
});
