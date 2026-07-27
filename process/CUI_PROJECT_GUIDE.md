# CUI (Claude Code Interface) - 项目深度指南

## 📋 项目概述

**CUI** 是一个基于 Claude Code 的 Web UI Agent 平台，为 Claude Code CLI 提供完整的 Web 界面和 API 接口。支持实时会话管理、文件操作、工具调用和流式输出。

### 🎯 核心特性
- ✅ **Claude Code 集成**: 原生 Claude Code CLI 支持
- ✅ **Web UI**: 现代化的聊天界面
- ✅ **实时流式输出**: Server-Sent Events (SSE)
- ✅ **会话管理**: 多会话并发支持
- ✅ **工具调用**: 文件读写、终端命令等
- ✅ **权限控制**: 细粒度的访问控制
- ✅ **MCP 支持**: Model Context Protocol
- ✅ **多租户**: 用户隔离和资源管理

### 🏗️ 技术栈

#### 核心框架
- **Node.js 20+**: 运行时环境
- **TypeScript 5**: 完整类型支持
- **Express.js**: REST API 服务器
- **Vite**: 前端构建工具
- **React 18**: UI 框架

#### Claude Code 集成
- **@anthropic-ai/claude-code**: Claude Code CLI
- **@anthropic-ai/sdk**: Claude API
- **@modelcontextprotocol/sdk**: MCP 协议

#### 数据存储
- **SQLite**: 会话和配置存储
- **File System**: 工作目录和文件操作

#### 前端技术
- **React**: 用户界面
- **React Router**: 路由管理
- **Tailwind CSS**: 样式系统
- **Prism.js**: 代码高亮

#### 工具集成
- **Web Push**: 推送通知
- **Pino**: 结构化日志
- **Multer**: 文件上传
- **CORS**: 跨域支持

---

## 🏛️ 架构设计

### 📁 项目结构总览

```
cui-main/
├── src/
│   ├── cui-server.ts           # 主服务器入口
│   ├── server.ts              # HTTP 服务器配置
│   ├── routes/                # API 路由
│   │   ├── sessions.routes.ts # 会话管理路由
│   │   ├── conversation.routes.ts # 对话路由
│   │   ├── filesystem.routes.ts   # 文件系统路由
│   │   ├── system.routes.ts       # 系统路由
│   │   └── streaming.routes.ts    # 流式输出路由
│   ├── services/              # 业务服务层
│   │   ├── claude-process-manager.ts  # Claude 进程管理
│   │   ├── stream-manager.ts          # 流管理
│   │   ├── runtime-session-service.ts # 运行时会话服务
│   │   ├── local-store-service.ts     # 本地存储服务
│   │   ├── conversation-status-manager.ts # 会话状态管理
│   │   └── claude-router-service.ts   # Claude 路由服务
│   ├── middleware/            # 中间件
│   │   ├── auth.ts           # 认证中间件
│   │   ├── cors-setup.ts     # CORS 配置
│   │   ├── error-handler.ts  # 错误处理
│   │   ├── query-parser.ts   # 查询解析
│   │   └── request-logger.ts # 请求日志
│   ├── utils/                # 工具函数
│   │   ├── server-startup.ts # 服务器启动
│   │   └── machine-id.ts     # 机器ID生成
│   ├── types/                # TypeScript 类型定义
│   │   ├── index.ts          # 主要类型
│   │   ├── express.ts        # Express 扩展
│   │   ├── config.ts         # 配置类型
│   │   └── router-config.ts  # 路由配置
│   └── web/                  # 前端界面
│       ├── App.tsx           # 主应用
│       ├── chat/             # 聊天界面
│       │   ├── ChatApp.tsx   # 聊天应用
│       │   ├── components/   # 聊天组件
│       │   └── contexts/     # React Context
│       ├── components/       # 共享组件
│       ├── hooks/           # React Hooks
│       ├── styles/          # 样式文件
│       └── types/           # 前端类型
├── tests/                   # 测试文件
│   ├── unit/               # 单元测试
│   ├── integration/        # 集成测试
│   └── utils/              # 测试工具
├── dist/                   # 编译输出
├── public/                 # 静态资源
└── scripts/                # 构建脚本
```

### 🔄 系统架构图

```
┌─────────────────┐    ┌──────────────────┐    ┌─────────────────┐
│   ShipAny       │    │   CUI Runtime    │    │   Claude Code   │
│   (Next.js)     │────│   (Express)      │────│   (CLI)         │
│                 │    │                  │    │                 │
│ • 用户认证      │    │ • 会话管理       │    │ • AI 推理       │
│ • 知识库管理    │    │ • 流式输出       │    │ • 工具调用      │
│ • API 代理      │    │ • 并发控制       │    │ • 文件操作      │
└─────────────────┘    └──────────────────┘    └─────────────────┘
         │                        │                        │
         └────────────────────────┴────────────────────────┘
                          REST API + SSE
```

### 🗂️ 核心模块职责

#### 1. **服务器核心** (`cui-server.ts`)
- **职责**: 服务器启动和配置
- **功能**: Express 应用初始化、路由挂载、服务启动
- **关键逻辑**: 服务编排和生命周期管理

#### 2. **Claude 进程管理** (`claude-process-manager.ts`)
- **职责**: Claude Code CLI 的启动和管理
- **功能**: 子进程创建、命令执行、输出解析
- **关键方法**:
  - `startConversation()`: 启动对话
  - `stopConversation()`: 停止对话
  - `executeCommand()`: 执行命令

#### 3. **流管理** (`stream-manager.ts`)
- **职责**: SSE 流式输出管理
- **功能**: 客户端连接管理、事件广播
- **关键方法**:
  - `addClient()`: 添加SSE客户端
  - `broadcast()`: 广播事件
  - `removeClient()`: 移除客户端

#### 4. **会话服务** (`runtime-session-service.ts`)
- **职责**: 会话生命周期管理
- **功能**: 会话创建、状态跟踪、并发控制
- **关键方法**:
  - `startSession()`: 启动会话
  - `stopSession()`: 停止会话
  - `getStreamingId()`: 获取流ID

#### 5. **本地存储** (`local-store-service.ts`)
- **职责**: 知识库文件管理
- **功能**: 文件复制、目录准备、权限控制
- **关键方法**:
  - `prepareWorkspace()`: 准备工作空间
  - `copyDocuments()`: 复制文档

---

## 🔧 核心功能模块详解

### 1. Claude Code 集成

#### 进程管理架构
```typescript
// src/services/claude-process-manager.ts
export class ClaudeProcessManager {
  private processes = new Map<string, ClaudeProcess>();

  async startConversation(
    streamingId: string,
    options: ConversationOptions
  ): Promise<void> {
    // 创建子进程
    const process = spawn('claude', args, {
      cwd: options.workingDirectory,
      stdio: ['pipe', 'pipe', 'pipe'],
    });

    // 设置进程配置
    process.stdin.write(JSON.stringify({
      allowedTools: options.allowedTools,
      disallowedTools: options.disallowedTools,
      systemPrompt: options.systemPrompt,
    }));

    this.processes.set(streamingId, process);
  }
}
```

#### 工具权限控制
```typescript
// 只读问答的工具配置
const READONLY_TOOLS = [
  'Read',      // 文件读取
  'Grep',      // 文本搜索
  'LS',        // 目录列表
  'Glob',      // 文件匹配
  // 禁用写操作工具
];

const DISALLOWED_TOOLS = [
  'Write',     // 文件写入
  'Run',       // 命令执行
  'Bash',      // Shell 命令
  // ... 其他危险工具
];
```

#### 系统提示词
```typescript
const SYSTEM_PROMPT = `
你是一个只读问答助手。
只能基于提供的知识库文档回答问题。
禁止执行任何写操作或系统命令。
如果问题超出知识库范围，请明确说明。
`;
```

### 2. 会话管理系统

#### 会话生命周期
```typescript
// src/services/runtime-session-service.ts
export class RuntimeSessionService {
  private sessions = new Map<string, SessionInfo>();
  private userSessions = new Map<string, Set<string>>();

  async startSession(options: StartSessionOptions): Promise<{ sessionId: string }> {
    // 并发控制
    if (!this.canStartSession(options.userId)) {
      throw new Error('active session limit reached');
    }

    // 创建会话
    const sessionId = generateId();
    const streamingId = generateId();

    // 准备工作空间
    await this.localStoreService.prepareWorkspace(sessionId, options.documents);

    // 启动 Claude 进程
    await this.claudeProcessManager.startConversation(streamingId, {
      workingDirectory: `/tmp/cui-runtime/${sessionId}`,
      allowedTools: READONLY_TOOLS,
      disallowedTools: DISALLOWED_TOOLS,
      systemPrompt: SYSTEM_PROMPT,
    });

    // 记录会话信息
    this.sessions.set(sessionId, {
      sessionId,
      streamingId,
      userId: options.userId,
      status: 'active',
      startTime: Date.now(),
    });

    return { sessionId };
  }
}
```

#### 并发控制策略
```typescript
private canStartSession(userId: string): boolean {
  // 用户级限制：每个用户最多1个活跃会话
  const userActiveSessions = this.userSessions.get(userId) || new Set();
  if (userActiveSessions.size >= 1) {
    return false;
  }

  // 全局限制：最多20个活跃会话
  const totalActiveSessions = Array.from(this.sessions.values())
    .filter(s => s.status === 'active').length;
  if (totalActiveSessions >= 20) {
    return false;
  }

  return true;
}
```

#### 超时管理
```typescript
// 自动停止超时会话
setInterval(() => {
  const now = Date.now();
  for (const [sessionId, session] of this.sessions) {
    if (session.status === 'active' &&
        now - session.startTime > 120000) { // 2分钟超时
      this.stopSession(sessionId);
    }
  }
}, 30000); // 每30秒检查一次
```

### 3. 流式输出系统

#### SSE 实现
```typescript
// src/routes/sessions.routes.ts
router.get('/:id/stream', (req, res) => {
  const sessionId = req.params.id;
  const streamingId = runtimeSessionService.getStreamingId(sessionId);

  if (!streamingId) {
    return res.status(404).json({ error: 'session not found' });
  }

  // 设置 SSE 头
  res.writeHead(200, {
    'Content-Type': 'text/event-stream',
    'Cache-Control': 'no-cache',
    'Connection': 'keep-alive',
    'Access-Control-Allow-Origin': '*',
  });

  // 连接到流管理器
  streamManager.addClient(streamingId, res);
});
```

#### 流管理器
```typescript
// src/services/stream-manager.ts
export class StreamManager {
  private clients = new Map<string, Response[]>();

  addClient(streamingId: string, res: Response): void {
    if (!this.clients.has(streamingId)) {
      this.clients.set(streamingId, []);
    }
    this.clients.get(streamingId)!.push(res);

    // 客户端断开处理
    res.on('close', () => {
      const clients = this.clients.get(streamingId) || [];
      const index = clients.indexOf(res);
      if (index > -1) {
        clients.splice(index, 1);
      }
    });
  }

  broadcast(streamingId: string, event: StreamEvent): void {
    const clients = this.clients.get(streamingId) || [];
    const data = `data: ${JSON.stringify(event)}\n\n`;

    clients.forEach(client => {
      client.write(data);
    });
  }
}
```

### 4. 工作空间管理

#### 本地存储服务
```typescript
// src/services/local-store-service.ts
export class LocalStoreService {
  private baseDir = '/tmp/cui-runtime';

  async prepareWorkspace(
    sessionId: string,
    documents: Array<{ storageKey: string; filename: string }>
  ): Promise<void> {
    const workspaceDir = path.join(this.baseDir, sessionId);
    const kbDir = path.join(workspaceDir, 'kb');

    // 创建目录
    await fs.mkdir(kbDir, { recursive: true });

    // 复制文档
    for (const doc of documents) {
      const sourcePath = path.join('./local-kb-store', doc.storageKey);
      const targetPath = path.join(kbDir, doc.filename);

      await fs.copyFile(sourcePath, targetPath);
    }
  }
}
```

### 5. 前端界面系统

#### 聊天界面架构
```typescript
// src/web/chat/ChatApp.tsx
export function ChatApp() {
  const [conversations, setConversations] = useState<Conversation[]>([]);
  const [currentConversation, setCurrentConversation] = useState<string | null>(null);

  return (
    <div className="flex h-screen">
      <ConversationList
        conversations={conversations}
        currentId={currentConversation}
        onSelect={setCurrentConversation}
      />
      <ChatInterface
        conversationId={currentConversation}
        onNewMessage={handleNewMessage}
      />
    </div>
  );
}
```

#### 流式消息处理
```typescript
// src/web/chat/hooks/useStreaming.ts
export function useStreaming(conversationId: string) {
  const [messages, setMessages] = useState<Message[]>([]);
  const [isStreaming, setIsStreaming] = useState(false);

  useEffect(() => {
    if (!conversationId) return;

    const eventSource = new EventSource(`/api/stream/${conversationId}`);

    eventSource.onmessage = (event) => {
      const data = JSON.parse(event.data);
      if (data.type === 'token') {
        setMessages(prev => updateLastMessage(prev, data.content));
      } else if (data.type === 'done') {
        setIsStreaming(false);
      }
    };

    return () => eventSource.close();
  }, [conversationId]);

  return { messages, isStreaming };
}
```

---

## 🌐 API 接口设计

### 会话管理 API

#### 启动会话
```typescript
// POST /sessions/start
interface StartSessionRequest {
  userId: string;
  question: string;
  documents: Array<{
    storageKey: string;
    filename: string;
  }>;
}

interface StartSessionResponse {
  sessionId: string;
}

// 实现 (src/routes/sessions.routes.ts)
router.post('/start', async (req, res) => {
  const { userId, question, documents = [] } = req.body;

  if (!userId || !question) {
    return res.status(400).json({ error: 'userId and question are required' });
  }

  try {
    const { sessionId } = await runtimeSessionService.startSession({
      userId,
      question,
      documents,
    });
    return res.json({ sessionId });
  } catch (error: any) {
    const message = error?.message || 'failed to start session';
    const status = message.includes('active session') ? 429 : 400;
    return res.status(status).json({ error: message });
  }
});
```

#### 流式输出
```typescript
// GET /sessions/:id/stream
// 返回 Server-Sent Events 流
router.get('/:id/stream', (req, res) => {
  const sessionId = req.params.id;
  const streamingId = runtimeSessionService.getStreamingId(sessionId);

  if (!streamingId) {
    return res.status(404).json({ error: 'session not found' });
  }

  // SSE 头设置
  res.writeHead(200, {
    'Content-Type': 'text/event-stream',
    'Cache-Control': 'no-cache',
    'Connection': 'keep-alive',
  });

  streamManager.addClient(streamingId, res);
});
```

#### 停止会话
```typescript
// POST /sessions/:id/stop
router.post('/:id/stop', async (req, res) => {
  const sessionId = req.params.id;
  const stopped = await runtimeSessionService.stopSession(sessionId);

  if (!stopped) {
    return res.status(404).json({ error: 'session not found' });
  }

  return res.json({ ok: true });
});
```

### 对话管理 API

#### 发送消息
```typescript
// POST /conversations/:id/messages
interface SendMessageRequest {
  content: string;
  role: 'user' | 'assistant';
}

interface SendMessageResponse {
  messageId: string;
}

// Claude Code 集成
router.post('/:conversationId/messages', async (req, res) => {
  const { conversationId } = req.params;
  const { content } = req.body;

  // 发送到 Claude 进程
  const result = await claudeProcessManager.sendMessage(conversationId, content);

  return res.json({ messageId: result.id });
});
```

### 文件系统 API

#### 列出目录
```typescript
// GET /filesystem/ls?path=/tmp/workspace
router.get('/ls', async (req, res) => {
  const { path } = req.query;

  try {
    const files = await fileSystemService.listDirectory(path);
    return res.json({ files });
  } catch (error) {
    return res.status(500).json({ error: 'failed to list directory' });
  }
});
```

#### 读取文件
```typescript
// GET /filesystem/read?path=/tmp/workspace/file.txt
router.get('/read', async (req, res) => {
  const { path } = req.query;

  try {
    const content = await fileSystemService.readFile(path);
    return res.json({ content });
  } catch (error) {
    return res.status(500).json({ error: 'failed to read file' });
  }
});
```

---

## 🗄️ 数据存储设计

### SQLite 数据库设计

#### 会话表
```sql
CREATE TABLE conversations (
  id TEXT PRIMARY KEY,
  user_id TEXT NOT NULL,
  title TEXT,
  status TEXT DEFAULT 'active',
  created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
  updated_at DATETIME DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE conversation_messages (
  id TEXT PRIMARY KEY,
  conversation_id TEXT NOT NULL,
  role TEXT NOT NULL, -- 'user' | 'assistant'
  content TEXT NOT NULL,
  created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
  FOREIGN KEY (conversation_id) REFERENCES conversations(id) ON DELETE CASCADE
);
```

#### 权限表
```sql
CREATE TABLE users (
  id TEXT PRIMARY KEY,
  username TEXT UNIQUE,
  hashed_password TEXT,
  role TEXT DEFAULT 'user',
  created_at DATETIME DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE permissions (
  id TEXT PRIMARY KEY,
  user_id TEXT NOT NULL,
  resource TEXT NOT NULL, -- 'filesystem' | 'conversation' | 'system'
  action TEXT NOT NULL,   -- 'read' | 'write' | 'execute'
  allowed BOOLEAN DEFAULT TRUE,
  FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);
```

#### 系统配置表
```sql
CREATE TABLE config (
  key TEXT PRIMARY KEY,
  value TEXT NOT NULL,
  description TEXT,
  updated_at DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 默认配置
INSERT INTO config (key, value, description) VALUES
  ('max_concurrent_sessions', '20', '最大并发会话数'),
  ('session_timeout_minutes', '120', '会话超时时间(分钟)'),
  ('workspace_base_dir', '/tmp/cui-runtime', '工作空间基础目录');
```

### 文件系统结构

```
/tmp/cui-runtime/
├── {sessionId}/
│   ├── kb/           # 知识库文档
│   │   ├── doc1.md
│   │   ├── doc2.md
│   │   └── ...
│   └── workspace/    # Claude 工作目录
│       ├── .claude/  # Claude 内部文件
│       └── ...
└── ...
```

---

## ⚙️ 配置说明

### 环境变量配置

#### 核心配置
```bash
# 服务器配置
NODE_ENV=development
PORT=3101
HOST=localhost

# Claude Code 配置
CLAUDE_CODE_PATH=/usr/local/bin/claude

# 存储配置
WORKSPACE_BASE_DIR=/tmp/cui-runtime
LOCAL_KB_STORE_DIR=./local-kb-store

# 数据库配置
DATABASE_PATH=./cui.db

# 日志配置
LOG_LEVEL=info
LOG_FILE=./logs/cui.log
```

#### 高级配置
```bash
# 并发控制
MAX_CONCURRENT_SESSIONS=20
SESSION_TIMEOUT_MINUTES=120

# 工具权限
ALLOWED_TOOLS=Read,Grep,LS,Glob
DISALLOWED_TOOLS=Write,Run,Bash,MV,CP,RM

# CORS 配置
CORS_ORIGIN=http://localhost:3002
```

### 配置文件

#### 主要配置文件 (`~/.cui/config.json`)
```json
{
  "machineId": "mac-minilocal-572093d2807c0382",
  "port": 3101,
  "host": "localhost",
  "overrides": ["port"],
  "logLevel": "info",
  "workspace": {
    "baseDir": "/tmp/cui-runtime",
    "cleanupInterval": 3600000
  },
  "claude": {
    "allowedTools": ["Read", "Grep", "LS", "Glob"],
    "disallowedTools": ["Write", "Run", "Bash"],
    "systemPrompt": "你是只读问答助手..."
  },
  "concurrency": {
    "maxSessionsPerUser": 1,
    "maxTotalSessions": 20,
    "sessionTimeoutMs": 120000
  }
}
```

---

## 🚀 开发指南

### 本地开发环境搭建

#### 1. 环境准备
```bash
# 安装 Node.js 20+
node --version  # 应 >= 20.19.0

# 安装 Claude Code CLI
npm install -g @anthropic-ai/claude-code

# 克隆项目
git clone <repository-url>
cd cui-main

# 安装依赖
npm install
```

#### 2. 配置环境
```bash
# 复制配置
cp config.example.json ~/.cui/config.json

# 编辑配置
vim ~/.cui/config.json
```

#### 3. 启动开发服务器
```bash
# 启动后端 API
npm run dev -- --port 3101

# 启动前端界面 (新终端)
npm run dev:web
```

### 常用开发命令

```bash
# 开发
npm run dev              # 启动 API 服务器
npm run dev:web          # 启动前端界面
npm run build            # 生产构建
npm start                # 生产启动

# 测试
npm test                 # 运行所有测试
npm run unit-tests       # 单元测试
npm run integration-tests # 集成测试

# 代码质量
npm run lint             # ESLint 检查
npm run typecheck        # TypeScript 检查
```

### 核心开发模式

#### 1. 添加新路由
```typescript
// src/routes/your-feature.routes.ts
import { Router } from 'express';

export function createYourFeatureRoutes(services: any): Router {
  const router = Router();

  router.get('/your-endpoint', async (req, res) => {
    // 实现逻辑
    return res.json({ data: 'result' });
  });

  return router;
}

// src/cui-server.ts 中挂载
app.use('/your-feature', createYourFeatureRoutes(services));
```

#### 2. 添加新服务
```typescript
// src/services/your-service.ts
export class YourService {
  constructor(private config: Config) {}

  async yourMethod(): Promise<Result> {
    // 实现逻辑
  }
}

// src/cui-server.ts 中注入
const yourService = new YourService(config);
const services = { yourService, /* ... */ };
```

#### 3. 添加前端组件
```typescript
// src/web/components/YourComponent.tsx
interface YourComponentProps {
  data: any;
  onAction: (action: string) => void;
}

export function YourComponent({ data, onAction }: YourComponentProps) {
  return (
    <div>
      <h3>{data.title}</h3>
      <button onClick={() => onAction('click')}>Action</button>
    </div>
  );
}
```

### API 开发模式

#### REST API 开发
```typescript
// src/routes/api.routes.ts
router.post('/your-api', async (req, res) => {
  try {
    const { param } = req.body;

    // 验证输入
    if (!param) {
      return res.status(400).json({ error: 'param is required' });
    }

    // 调用服务
    const result = await yourService.process(param);

    // 返回结果
    return res.json({ data: result });
  } catch (error) {
    console.error('API error:', error);
    return res.status(500).json({ error: 'internal server error' });
  }
});
```

#### SSE 流式 API
```typescript
// src/routes/stream.routes.ts
router.get('/your-stream/:id', (req, res) => {
  const { id } = req.params;

  // SSE 头
  res.writeHead(200, {
    'Content-Type': 'text/event-stream',
    'Cache-Control': 'no-cache',
  });

  // 发送初始数据
  res.write(`data: ${JSON.stringify({ type: 'start', id })}\n\n`);

  // 模拟流式数据
  const interval = setInterval(() => {
    res.write(`data: ${JSON.stringify({ type: 'update', timestamp: Date.now() })}\n\n`);
  }, 1000);

  // 清理
  req.on('close', () => clearInterval(interval));
});
```

---

## 🔍 测试策略

### 单元测试
```typescript
// tests/unit/services/claude-process-manager.test.ts
import { describe, it, expect, vi } from 'vitest';
import { ClaudeProcessManager } from '@/services/claude-process-manager.js';

describe('ClaudeProcessManager', () => {
  it('should start conversation successfully', async () => {
    const manager = new ClaudeProcessManager();
    const options = {
      streamingId: 'test-stream',
      workingDirectory: '/tmp/test',
      allowedTools: ['Read'],
    };

    await expect(manager.startConversation('test-stream', options))
      .resolves.toBeUndefined();
  });
});
```

### 集成测试
```typescript
// tests/integration/sessions-integration.test.ts
import request from 'supertest';
import { app } from '@/server.js';

describe('Sessions API Integration', () => {
  it('should create and stream session', async () => {
    // 创建会话
    const createRes = await request(app)
      .post('/sessions/start')
      .send({
        userId: 'test-user',
        question: 'What is AI?',
        documents: [],
      });

    expect(createRes.status).toBe(200);
    const { sessionId } = createRes.body;

    // 测试流式输出
    const streamRes = await request(app)
      .get(`/sessions/${sessionId}/stream`);

    expect(streamRes.status).toBe(200);
    expect(streamRes.headers['content-type']).toContain('text/event-stream');
  });
});
```

---

## 🚀 部署指南

### Docker 部署
```dockerfile
# Dockerfile
FROM node:20-alpine

WORKDIR /app

# 安装 Claude Code CLI
RUN npm install -g @anthropic-ai/claude-code

# 复制源代码
COPY package*.json ./
RUN npm ci --only=production

COPY . .

# 构建
RUN npm run build

# 暴露端口
EXPOSE 3101

# 启动
CMD ["npm", "start"]
```

### Docker Compose 部署
```yaml
# docker-compose.yml
version: '3.8'

services:
  cui-runtime:
    build: .
    ports:
      - "3101:3101"
    volumes:
      - ./data:/app/data
      - /tmp/cui-runtime:/tmp/cui-runtime
    environment:
      - NODE_ENV=production
      - PORT=3101
    restart: unless-stopped
```

### 生产环境配置
```bash
# 环境变量
NODE_ENV=production
PORT=3101
LOG_LEVEL=warn

# 持久化存储
WORKSPACE_BASE_DIR=/data/workspace
DATABASE_PATH=/data/cui.db

# 监控
HEALTH_CHECK_ENABLED=true
METRICS_ENABLED=true
```

---

## 📚 扩展开发

### 添加新的 Claude 工具
```typescript
// src/services/claude-process-manager.ts
const NEW_TOOLS = [
  // ... 现有工具
  'YourTool',  // 新工具名称
];

// 在启动对话时配置
await this.processManager.startConversation(streamingId, {
  allowedTools: [...READONLY_TOOLS, ...NEW_TOOLS],
  // ...
});
```

### 添加新的存储后端
```typescript
// src/services/storage-service.ts
export class CloudStorageService implements StorageService {
  async storeFile(file: Buffer, key: string): Promise<void> {
    // 实现云存储逻辑
  }

  async getFile(key: string): Promise<Buffer> {
    // 实现云存储逻辑
  }
}
```

### 添加新的认证方式
```typescript
// src/middleware/auth.ts
export function jwtAuthMiddleware(req: Request, res: Response, next: NextFunction) {
  const token = req.headers.authorization?.replace('Bearer ', '');

  if (!token) {
    return res.status(401).json({ error: 'no token provided' });
  }

  try {
    const payload = jwt.verify(token, JWT_SECRET);
    req.user = payload;
    next();
  } catch (error) {
    return res.status(401).json({ error: 'invalid token' });
  }
}
```

---

## 🔍 故障排除

### 常见问题

#### 1. Claude Code 启动失败
```bash
# 检查 Claude CLI 安装
which claude
claude --version

# 检查权限
ls -la $(which claude)

# 查看错误日志
tail -f logs/cui.log
```

#### 2. 会话无法启动
```bash
# 检查工作目录权限
ls -la /tmp/cui-runtime/

# 检查并发限制
curl http://localhost:3101/system/status

# 查看详细日志
LOG_LEVEL=debug npm run dev
```

#### 3. SSE 连接断开
```bash
# 检查网络配置
curl -H "Accept: text/event-stream" http://localhost:3101/sessions/test/stream

# 检查防火墙
sudo ufw status
sudo iptables -L
```

#### 4. 内存泄漏
```bash
# 监控进程
ps aux | grep cui
top -p $(pgrep -f cui)

# 检查会话清理
curl http://localhost:3101/system/sessions
```

---

## 📖 相关资源

- [Claude Code 文档](https://docs.anthropic.com/claude/docs/claude-code)
- [Model Context Protocol](https://modelcontextprotocol.io)
- [Express.js 文档](https://expressjs.com)
- [TypeScript 手册](https://www.typescriptlang.org/docs)
- [Vite 文档](https://vitejs.dev)

---

*本文档基于 CUI v0.6.3 编写，如有更新请以最新代码为准。*
