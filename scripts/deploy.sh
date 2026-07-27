#!/usr/bin/env bash
# Deploy CUI Server to a remote host via rsync + docker compose.
#
# Usage:
#   ./scripts/deploy.sh user@cui-server [remote_dir]
#
# Before first run:
#   - server has docker + docker compose plugin
#   - cp .env.example .env locally and fill in CUI_DOMAIN / relay settings
#     (the .env is synced to the server alongside the code)
#   - the CUI_DOMAIN DNS A record points at the server

set -euo pipefail

HOST="${1:?usage: deploy.sh user@server [remote_dir]}"
REMOTE_DIR="${2:-~/cui-server}"
PROJECT_ROOT="$(cd "$(dirname "$0")/.." && pwd)"

if [ ! -f "${PROJECT_ROOT}/.env" ]; then
  echo "error: ${PROJECT_ROOT}/.env not found — cp .env.example .env and fill it in" >&2
  exit 1
fi

echo "==> Syncing project to ${HOST}:${REMOTE_DIR}"
rsync -az --delete \
  --exclude node_modules \
  --exclude dist \
  --exclude coverage \
  --exclude .git \
  --exclude shipany-template-main \
  --exclude 'NS800RT7P65_*' \
  --exclude process \
  --exclude '.DS_Store' \
  "${PROJECT_ROOT}/" "${HOST}:${REMOTE_DIR}/"

echo "==> Building and starting on ${HOST}"
ssh "${HOST}" "cd ${REMOTE_DIR} && docker compose up -d --build"

echo "==> Waiting for health check"
ssh "${HOST}" "cd ${REMOTE_DIR} && for i in \$(seq 1 30); do \
  docker compose ps cui | grep -q healthy && break; sleep 2; done; docker compose ps"

echo "==> Server tokens (authToken → operators, serviceToken → shipany's RUNTIME_SERVICE_TOKEN)"
ssh "${HOST}" "cd ${REMOTE_DIR} && docker compose exec cui cat /home/cui/.cui/config.json" \
  | python3 -c "import json,sys; c=json.load(sys.stdin); print('  authToken:   ', c['authToken']); print('  serviceToken:', c['serviceToken'])" \
  || echo '  (read them later with: docker compose exec cui cat /home/cui/.cui/config.json)'

echo "==> Done. CUI is served at https://\$CUI_DOMAIN via Caddy."
