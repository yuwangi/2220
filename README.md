# 校园导航系统 (Campus Navigation System)

## 🛠 技术栈
- Frontend: Vue 3 + Vite + Tailwind CSS + Element Plus
- Backend: Pure C Language (Mongoose HTTP, cJSON, In-memory Graph Data Structure)

## How to Run
1. 确保 Docker Desktop 已启动。
2. 在根目录执行：`docker compose up --build`
3. 首次启动会自动构建前端容器并编译纯 C 语言底层 API 服务，请耐心等待容器启动完成。

## Services
- Frontend: http://localhost:3220
- Backend API (Mongoose Http Server): http://localhost:8220/api/buildings

> **📓 备注：本项目为纯后端 C 语言核心算法计算引擎。为了能够更直观地验证各项算法功能，特意附加开发了前端可视化测试体验环境。**

## Verification
1. 访问 Frontend (http://localhost:3220) 以打开可视化界面。
2. 页面在启动后会自动调用 C 后端 `GET /api/buildings` 获取校园基本节点并呈现于图谱之上。
3. 表单操作（最短路径）：在左侧面板选择“校门”与“学生宿舍区”，点击“计算最短路径”，右上角显示计算 Loading，随后弹窗显示距离并通过 CSS 高亮路线，证明成功从后台 C 程序 Dijkstra 算法获得响应结果。
4. 表单操作（最小生成树）：在左侧下方点击获取基建网络规划，验证后端 C 程序的 Kruskal 算法并绘制路网框架。
