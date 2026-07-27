# CUI Server — team deployment image
# Build: docker build -t cui-server .
# Run:   docker run -p 3001:3001 -v cui-data:/home/cui/.cui cui-server

FROM node:22-bookworm-slim AS build
WORKDIR /app
COPY package.json package-lock.json ./
RUN npm ci
COPY . .
RUN npm run build

FROM node:22-bookworm-slim
ENV NODE_ENV=production

# Claude CLI needs git for repo-aware features
RUN apt-get update \
  && apt-get install -y --no-install-recommends git ca-certificates \
  && rm -rf /var/lib/apt/lists/*

# Run as a non-root user; the container is the process-isolation boundary
RUN useradd --create-home --shell /bin/bash cui
WORKDIR /app

COPY --from=build /app/package.json /app/package-lock.json ./
COPY --from=build /app/scripts ./scripts
# Production deps include @anthropic-ai/claude-code, so the claude binary
# lands in node_modules/.bin where ClaudeProcessManager expects it
RUN npm ci --omit=dev && npm cache clean --force
COPY --from=build /app/dist ./dist
RUN node scripts/postinstall.js

RUN chown -R cui:cui /app
USER cui

# Config, per-user data and workspaces live under ~/.cui — mount a volume here
VOLUME ["/home/cui/.cui"]

EXPOSE 3001
CMD ["node", "dist/server.js", "--host", "0.0.0.0", "--port", "3001"]
