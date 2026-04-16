---
name: embedded-heartbeat-architecture
description: 当任务涉及嵌入式 C 工程中的统一时间基、LPTIM/SysTick 软件心跳、`*_heart()` / `module_tick()` 设计、`task + tick + irq` 分责、低功耗节拍切换、或旧工程从分散心跳重构到统一调度架构时使用。适用于需要让 AI 先梳理系统时基入口、模块接入约定和主循环调度方式，再生成或重构代码骨架的场景。
---

# 嵌入式统一心跳架构

## 适用范围

- 适用于偏裸机嵌入式 `C` 工程中的统一节拍架构设计与重构。
- 适合处理以下任务：
  统一 `LPTIM` / `SysTick` 驱动的软件时基；
  把多个模块的 `*_heart()` 组织成统一接入方式；
  设计 `irq + tick + task` 三层分责；
  在带低功耗切拍的工程里梳理模块时间推进逻辑；
  把旧工程的 `*_heart()` 平滑迁移为 `module_tick(uint16_t tick_ms)`。

## 默认架构

- 默认采用“硬件定时中断提供时间基，主循环分发 `tick`，模块自己跑 `task`”的结构。
- 默认分三层职责：
  `irq` 只记录节拍与硬件事件；
  `tick` 只推进计时器、滤波、超时；
  `task` 才做状态机和业务处理。
- 默认推荐统一模块接口：
  `init`
  `tick`
  `task`
  `is_busy`
  `irq_handler` 可选。
- 默认低功耗切拍时，由统一调度层把真实 `tick_ms` 传给模块，不建议每个模块自己读全局 `DEEP_SLEEP_interval`。

## 兼容策略

- 若当前工程已经在定时中断里直接调用 `*_heart()`，不要直接大改。
- 先确认 `*_heart()` 是否只做计时器递减和标志推进。
- 若 `*_heart()` 已混入复杂业务、外设访问或大段状态机，优先拆出 `module_tick()` 与 `module_task()`。
- 新写模块时，优先使用 `tick_ms` 传参接口，而不是继续新增读全局节拍的 `*_heart()`。

## 职责边界

- 本 skill 只负责统一心跳架构、模块接入约定、节拍分发和低功耗切拍。
- 不负责芯片手册查阅、引脚合法性和外设能力确认。
- 不负责通用命名、注释、接口风格规范；这些应交给 `embedded-coding-standards`。
- 不负责业务规则本身，例如具体的 LED、4G、按键、传感器策略。

## 参考入口

- 架构说明：
  [references/architecture.md](references/architecture.md)
- 模块接口约定：
  [references/module-contract.md](references/module-contract.md)
- `irq` / `tick` / `task` 分责：
  [references/isr-vs-tick-vs-task.md](references/isr-vs-tick-vs-task.md)
- 低功耗与节拍切换：
  [references/low-power-and-tick.md](references/low-power-and-tick.md)
- 集成检查：
  [references/integration-checklist.md](references/integration-checklist.md)
- 从 `*_heart()` 迁移到 `tick_ms`：
  [references/migration-from-heart-to-tick.md](references/migration-from-heart-to-tick.md)

## 模板资产

- 统一分发模板头文件：
  [assets/template/heartbeat_dispatch.h](assets/template/heartbeat_dispatch.h)
- 统一分发模板源文件：
  [assets/template/heartbeat_dispatch.c](assets/template/heartbeat_dispatch.c)
- 模块模板头文件：
  [assets/template/module_tick_task.h](assets/template/module_tick_task.h)
- 模块模板源文件：
  [assets/template/module_tick_task.c](assets/template/module_tick_task.c)

## 输出要求

- 若用户要新建统一心跳架构：
  先明确时间基入口、模块列表、睡眠条件，再给出分发层与模块接口。
- 若用户要整理旧工程：
  先分离 `irq`、`heart/tick`、`task` 三层职责，再决定是否保留兼容式 `*_heart()`。
- 若用户让 AI 给某个模块接入统一心跳：
  默认按 `init + tick + task + is_busy` 组织。
- 若任务同时要求代码规范：
  应同时结合 `embedded-coding-standards`，但不要在本 skill 内重复维护规范。
