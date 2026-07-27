# ShipAny SaaS Template - 项目深度指南

## 📋 项目概述

**ShipAny** 是一个基于 Next.js 16 + TypeScript 的全栈 SaaS 应用模板，专为 AI 应用开发设计。提供了完整的用户管理系统、支付系统、权限控制和多租户架构。

### 🎯 核心特性
- ✅ **用户认证**: Better Auth + 多社交登录
- ✅ **支付系统**: Stripe + PayPal 集成
- ✅ **权限管理**: RBAC (Role-Based Access Control)
- ✅ **多租户**: 企业级数据隔离
- ✅ **国际化**: 多语言支持 (中英文)
- ✅ **主题系统**: 深色/浅色主题切换
- ✅ **AI 集成**: 多种 AI 服务提供商
- ✅ **文档系统**: MDX + Fuma Docs
- ✅ **实时聊天**: WebSocket 支持

### 🏗️ 技术栈

#### 前端框架
- **Next.js 16**: App Router + Turbopack
- **React 19**: 最新 React 特性
- **TypeScript 5**: 完整类型支持
- **Tailwind CSS 4**: 现代化样式系统

#### UI 组件库
- **Radix UI**: 无障碍访问组件
- **shadcn/ui**: 基于 Radix 的组件库
- **Lucide React**: 图标库
- **Framer Motion**: 动画库

#### 后端服务
- **Better Auth**: 现代认证库
- **Drizzle ORM**: 类型安全数据库操作
- **PostgreSQL**: 主数据库
- **Redis**: 缓存和会话存储

#### AI & 扩展服务
- **Vercel AI SDK**: AI 服务集成
- **Stripe/PayPal**: 支付处理
- **Resend**: 邮件服务
- **Cloudflare R2**: 对象存储

---

## 🏛️ 架构设计

### 📁 项目结构总览

```
shipany-template-main/
├── src/
│   ├── app/                 # Next.js App Router 路由
│   │   ├── [locale]/        # 国际化路由
│   │   │   ├── (auth)/      # 认证页面
│   │   │   ├── (admin)/     # 管理员页面
│   │   │   ├── (landing)/   # 着陆页
│   │   │   └── (chat)/      # 聊天功能
│   │   └── api/             # API 路由
│   ├── core/                # 核心服务层
│   │   ├── auth/           # 认证服务
│   │   ├── db/             # 数据库配置
│   │   ├── i18n/           # 国际化
│   │   ├── rbac/           # 权限控制
│   │   └── theme/          # 主题系统
│   ├── extensions/          # 第三方集成
│   │   ├── ai/             # AI 服务
│   │   ├── payment/        # 支付服务
│   │   ├── storage/        # 存储服务
│   │   └── analytics/      # 分析服务
│   ├── shared/             # 共享组件和逻辑
│   │   ├── blocks/         # UI 组件块
│   │   ├── components/     # 基础组件
│   │   ├── hooks/          # React Hooks
│   │   ├── lib/            # 工具库
│   │   ├── models/         # 数据模型
│   │   ├── services/       # 业务服务
│   │   └── types/          # TypeScript 类型
│   └── themes/             # 主题定制
├── config/                 # 配置文件
│   ├── db/schema.ts        # 数据库 Schema
│   ├── index.ts           # 主配置文件
│   └── locale/            # 国际化配置
└── public/                # 静态资源
```

### 🔄 数据流架构

```
浏览器 ←→ Next.js (SSR/SSG) ←→ API Routes ←→ Services ←→ Database
    ↑                                    ↑
    └───────── 客户端组件 ───────────────┘
```

### 🗂️ 核心模块职责

#### 1. **认证模块** (`src/core/auth/`)
- **职责**: 用户登录、注册、会话管理
- **技术**: Better Auth + 数据库会话
- **关键文件**:
  - `index.ts`: 认证实例创建
  - `config.ts`: 认证配置
  - `client.ts`: 客户端认证工具

#### 2. **数据库层** (`src/core/db/`)
- **职责**: 数据访问和迁移
- **技术**: Drizzle ORM + PostgreSQL
- **关键文件**:
  - `config.ts`: 数据库连接配置
  - `index.ts`: 数据库实例

#### 3. **权限控制** (`src/core/rbac/`)
- **职责**: 角色和权限管理
- **技术**: 基于角色的访问控制
- **关键文件**:
  - `index.ts`: 权限检查逻辑
  - `permission.ts`: 权限定义

#### 4. **国际化** (`src/core/i18n/`)
- **职责**: 多语言支持
- **技术**: Next-intl
- **关键文件**:
  - `config.ts`: i18n 配置
  - `navigation.ts`: 导航配置
  - `request.ts`: 请求处理

---

## 🔧 核心功能模块详解

### 1. 用户认证系统

#### 认证流程
```typescript
// 1. 服务端认证实例 (src/core/auth/index.ts)
export async function getAuth() {
  const configs = await getAllConfigs();
  const authOptions = await getAuthOptions(configs);
  return betterAuth(authOptions);
}

// 2. 客户端使用 (src/core/auth/client.ts)
export const authClient = createAuthClient({
  baseURL: envConfigs.auth_url,
});
```

#### 支持的登录方式
- ✅ 邮箱密码登录
- ✅ Google OAuth
- ✅ GitHub OAuth
- ✅ 邮箱验证
- ✅ 密码重置

#### 数据库表结构
```sql
-- 用户表
CREATE TABLE user (
  id TEXT PRIMARY KEY,
  name TEXT NOT NULL,
  email TEXT NOT NULL UNIQUE,
  email_verified BOOLEAN DEFAULT FALSE,
  image TEXT,
  created_at TIMESTAMP DEFAULT NOW(),
  updated_at TIMESTAMP DEFAULT NOW()
);

-- 会话表
CREATE TABLE session (
  id TEXT PRIMARY KEY,
  expires_at TIMESTAMP NOT NULL,
  token TEXT NOT NULL UNIQUE,
  user_id TEXT REFERENCES user(id) ON DELETE CASCADE,
  -- ... 其他字段
);
```

### 2. 支付积分系统

#### 积分模型
```typescript
// src/shared/models/credit.ts
export const credit = pgTable('credit', {
  id: text('id').primaryKey(),
  userId: text('user_id').references(() => user.id),
  amount: integer('amount').notNull(),
  type: text('type').notNull(), // 'earned' | 'purchased' | 'consumed'
  description: text('description'),
  createdAt: timestamp('created_at').defaultNow(),
});
```

#### 支付集成
- **Stripe**: 信用卡支付
- **PayPal**: PayPal 支付
- **积分管理**: 充值、消费、赠送

#### 支付流程
```typescript
// 创建支付会话 (src/app/api/payment/checkout/route.ts)
export async function POST(req: Request) {
  const { priceId, quantity = 1 } = await req.json();
  const user = await getUserInfo();

  const session = await stripe.checkout.sessions.create({
    customer_email: user.email,
    line_items: [{ price: priceId, quantity }],
    mode: 'payment',
    success_url: `${envConfigs.app_url}/settings/billing?success=true`,
    cancel_url: `${envConfigs.app_url}/settings/billing?canceled=true`,
  });

  return respData({ sessionId: session.id, url: session.url });
}
```

### 3. 权限管理系统 (RBAC)

#### 角色定义
```typescript
// src/core/rbac/permission.ts
export const PERMISSIONS = {
  // 用户权限
  user: {
    read: 'user:read',
    update: 'user:update',
  },
  // 管理员权限
  admin: {
    users: 'admin:users',
    payments: 'admin:payments',
    // ...
  },
} as const;
```

#### 权限检查
```typescript
// src/core/rbac/index.ts
export async function hasPermission(
  userId: string,
  permission: string
): Promise<boolean> {
  const roles = await getUserRoles(userId);
  return roles.some(role =>
    role.permissions.includes(permission)
  );
}
```

### 4. AI 集成系统

#### 支持的 AI 服务
- **OpenAI**: GPT 系列
- **Anthropic**: Claude 系列
- **Google**: Gemini
- **Replicate**: AI 模型托管
- **Fal.ai**: 图像生成

#### AI 服务架构
```typescript
// src/extensions/ai/index.ts
export const aiServices = {
  openai: new OpenAIService(),
  anthropic: new AnthropicService(),
  google: new GoogleService(),
  replicate: new ReplicateService(),
  fal: new FalService(),
};
```

### 5. 知识库管理系统

#### 数据库设计
```typescript
// src/shared/models/kb_document.ts
export const kbDocument = pgTable('kb_document', {
  id: text('id').primaryKey(),
  filename: text('filename').notNull(),
  storageKey: text('storage_key').notNull(),
  status: text('status').notNull().default('uploaded'),
  createdAt: timestamp('created_at').defaultNow(),
  updatedAt: timestamp('updated_at').defaultNow(),
});
```

#### 文件上传流程
```typescript
// src/app/api/kb/upload-md/route.ts
export async function POST(req: Request) {
  const user = await getUserInfo();
  const formData = await req.formData();
  const file = formData.get('file') as File;

  // 保存到本地存储
  const storageKey = `kb/${generateId()}.md`;
  await saveToLocalStore(storageKey, file);

  // 写入数据库
  const document = await createKbDocument({
    filename: file.name,
    storageKey,
    status: 'uploaded',
  });

  return respData(document);
}
```

---

## 🌐 API 接口设计

### 认证 API
```typescript
// src/app/api/auth/[...all]/route.ts
export { GET, POST } from '@/core/auth';
```

### 问答 API

#### 启动问答会话
```typescript
// POST /api/qa/start
// src/app/api/qa/start/route.ts
export async function POST(req: Request) {
  const { question } = await req.json();
  const user = await getUserInfo();

  // 获取知识库文档
  const documents = await listKbDocuments({ status: 'uploaded' });

  // 调用 CUI Runtime
  const response = await fetch(`${runtimeBase}/sessions/start`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({
      userId: user.id,
      question,
      documents: documents.map(doc => ({
        storageKey: doc.storageKey,
        filename: doc.filename,
      })),
    }),
  });

  const data = await response.json();
  return respData({ sessionId: data.sessionId });
}
```

#### 流式输出
```typescript
// GET /api/qa/stream?sessionId=xxx
// src/app/api/qa/stream/route.ts
export async function GET(req: Request) {
  const sessionId = searchParams.get('sessionId');

  // 代理到 CUI Runtime
  const response = await fetch(
    `${runtimeBase}/sessions/${sessionId}/stream`
  );

  // 设置 SSE 头
  const headers = new Headers(response.headers);
  headers.set('Content-Type', 'text/event-stream');
  headers.set('Cache-Control', 'no-cache');

  return new Response(response.body, { headers });
}
```

### 支付 API
```typescript
// POST /api/payment/checkout
// src/app/api/payment/checkout/route.ts
export async function POST(req: Request) {
  const { priceId, quantity } = await req.json();

  const session = await stripe.checkout.sessions.create({
    line_items: [{ price: priceId, quantity }],
    mode: 'payment',
    success_url: `${appUrl}/settings/billing?success=true`,
    cancel_url: `${appUrl}/settings/billing?canceled=true`,
  });

  return respData({ url: session.url });
}
```

---

## 🗄️ 数据库设计

### 核心表结构

#### 用户相关表
```sql
-- 用户表
CREATE TABLE "user" (
  id TEXT PRIMARY KEY,
  name TEXT NOT NULL,
  email TEXT NOT NULL UNIQUE,
  email_verified BOOLEAN DEFAULT FALSE,
  image TEXT,
  created_at TIMESTAMP DEFAULT NOW(),
  updated_at TIMESTAMP DEFAULT NOW()
);

-- 会话表
CREATE TABLE session (
  id TEXT PRIMARY KEY,
  expires_at TIMESTAMP NOT NULL,
  token TEXT NOT NULL UNIQUE,
  ip_address TEXT,
  user_agent TEXT,
  user_id TEXT REFERENCES "user"(id) ON DELETE CASCADE
);

-- 账户表 (OAuth)
CREATE TABLE account (
  id TEXT PRIMARY KEY,
  account_id TEXT NOT NULL,
  provider_id TEXT NOT NULL,
  user_id TEXT REFERENCES "user"(id) ON DELETE CASCADE,
  access_token TEXT,
  refresh_token TEXT,
  -- ... 其他 OAuth 字段
);
```

#### 积分和支付表
```sql
-- 积分记录表
CREATE TABLE credit (
  id TEXT PRIMARY KEY,
  user_id TEXT REFERENCES "user"(id),
  amount INTEGER NOT NULL,
  type TEXT NOT NULL, -- 'earned' | 'purchased' | 'consumed'
  description TEXT,
  created_at TIMESTAMP DEFAULT NOW()
);

-- 订单表
CREATE TABLE "order" (
  id TEXT PRIMARY KEY,
  user_id TEXT REFERENCES "user"(id),
  amount INTEGER NOT NULL,
  currency TEXT DEFAULT 'USD',
  status TEXT NOT NULL,
  payment_provider TEXT,
  payment_id TEXT,
  created_at TIMESTAMP DEFAULT NOW()
);

-- 订阅表
CREATE TABLE subscription (
  id TEXT PRIMARY KEY,
  user_id TEXT REFERENCES "user"(id),
  plan_id TEXT NOT NULL,
  status TEXT NOT NULL,
  current_period_start TIMESTAMP,
  current_period_end TIMESTAMP,
  cancel_at_period_end BOOLEAN DEFAULT FALSE
);
```

#### 内容和AI表
```sql
-- AI 任务表
CREATE TABLE ai_task (
  id TEXT PRIMARY KEY,
  user_id TEXT REFERENCES "user"(id),
  type TEXT NOT NULL, -- 'image' | 'music' | 'video' | 'chat'
  status TEXT NOT NULL,
  input TEXT,
  output TEXT,
  credits_used INTEGER,
  created_at TIMESTAMP DEFAULT NOW()
);

-- 聊天记录表
CREATE TABLE chat (
  id TEXT PRIMARY KEY,
  user_id TEXT REFERENCES "user"(id),
  title TEXT,
  created_at TIMESTAMP DEFAULT NOW()
);

-- 聊天消息表
CREATE TABLE chat_message (
  id TEXT PRIMARY KEY,
  chat_id TEXT REFERENCES chat(id) ON DELETE CASCADE,
  role TEXT NOT NULL, -- 'user' | 'assistant'
  content TEXT NOT NULL,
  created_at TIMESTAMP DEFAULT NOW()
);

-- 知识库文档表
CREATE TABLE kb_document (
  id TEXT PRIMARY KEY,
  filename TEXT NOT NULL,
  storage_key TEXT NOT NULL UNIQUE,
  status TEXT NOT NULL DEFAULT 'uploaded',
  created_at TIMESTAMP DEFAULT NOW(),
  updated_at TIMESTAMP DEFAULT NOW()
);
```

---

## ⚙️ 配置说明

### 环境变量配置

#### 核心配置 (`.env.local`)
```bash
# 应用配置
NEXT_PUBLIC_APP_URL=http://localhost:3002
AUTH_URL=http://localhost:3002

# 数据库配置
DATABASE_URL=postgresql://user:password@localhost:5432/shipany

# 认证配置
AUTH_SECRET=your-secret-key

# AI 服务配置
OPENAI_API_KEY=sk-...
ANTHROPIC_API_KEY=sk-ant-...

# 支付配置
STRIPE_SECRET_KEY=sk_...
STRIPE_PUBLISHABLE_KEY=pk_...

# 邮件配置
RESEND_API_KEY=re_...

# 存储配置
CLOUDFLARE_R2_ACCESS_KEY=...
CLOUDFLARE_R2_SECRET_KEY=...
```

#### 功能开关配置
```sql
-- 存储在 config 表中的配置项
INSERT INTO config (key, value) VALUES
  ('email_auth_enabled', 'true'),
  ('google_auth_enabled', 'true'),
  ('github_auth_enabled', 'false'),
  ('stripe_enabled', 'true'),
  ('paypal_enabled', 'false'),
  ('openai_enabled', 'true'),
  ('anthropic_enabled', 'true');
```

---

## 🚀 开发指南

### 本地开发环境搭建

#### 1. 环境准备
```bash
# 安装依赖
pnpm install

# 启动 PostgreSQL
docker run -d \
  --name postgres \
  -e POSTGRES_PASSWORD=password \
  -p 5432:5432 \
  postgres:15

# 创建数据库
createdb shipany
```

#### 2. 环境配置
```bash
# 复制环境配置
cp .env.example .env.local

# 编辑配置
vim .env.local
```

#### 3. 数据库初始化
```bash
# 生成迁移文件
pnpm db:generate

# 运行迁移
pnpm db:migrate

# 初始化 RBAC
pnpm rbac:init
```

#### 4. 启动开发服务器
```bash
# 启动 ShipAny
PORT=3002 pnpm dev

# 启动 CUI Runtime (如果需要)
cd cui-main && npm run dev -- --port 3101
```

### 常用开发命令

```bash
# 开发
pnpm dev                    # 启动开发服务器
pnpm build                  # 生产构建
pnpm start                  # 生产启动

# 数据库
pnpm db:generate           # 生成迁移
pnpm db:migrate            # 运行迁移
pnpm db:push              # 直接推送 schema
pnpm db:studio            # 打开 Drizzle Studio

# RBAC
pnpm rbac:init             # 初始化权限
pnpm rbac:assign           # 分配角色

# 代码质量
pnpm lint                  # ESLint 检查
pnpm format                # Prettier 格式化
pnpm test                  # 运行测试
```

### 核心开发模式

#### 1. 页面开发
```typescript
// src/app/[locale]/your-page/page.tsx
export default function YourPage() {
  return (
    <div>
      <h1>Your Page</h1>
    </div>
  );
}
```

#### 2. API 开发
```typescript
// src/app/api/your-api/route.ts
export async function GET() {
  return respData({ message: 'Hello World' });
}

export async function POST(req: Request) {
  const body = await req.json();
  // 处理逻辑
  return respData(result);
}
```

#### 3. 组件开发
```typescript
// src/shared/components/YourComponent.tsx
interface YourComponentProps {
  title: string;
  onAction: () => void;
}

export function YourComponent({ title, onAction }: YourComponentProps) {
  return (
    <div>
      <h2>{title}</h2>
      <button onClick={onAction}>Action</button>
    </div>
  );
}
```

### 部署指南

#### Vercel 部署
```bash
# 连接 Vercel
pnpm dlx vercel

# 设置环境变量
vercel env add AUTH_SECRET
vercel env add DATABASE_URL
# ... 其他环境变量

# 部署
vercel --prod
```

#### Docker 部署
```dockerfile
FROM node:18-alpine AS builder
WORKDIR /app
COPY package*.json ./
RUN npm ci
COPY . .
RUN npm run build

FROM node:18-alpine AS runner
WORKDIR /app
COPY --from=builder /app/public ./public
COPY --from=builder /app/.next ./.next
COPY --from=builder /app/node_modules ./node_modules
COPY --from=builder /app/package.json ./package.json

EXPOSE 3000
CMD ["npm", "start"]
```

---

## 📚 扩展开发

### 添加新的 AI 服务
```typescript
// src/extensions/ai/your-service.ts
export class YourAIService {
  async generateText(prompt: string) {
    // 实现逻辑
  }
}

// src/extensions/ai/index.ts
export const aiServices = {
  // ... 现有服务
  yourService: new YourAIService(),
};
```

### 添加新的支付方式
```typescript
// src/extensions/payment/your-provider.ts
export class YourPaymentProvider {
  async createCheckoutSession(items: any[]) {
    // 实现逻辑
  }
}
```

### 添加新的权限
```typescript
// src/core/rbac/permission.ts
export const PERMISSIONS = {
  // ... 现有权限
  yourFeature: {
    read: 'yourFeature:read',
    create: 'yourFeature:create',
  },
} as const;
```

---

## 🔍 故障排除

### 常见问题

#### 1. 认证相关
```bash
# 检查环境变量
echo $AUTH_SECRET
echo $NEXT_PUBLIC_APP_URL

# 检查数据库连接
pnpm db:studio
```

#### 2. 支付相关
```bash
# 检查 Stripe 配置
echo $STRIPE_SECRET_KEY

# 查看支付日志
tail -f logs/payment.log
```

#### 3. 数据库相关
```bash
# 检查迁移状态
pnpm db:studio

# 重置数据库
pnpm db:migrate --reset
```

---

## 📖 相关资源

- [Next.js 文档](https://nextjs.org/docs)
- [Better Auth 文档](https://better-auth.com)
- [Drizzle ORM 文档](https://orm.drizzle.team)
- [Stripe 文档](https://stripe.com/docs)
- [Tailwind CSS](https://tailwindcss.com)

---

*本文档基于 ShipAny Template Two v1.6.0 编写，如有更新请以最新代码为准。*
