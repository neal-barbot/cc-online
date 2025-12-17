# Repository Guidelines

## Project Structure & Module Organization
- Next.js App Router in `src/app`; localized routes under `src/app/[locale]/(landing|admin|auth|chat|docs)`.
- Core services/config in `src/core` (auth, db, i18n, theme) and `src/config` (schema, locale messages, styles).
- Shared UI, hooks, models, and blocks live in `src/shared`; themeable landing blocks live in `src/themes/default`.
- MDX docs/pages/blog content sits in `content/`; static assets are in `public/`.

## Build, Test, and Development Commands
- Install dependencies: `pnpm install` (use pnpm across the repo).
- Run dev server: `pnpm dev` (Next.js + Turbopack).
- Production build + start: `pnpm build` then `pnpm start`; use `pnpm build:fast` if memory constrained.
- Lint & format: `pnpm lint`, `pnpm format`, and `pnpm format:check`.
- Database: `pnpm db:generate`, `pnpm db:migrate`, `pnpm db:push`, `pnpm db:studio` (Drizzle; config at `src/core/db/config.ts`).
- Auth scaffolding: `pnpm auth:generate` to sync Better Auth types/config.
- RBAC scripts: `pnpm rbac:init` and `pnpm rbac:assign`.
- Cloudflare build/deploy: `pnpm cf:preview`, `pnpm cf:deploy`, `pnpm cf:upload`, `pnpm cf:typegen`.
- Create `.env` from `.env.example`; set `DATABASE_URL` and `AUTH_SECRET` before DB commands.

## Coding Style & Naming Conventions
- TypeScript + React; prefer server components unless client hooks are needed. Keep route/file names kebab-case to align with existing folders.
- Components and models use PascalCase filenames; variables/functions use `camelCase`; constants use `SCREAMING_SNAKE_CASE`.
- Prettier + ESLint (`eslint-config-next`, Tailwind + import sorting plugins) enforce 2-space indentation and sorted imports; run `pnpm lint` before pushing.
- Keep UI pieces inside `src/shared/components` or `src/shared/blocks`; avoid duplicate variants.

## Testing Guidelines
- No dedicated automated tests yet; rely on `pnpm lint` plus targeted manual checks (auth flows, billing callbacks, AI endpoints, locale switching).
- When adding tests, follow filename pattern `*.test.ts[x]` near the code or in `__tests__`; cover API routes and critical UI flows.

## Commit & Pull Request Guidelines
- Use clear, imperative commit messages (Conventional style encouraged).
- PRs should include: concise summary, linked issues, screenshots/GIFs for UI changes, notes on env vars/migrations, and validation steps (commands run).
- Ensure migrations and generated artifacts are committed when schema or auth types change.

## Security & Configuration Tips
- Never commit secrets; keep `.env` local and add provider keys (AI, payment, storage, analytics) there.
- Verify `next.config.mjs`/`source.config.ts` settings before deploy; pick the correct edge/runtime for Vercel vs Cloudflare.
- For content changes, update both `content/` MDX and matching locale JSON under `src/config/locale/messages/` to keep translations in sync.
