# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

# CUI Server - Web UI Agent Platform

CUI Server is a Web UI Agent Platform that bridges Claude Code (an AI agent CLI) with a modern web interface. It acts as middleware that orchestrates Claude Code processes, manages conversations, handles permissions, and provides a React-based UI for interactive AI-assisted development workflows.

## Development Commands

```bash
# Development
npm run dev              # Start backend server in watch mode (tsx watch)
npm run dev:web          # Start Vite dev server for frontend

# Building
npm run build            # Full production build (web + TS + MCP server)
npm run build:web        # Build frontend only
npm run build:mcp        # Make MCP server executable
npm start                # Run production build

# Testing
npm test                 # Run all tests
npm run test:debug       # Run tests with debug logging
npm run unit-tests       # Unit tests only
npm run integration-tests # Integration tests only
npm run test:coverage    # Coverage report
npm test -- filename.test.ts  # Run specific test file
npm test -- --testNamePattern="pattern"  # Run tests matching pattern

# Quality
npm run lint             # ESLint
npm run typecheck        # TypeScript type checking
```

## Project Architecture

### High-Level Structure

```
Frontend (React + Vite)
    ↓ HTTP/SSE
Express Server + Routes
    ↓
Services Layer (Business Logic)
    ↓
External Systems (Claude CLI, MCP Server, File System, Gemini AI)
```

The architecture is **event-driven** and **service-oriented**:
- **Server-Sent Events (SSE)** provide real-time streaming to web clients
- **ClaudeProcessManager** spawns and manages Claude CLI child processes
- **StreamManager** broadcasts events to all connected clients
- **MCP Server** runs as a separate process for tool permission handling

### Key Directories

```
src/
├── server.ts                  # CLI entry point
├── cui-server.ts              # Main server orchestrator
├── routes/                    # HTTP endpoint handlers
├── services/                  # Core business logic (26 files)
├── middleware/                # Express middleware
├── types/                     # TypeScript interfaces
├── mcp-server/               # Model Context Protocol server
└── web/                       # React frontend
    ├── chat/                  # Main chat UI
    ├── inspector/             # Code inspector UI
    └── components/            # Shared components
```

### Critical Services

**ClaudeProcessManager** (`services/claude-process-manager.ts`)
- Spawns Claude CLI processes using Node.js child_process
- Parses JSONL stream output from Claude
- Maps streaming IDs to Claude session IDs
- Handles process lifecycle and cleanup
- Injects MCP configuration via environment variables

**StreamManager** (`services/stream-manager.ts`)
- Manages Server-Sent Events (SSE) connections
- Broadcasts events to all connected clients per streaming session
- Sends heartbeats every 30 seconds
- Handles client disconnection cleanup

**ConversationStatusManager** (`services/conversation-status-manager.ts`)
- Maps Claude session IDs ↔ CUI streaming IDs
- Stores conversation context (prompt, working directory, model)
- Provides optimistic UI updates before Claude CLI writes to disk
- Emits session lifecycle events

**ClaudeHistoryReader** (`services/claude-history-reader.ts`)
- Reads Claude CLI history from `~/.claude/conversations/`
- Parses JSONL message files
- Fetches conversation summaries with filtering and pagination

**PermissionTracker** + **MCP Server** (`services/permission-tracker.ts`, `mcp-server/index.ts`)
- Intercepts tool execution requests from Claude
- Shows permission dialogs in UI
- Sends approval/denial back to Claude via MCP protocol

### Data Flow: Starting a Conversation

```
POST /api/conversations/start
  ↓
ClaudeProcessManager.startConversation()
  ↓
Spawn: claude code --cwd=... --prompt="..." (with env vars)
  ↓
Parse JSONL stream:
  - 'init' message → ConversationStatusManager.registerActiveSession()
  - 'assistant'/'user'/'result' → StreamManager.broadcast()
  ↓
Return { streamingId, claudeSessionId } to client
  ↓
Client connects to GET /api/streaming/:streamingId (SSE)
  ↓
Real-time updates streamed to UI
```

### Data Flow: Permission Handling

```
Claude attempts to execute a tool
  ↓
MCP Server intercepts via approval_prompt
  ↓
POST /api/permissions/notify (from MCP Server)
  ↓
PermissionTracker stores request
  ↓
StreamManager broadcasts permission event to UI
  ↓
User clicks approve/deny in dialog
  ↓
POST /api/permissions/:id/approve or /deny
  ↓
MCP Server receives response
  ↓
Claude resumes with approval/denial
```

## Key API Endpoints

| Method | Endpoint | Purpose |
|--------|----------|---------|
| POST | `/api/conversations/start` | Start new conversation with Claude |
| GET | `/api/conversations` | List all conversations |
| GET | `/api/conversations/:id` | Get conversation details and messages |
| PATCH | `/api/conversations/:id` | Update conversation (rename, etc) |
| GET | `/api/streaming/:streamingId` | SSE stream for real-time updates |
| POST | `/api/permissions/notify` | Permission request from MCP server |
| POST | `/api/permissions/:id/approve` | Approve tool permission |
| POST | `/api/permissions/:id/deny` | Deny tool permission |
| GET | `/api/sessions` | Get runtime sessions |
| GET | `/api/config` | Get configuration |

## Configuration

### CLI Arguments
```bash
cui-server \
  --port 3001 \
  --host 0.0.0.0 \
  --token my-auth-token \
  --skip-auth-token  # Skip auth (dev only)
```

### Configuration File (`~/.cui/config.json`)
Generated on first run with:
- `machineId`: Unique machine identifier
- `authToken`: 32-character hex token for authentication
- `server`: Port and host settings
- `interface`: Theme and UI preferences
- `routing`: Provider configuration (Claude, Gemini, etc)

### Environment Variables
- `NODE_ENV`: development|test|production
- `LOG_LEVEL`: debug|info|warn|error|silent
- `CUI_SERVER_URL`: MCP server configuration
- `CUI_SERVER_PORT`: MCP server port
- `CUI_STREAMING_ID`: Injected into Claude process for permission tracking

## Technology Stack

**Backend:**
- Node.js 20+, Express 4.18, TypeScript 5.3
- Logging: Pino
- Process management: Node.js child_process
- Database: better-sqlite3 (optional, for local store)

**Frontend:**
- React 18, Vite 7, React Router 6
- Styling: Tailwind CSS 4, Radix UI
- Code display: Prism.js, react-markdown
- PWA: vite-plugin-pwa

**Integrations:**
- Claude AI: @anthropic-ai/claude-code
- MCP: @modelcontextprotocol/sdk
- Google Gemini: @google/genai

## Path Aliases

The codebase uses `@/` as an alias for `src/`:
```typescript
import { ClaudeProcessManager } from '@/services/claude-process-manager';
import type { ConversationSummary } from '@/types';
```

## Testing Architecture

### Testing Philosophy

- **Prefer real implementations** over mocks when testing
- **Comprehensive unit test coverage** for all services (90%+ target)
- **Mock Claude CLI** using `tests/__mocks__/claude` script for consistent testing
- **Silent logging** in tests (LOG_LEVEL=silent) to reduce noise

### Test Structure

```
tests/
├── __mocks__
│   └── claude              # Mock Claude CLI executable
├── integration/            # Server integration tests
├── unit/                   # Service & route unit tests
├── utils/                  # Shared test helpers
└── setup.ts               # Test environment setup
```

### Mock Claude CLI

The project includes a mock Claude CLI (`tests/__mocks__/claude`) that:
- Simulates real Claude CLI behavior for testing
- Outputs valid JSONL stream format
- Supports various command line arguments
- Enables testing without requiring actual Claude CLI installation

### Testing Patterns

```typescript
// Integration test pattern with mock Claude CLI
function getMockClaudeExecutablePath(): string {
  return path.join(process.cwd(), 'tests', '__mocks__', 'claude');
}

// Server setup with random port to avoid conflicts
const serverPort = 9000 + Math.floor(Math.random() * 1000);
const server = new CUIServer({ port: serverPort });

// Override ProcessManager with mock path
const mockClaudePath = getMockClaudeExecutablePath();
const { ClaudeProcessManager } = await import('@/services/claude-process-manager');
(server as any).processManager = new ClaudeProcessManager(mockClaudePath);
```

### Test Configuration

- **Vitest** for fast and modern testing with TypeScript support
- **Path mapping** using `@/` aliases matching source structure
- **Random ports** for server tests to avoid conflicts
- **Proper cleanup** of resources and processes in tests

## Design Patterns

**Service-Oriented Architecture**
- Each service has a single responsibility
- Services are injected into routes via factory functions
- Services emit events for side effects

**Event-Driven**
- Services extend EventEmitter
- StreamManager broadcasts to multiple clients
- Process lifecycle events trigger status updates

**Singleton Pattern**
- ConfigService: Single instance manages all configuration
- Logger: Centralized logging with context

**Error Handling**
- Custom CUIError class with error codes
- Global error handler middleware
- Try-catch with logging in all routes
