# Repository Guidelines

## Project Structure & Module Organization
- Backend TypeScript lives in `src/` (entry `src/server.ts`, routing in `src/routes/`, middleware in `src/middleware/`, services and utils in `src/services/` and `src/utils/`).
- Frontend React app lives in `src/web/` with views under `chat/`, `components/`, `hooks/`, and `inspector/`; static assets in `public/`; bundled output in `dist/`.
- Tests sit in `tests/` (`unit/`, `integration/`, shared `utils/`, and `__mocks__/`); Vitest setup in `tests/setup.ts`.
- Build artifacts and CLI binaries are emitted to `dist/`; keep source-only changes out of `dist/`.

## Build, Test, and Development Commands
- `npm run dev` — start the server in watch mode (Node 20+).
- `npm run dev:web` — run the Vite dev server for the UI.
- `npm run build` — clean, build web assets, compile TypeScript, and prepare the MCP server binary.
- `npm start` — run the compiled server from `dist/`.
- `npm test` / `npm run unit-tests` / `npm run integration-tests` — execute Vitest suites (use `npm run test:watch` during development, `npm run test:coverage` for coverage).
- `npm run lint` and `npm run typecheck` — enforce ESLint rules and TypeScript types before opening a PR.

## Coding Style & Naming Conventions
- TypeScript/React with 2-space indentation and ES module syntax; prefer named exports for shared utilities.
- Follow ESLint config in `eslint.config.js` (no unused vars, `no-console` warnings except for `warn`/`error`, `any` discouraged).
- Tests use `.test.ts`/`.test.tsx` suffixes; colocate helpers in `tests/utils/` and mocks in `tests/__mocks__/`.
- Keep filenames kebab-case for scripts and lowercase-dash for directories; React components in `src/web/components/` use PascalCase.

## Testing Guidelines
- Vitest is the testing framework; `happy-dom` powers DOM tests. Import `tests/setup.ts` where needed.
- Cover new routes, services, and UI hooks; favor fast unit tests, with integration under `tests/integration/` for server endpoints.
- Add payload/edge-case checks for new handlers and a regression test for any reproduced bug.

## Commit & Pull Request Guidelines
- Use concise, imperative commit messages (`feat: add route guard`, `fix: handle missing session`); keep related changes together.
- PRs should describe intent, list key changes, and reference issues. Include test evidence (`npm test`, coverage diffs) and screenshots for UI updates.
- Avoid committing build outputs (`dist/`) unless releasing; keep `node_modules/` out of version control.

## Security & Configuration Tips
- Keep secrets out of the repo; prefer environment variables and `.env` ignored by VCS.
- Validate incoming payloads in routes/middleware, and log via `src/services/logger.ts` instead of `console.log`.
