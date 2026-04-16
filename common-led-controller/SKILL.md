---
name: common-led-controller
description: 当任务涉及嵌入式设备的 LED 灯控模块设计、重构、移植、统一灯效写法、状态灯/告警灯/低电量灯/4G灯等指示逻辑整理时使用。适用于需要把阻塞式灯控改成非阻塞状态机、需要统一优先级和 tick+task 结构，或需要在新项目中复用稳定灯控框架的场景。
---

# 通用 LED 控制器

## 适用范围

- 适用于嵌入式 `C` 工程中的 `LED` 灯控模块设计、重构和迁移。
- 适合处理以下任务：
  设计双色主灯效；
  设计低电量灯、联网灯、状态灯；
  把 `delay` 式灯控改成非阻塞状态机；
  统一多个项目中的灯效组织方式；
  在带低功耗场景的工程中整理灯控输出逻辑。

## 默认架构

- 默认采用 `tick + task` 的非阻塞结构。
- 默认把灯控拆成三类通道：
  主灯效组；
  独立辅助灯；
  直通状态灯。
- 主灯效组默认使用“来源 + 优先级 + 模式”的表驱动方式，而不是在一个大 `if-else` 里硬编码目标灯效。
- 板级 `GPIO` 输出必须集中在灯控模块内部，不允许业务层直接散落改灯。

## 工作规则

- 先区分哪些灯是“互斥主灯效”，哪些灯是“并行辅助灯”，哪些灯只是“状态直通灯”。
- 若多个业务都能抢占同一组双色灯，优先使用主灯效来源表和优先级仲裁。
- 若某个灯需要独立闪烁且不影响主灯效，例如低电量灯，放入辅助灯通道，不要硬塞进主灯效优先级链。
- 若某个灯只是跟随某个状态位常亮或常灭，例如 `4G` 上报灯，放入状态灯通道，不要强行写成完整状态机。
- 低功耗场景下，允许灯控模块通过可选的 `prepare/release` 回调处理休眠中的 `GPIO` 重新初始化与释放。

## 不允许的典型问题

- 在多个业务模块里直接 `GPIO_WritePin()` 控同一颗灯。
- 用业务名字直接充当通用灯效接口，例如把“充电中”“QMA 报警”“高级设置界面”当成模板级别的固定枚举。
- 新增灯效后只加事件入口，不同步修改目标灯效选择逻辑。
- 在 `tick` 中直接切灯或做复杂业务判断。
- 用 `delay` 堵塞主循环来做闪烁。

## 参考入口

- 架构说明：
  [references/architecture.md](references/architecture.md)
- 通道与优先级模型：
  [references/priority-and-channel-model.md](references/priority-and-channel-model.md)
- 集成与调试检查：
  [references/integration-checklist.md](references/integration-checklist.md)
- 单主灯效组示例：
  [references/example-single-main-led-group.md](references/example-single-main-led-group.md)
- 主灯效加辅助加状态灯示例：
  [references/example-main-aux-status-led.md](references/example-main-aux-status-led.md)

## 模板资产

- 通用模板头文件：
  [assets/template/led_ctrl.h](assets/template/led_ctrl.h)
- 通用模板源文件：
  [assets/template/led_ctrl.c](assets/template/led_ctrl.c)

## 输出要求

- 若用户要新写灯控：
  默认按模板输出，并先说明主灯效、辅助灯、状态灯的划分。
- 若用户要重构旧灯控：
  优先把“散落直控 GPIO”和“手写目标灯效大链”收敛到模板结构。
- 若用户只给产品需求：
  先把需求映射成灯通道、优先级和模式，再落到代码接口。
- 若任务涉及引脚合法性或芯片复用：
  不在本 skill 内直接判断，应转交对应芯片 skill 或引脚审查 skill。
