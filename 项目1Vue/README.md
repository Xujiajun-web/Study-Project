# 项目1Vue

这是一个前后端分离的后台管理系统示例项目，前端基于 Vue 3、TypeScript、Vite 和 Element Plus，后端基于 Python Flask、SQLAlchemy 和 MySQL/SQLite。项目包含登录鉴权、动态菜单、系统管理、项目管理和设备管理等模块，适合作为课程作业、工程技术基础实验或管理系统二次开发参考。

## 项目结构

```text
项目1Vue/
├─ 前端/
│  └─ VueProjectFront/        # Vue 3 + Vite 前端工程
│     ├─ src/
│     │  ├─ api/              # 接口请求封装
│     │  ├─ assets/           # 静态资源
│     │  ├─ components/       # 公共组件
│     │  ├─ layout/           # 后台布局
│     │  ├─ router/           # 路由与动态菜单
│     │  ├─ store/            # Vuex 状态管理
│     │  ├─ utils/            # 工具函数
│     │  └─ views/            # 页面模块
│     ├─ public/              # 公共资源
│     ├─ vite.config.ts       # Vite 配置，包含后端代理
│     └─ package.json         # 前端依赖与脚本
└─ 后端/
   ├─ src/
   │  ├─ apps/
   │  │  ├─ routes/           # Flask 蓝图路由
   │  │  └─ schemas/          # 请求/响应数据结构
   │  ├─ config/              # 应用配置
   │  ├─ db/
   │  │  ├─ models/           # 数据表模型
   │  │  └─ services/         # 数据库业务服务
   │  ├─ tools/               # 通用工具
   │  └─ main.py              # 后端启动入口
   ├─ .env.default            # 默认环境变量
   ├─ pyproject.toml          # Python 项目配置
   └─ vueworkdb_teach.sql     # 数据库初始化脚本
```

## 主要功能

- 用户登录、验证码、用户信息维护
- 系统用户、部门、菜单、岗位、字典数据管理
- 后端动态菜单路由加载
- 项目信息管理
- 设备信息管理
- 前端数据表格、图表、异常页、个人中心等后台页面
- 支持 MySQL 连接，也保留 SQLite 配置入口

## 环境要求

前端：

- Node.js 14+ 或 16+
- npm 或 yarn

后端：

- Python 3.9
- MySQL 5.7+/8.0+，或按配置启用 SQLite

## 后端启动

进入后端目录：

```bash
cd 后端
```

创建并启用虚拟环境：

```bash
python -m venv venv
venv\Scripts\activate
```

安装依赖：

```bash
pip install -e .
```

如果 `pyproject.toml` 中的依赖安装失败，可以手动安装主要依赖：

```bash
pip install flask waitress sqlalchemy pymysql pydantic pydantic-settings cryptography python-docx captcha Pillow pyjwt
```

配置环境变量：

```bash
copy .env.default .env
```

根据本地数据库修改 `.env`：

```env
MYSQL_USERNAME=your_user
MYSQL_PASSWORD=your_password
MYSQL_HOST=127.0.0.1
MYSQL_PORT=3306
MYSQL_DATABASE=vueworkdb_teach

APP_HOST=0.0.0.0
APP_PORT=5000
LOG_LEVEL=INFO
```

导入数据库：

```bash
mysql -u your_user -p vueworkdb_teach < vueworkdb_teach.sql
```

启动开发服务：

```bash
python src/main.py
```

或使用安装后的脚本命令：

```bash
ddet-dev
```

生产方式启动：

```bash
ddet-prod
```

默认后端地址为：

```text
http://127.0.0.1:5000
```

## 前端启动

进入前端目录：

```bash
cd 前端/VueProjectFront
```

安装依赖：

```bash
npm install
```

启动开发服务：

```bash
npm run dev
```

打包构建：

```bash
npm run build
```

前端开发环境通过 `vite.config.ts` 将 `/api1` 代理到后端：

```text
/api1 -> http://127.0.0.1:5000
```

因此本地调试时需要先启动后端，再启动前端。

## 常用页面模块

```text
src/views/home/                 # 首页
src/views/login/                # 登录页
src/views/system/user/          # 用户管理
src/views/system/dept/          # 部门管理
src/views/system/menu/          # 菜单管理
src/views/system/post/          # 岗位管理
src/views/system/dict/          # 字典管理
src/views/research/project/     # 项目信息管理
src/views/device/falldowndevice/# 设备管理
```

## 上传 GitHub 建议

建议不要提交以下文件或目录：

```text
前端/VueProjectFront/node_modules/
前端/VueProjectFront/dist/
前端/VueProjectFront/temp/dist/
后端/venv/
后端/build/
后端/dist/
后端/src/build/
后端/src/dist/
后端/src/logs/
后端/src/**/__pycache__/
后端/.env
```

`.env.default` 中如果包含真实数据库账号、密码或服务器地址，上传前建议改成示例值，真实配置只保存在本地 `.env` 中。

