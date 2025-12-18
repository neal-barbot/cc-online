---
name: ShipAny+CUI MVP
overview: 在本地先用“单KB + 本地目录模拟OSS + ShipAny转发SSE”的方式跑通端到端问答链路；复用现有CUI Server 作为 Runtime，后续再切换到阿里云OSS与内网部署。
todos:
  - id: shipany-kb-document-table
    content: 在ShipAny的Drizzle schema新增kb_document表，并生成/迁移数据库
    status: completed
    progress: 已新增kb_document表(schema与手写迁移0001)，模型封装与本地保存服务完成；单元测试通过 (kb-document.test.ts, kb-local-store.test.ts)。
  - id: shipany-upload-md
    content: 实现管理员上传md到本地模拟存储目录并写入kb_document记录的API与最简页面/入口
    status: completed
    progress: 新增POST /api/kb/upload-md，admin页面/admin/kb与导航入口，表单上传到LOCAL_KB_STORE_DIR并写入kb_document；Vitest覆盖上传服务和模型。
    dependencies:
      - shipany-kb-document-table
  - id: runtime-sessions-api
    content: 在CUI Server中新增/sessions start/stream/stop接口，维护sessionId->streamingId映射并通过SSE输出
    status: completed
    progress: 新增RuntimeSessionService + LocalStoreService，限制并发/超时；路由/sessions/start|:id/stream|:id/stop接入StreamManager；单元测试覆盖。
  - id: runtime-local-store-workspace
    content: 实现LocalStoreService把storageKey对应md文件准备到workspace/kb/，并在start时强制只读工具与systemPrompt
    status: completed
    progress: LocalStoreService复制校验markdown到workspace/kb，RuntimeSessionService强制只读工具与systemPrompt；相关测试通过。
    dependencies:
      - runtime-sessions-api
  - id: shipany-qa-start-and-stream-proxy
    content: 实现ShipAny的/api/qa/start调用Runtime启动会话，以及/api/qa/stream转发Runtime SSE到浏览器
    status: completed
    progress: 新增/api/qa/start与/api/qa/stream调用Runtime_BASE_URL，汇总上传的kb_document；Vitest覆盖start/stream代理。
    dependencies:
      - shipany-upload-md
      - runtime-local-store-workspace
---

# ShipAny 主站 + CUI Runtime（复用现有CUI Server）本地MVP方案

## 目标（MVP）

- ShipAny 负责登录与页面入口，提供“上传md到知识库 + 发起问答 + 流式显示答案”。
- CUI 作为 Runtime：下载/准备 workspace（本地模拟OSS），spawn Claude Code CLI，SSE 推送输出。
- 单KB（全站共享）、只读问答（禁联网、禁写、超时/并发限制）。

## 架构与数据流

```mermaid
sequenceDiagram
participant Browser as Browser
participant ShipAny as ShipAny_Next
participant Runtime as CUI_Runtime
participant Store as LocalStore
participant Claude as ClaudeCode_CLI

Browser->>ShipAny: POST /api/qa/start(question)
ShipAny->>ShipAny: DB查询kb_document
ShipAny->>Runtime: POST /sessions/start(userId,question,documents)
Runtime->>Store: 下载documents到workspace/kb/
Runtime->>Claude: spawn claude (cwd=workspace,allowedTools)
Claude-->>Runtime: stream-json输出
Browser->>ShipAny: GET /api/qa/stream?sessionId=...
ShipAny->>Runtime: GET /sessions/:id/stream (SSE转发)
Runtime-->>ShipAny: SSE
ShipAny-->>Browser: SSE
```

## 关键决策（你已确认）

- **Runtime 形态**：复用现有 CUI Server（同仓加路由/服务）。
- **本地存储**：本地目录模拟 OSS（后续再替换为阿里云 OSS SDK）。

## ShipAny 侧改动（shipany-template-main）

### 1) 数据表（最小新增）

- 在 Drizzle schema 增加 `kb_document`（全站单KB）：`id, filename, storage_key, status, createdAt, updatedAt`。
- 本地存储的 `storage_key` 指向某个本地目录下的文件（例如 `kb/<id>.md`）。

### 2) 管理员上传接口（MVP）

- 新增 `POST /api/kb/upload-md`
  - 校验管理员（可先用现有 RBAC/或临时白名单 email）。
  - 接收 md 文件（multipart），保存到本地模拟存储目录（例如 `./local-kb-store/`）。
  - 写入 `kb_document` 记录。

### 3) 问答接口（MVP）

- 新增 `POST /api/qa/start`
  - 校验已登录。
  - 查询 `kb_document`（status=uploaded）。
  - 调用 Runtime：`POST {RUNTIME_BASE_URL}/sessions/start`，传 `{ userId, question, documents:[{storageKey, filename}] }`。
  - 返回 `{ sessionId }`。

### 4) SSE 转发（统一域名）

- 新增 `GET /api/qa/stream?sessionId=...`
  - 以 fetch 打开 Runtime 的 `/sessions/:id/stream`。
  - 将响应头与 body **流式 pipe** 给浏览器（禁用缓冲）。

### 5) 本地调试配置

- `.env.local`：`RUNTIME_BASE_URL=http://localhost:3101`、`LOCAL_KB_STORE_DIR=...`。

## CUI Runtime 侧改动（cui-main）

### 1) 新增 sessions 路由

- 新增路由挂载：`/sessions`（与现有 `/api/...` 并列，或放入 `/api/runtime/...` 也可）。
- 接口：
  - `POST /sessions/start`
  - `GET /sessions/:id/stream`（SSE）
  - `POST /sessions/:id/stop`

### 2) workspace 准备（本地模拟OSS）

- 新增 `LocalStoreService`：根据 `storageKey` 将文件复制/硬链到 `WORKSPACE_ROOT/<sessionId>/kb/`。
- `WORKSPACE_ROOT` 默认为 `/tmp/cui-runtime`（可配置）。

### 3) 启动 Claude Code 会话（复用现有能力）

- 复用 `ClaudeProcessManager.startConversation()`。
- 强制参数：
  - `workingDirectory = workspace/<sessionId>`
  - `allowedTools = ['Read','Grep','Glob','LS']`（按实际 Claude Code tool 名称调整）
  - `disallowedTools` 覆盖写/执行类
  - `systemPrompt` 写死只读规则（禁联网、只允许基于 kb/）
- 维护内存映射：`sessionId -> streamingId`。

### 4) SSE 输出

- `GET /sessions/:id/stream`：复用现有 StreamManager 逻辑，把 `streamingId` 对应的事件以 SSE 输出。

### 5) 并发与超时（MVP 级）

- 简单内存限流：
  - 每 userId 同时 1 个 active session
  - 全局 active sessions 上限（例如 20）
- 超时：每 session 120s 到点调用 `stopConversation()`。

## 本地运行步骤（建议）

- 启动 ShipAny（Next）：`pnpm dev`
- 启动 CUI Runtime（复用 CUI server）：`npm run dev`（监听 3101 或你指定端口）
- 用管理员账号上传 2-3 个 md
- 在问答页面提问，确认能流式输出

## 后续迭代（不纳入MVP）

- 替换 LocalStoreService 为 Aliyun OSS SDK 下载（保持接口不变）。
- 引用展示（sources）与 PG FTS 预索引。
- 从“全站单KB”升级为“团队单KB”再升级为“多KB”。
