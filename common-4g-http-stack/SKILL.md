---
name: common-4g-http-stack
description: 当任务涉及公司常用 4G 模组公共层的移植、排障、接入、HTTP 上报主流程理解、串口收发机制、AT 状态机边界判断、或已有项目中的 4G 目录代码维护时使用。适用于需要让 AI 先把 4G 公共层视为已验证基线、优先检查移植点、参数、组包和业务接入，而不是轻易推翻整个 4G 主流程的场景。
---

# 4G 公共层稳定栈

## 适用范围

- 适用于公司常用 4G 模组公共层的接入、维护、移植和排障。
- 适合处理以下任务：
  梳理 `Peripherals/4Gmode` 目录职责；
  迁移到新板子或新芯片；
  排查串口收发、AT 状态机、HTTP 上报链路；
  判断某个问题应该查公共层还是查业务接入层；
  约束 AI 不要在无证据时重写 4G 主流程。

## 默认认知

- 默认把 4G 公共层视为“已经在多个设备上验证过的稳定基线”。
- 默认不因为一次项目异常，就先下结论说“4G 主流程整体异常”。
- 默认优先检查：
  引脚与上电控制；
  UART 与收包机制；
  服务器参数；
  组包内容；
  业务层事件来源；
  当前项目对公共层做过的局部改动。

## 公共层边界

- 公共层核心目录通常包括：
  `bsp_4g_driver.*`
  `bsp_4g_hal.*`
  `bsp_4g_alarm.*`
  `package.*`
  `EC800M_DEF.*`
  `json_options.*`
- 其中：
  `driver` 负责上电、UART、引脚、定时器等板级驱动；
  `hal` 负责串口收发缓存、断帧处理、回调分发；
  `alarm` 负责 AT/HTTP 主状态机；
  `package` 负责把当前业务上下文封成请求体；
  `EC800M_DEF` 与 `json_options` 是稳定依赖层。

## 默认修改优先级

1. 先查业务接入层是否把事件、参数、编号、状态正确传给 4G。
2. 再查 `package` 是否把当前业务信息正确组包。
3. 再查服务器地址、端口、URI、响应字符串是否匹配。
4. 再查 `driver` 中的电源脚、UART 脚、AF 复用、波特率和收发方向。
5. 只有在拿到明确证据时，才修改 `bsp_4g_alarm.c` 的主状态机或 AT 主流程。

## 不允许的典型问题

- 业务一变，就直接重写 `alarm_4g_task()` 主状态机。
- 没有串口日志和状态证据，就把问题一律归因到 4G 流程异常。
- 把业务事件建模问题误判成 AT 指令流程问题。
- 把板级引脚、供电、UART 复用错误误判成公共层逻辑错误。
- 修改了公共层后，没有先确认当前项目是否只是组包或事件来源出错。

## 与其他 skill 的边界

- 若任务涉及芯片手册、UART 引脚复用、GPIO 合法性：
  应结合对应芯片 skill。
- 若任务涉及代码命名、注释、模块结构规范：
  应结合 `embedded-coding-standards`。
- 若任务涉及统一心跳接入与低功耗切拍：
  应结合 `embedded-heartbeat-architecture`。
- 若任务涉及“待上报事件池”或复杂业务事件建模：
  不在本 skill 内强行定方案，应按项目单独分析。

## 参考入口

- 架构与职责：
  [references/architecture.md](references/architecture.md)
- 稳定边界与允许修改点：
  [references/stable-boundary.md](references/stable-boundary.md)
- 移植点：
  [references/porting-points.md](references/porting-points.md)
- 串口与响应模型：
  [references/uart-and-response-model.md](references/uart-and-response-model.md)
- 排障顺序：
  [references/debugging-order.md](references/debugging-order.md)
- 业务接入边界：
  [references/integration-boundary.md](references/integration-boundary.md)

## 输出要求

- 若用户说“这个项目 4G 有问题”：
  不要先笼统说 4G 流程异常，应先按排障顺序定位层级。
- 若用户让 AI 适配到新板子：
  优先检查并输出 `driver` 层移植点，而不是改公共状态机。
- 若用户让 AI 接入新业务：
  优先改业务接入层和 `package` 层，不默认改 `alarm` 主状态机。
- 若用户明确要求动 4G 主状态机：
  先说明风险，再基于具体证据和目标状态做最小修改。
