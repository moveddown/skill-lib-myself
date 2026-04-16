---
name: cw32l012-spl-dev
description: 当任务涉及 CW32L012 开发、CW32L012 标准外设库例程、数据手册和用户手册查阅、引脚复用确认、外设初始化、启动文件或系统时钟配置时使用。适用于需要结合本地 PDF、SPL 头文件/源码和官方例程做事实确认的场景。
---

# CW32L012 SPL 开发

## 适用场景

- 用户提到 `CW32L012`、`CW32L012_StandardPeripheralLib`，或者当前这套芯片资料包。
- 任务依赖 `CW32L012` 的引脚功能、复用功能、封装引脚定义或电气限制。
- 任务询问 `GPIO`、`ADC`、`UART`、`SPI`、`I2C/LPI2C`、`RTC`、`ATIM`、`GTIM`、`BTIM`、`LPTIM`、`DMA`、`DAC`、`CORDIC`、`OPA`、`VC`、`LVD`、`WWDT` 等外设如何配置或使用。
- 任务依赖 `CW32L012` 的启动文件、中断向量表、系统时钟切换或 `SPL` 接口细节。

## 资料优先级

- 引脚功能、封装引脚定义、电气限制：
  先看数据手册，再根据需要交叉核对用户手册中的对应外设章节。
- 外设工作流程、中断、标志位、寄存器语义：
  先看用户手册，再看 `SPL` 头文件和源码，最后看最接近的官方例程。
- `SPL` 接口名、结构体、枚举、宏定义：
  先看 `Libraries/inc`，再看 `Libraries/src`。
- 启动、复位、向量表、系统时钟：
  结合 `system_cw32l012.c`、`startup_cw32l012.s` 和用户手册中的时钟/复位章节一起判断。

## 工作规则

- 不要把 `CW32L012` 直接套用 `CW32L010` 或通用 `STM32` 经验，必须以本地资料为准。
- 不要只根据例程回答引脚复用问题。引脚能力必须以数据手册为准。
- 不要凭经验回答寄存器或中断标志位问题，必须核对用户手册中的具体章节和寄存器名。
- `CW32L012` 中 `I2C` 相关 `SPL` 头文件名为 `cw32l012_lpi2c.h`，不要误写成 `cw32l012_i2c.h`。
- 可以把最接近的官方例程作为行为参考，但手册仍然是事实来源。
- 给出实现建议时，要说明依据来自哪一类资料：数据手册、用户手册、库头文件/源码，还是例程路径。

## 参考入口

- 资料总览和查找顺序：
  [references/cw32l012-overview.md](references/cw32l012-overview.md)
- 原始资料映射：
  [references/cw32l012-source-map.md](references/cw32l012-source-map.md)
- 引脚与复用相关：
  [references/cw32l012-pinmux.md](references/cw32l012-pinmux.md)
- 时钟与复位相关：
  [references/cw32l012-clock-reset.md](references/cw32l012-clock-reset.md)
- 外设与例程索引：
  [references/cw32l012-peripheral-index.md](references/cw32l012-peripheral-index.md)
- UART 专题：
  [references/cw32l012-uart.md](references/cw32l012-uart.md)
- I2C/LPI2C 专题：
  [references/cw32l012-i2c.md](references/cw32l012-i2c.md)
- SPI 专题：
  [references/cw32l012-spi.md](references/cw32l012-spi.md)
- ADC 专题：
  [references/cw32l012-adc.md](references/cw32l012-adc.md)
- DMA 专题：
  [references/cw32l012-dma.md](references/cw32l012-dma.md)
- DAC 专题：
  [references/cw32l012-dac.md](references/cw32l012-dac.md)
- 低功耗专题：
  [references/cw32l012-low-power.md](references/cw32l012-low-power.md)
- 定时器专题：
  [references/cw32l012-timers.md](references/cw32l012-timers.md)
- SysTick 专题：
  [references/cw32l012-systick.md](references/cw32l012-systick.md)
- Flash 专题：
  [references/cw32l012-flash.md](references/cw32l012-flash.md)

## 本地资料包

- 数据手册：
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/CW32L012_DataSheet_CN_V1.0 (1).pdf`
- 用户手册：
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/CW32L012_UserManual_CN_V1.3.pdf`
- 官方例程：
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples`
- `SPL` 头文件：
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc`
- `SPL` 源码：
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src`
- 启动文件与系统文件：
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/IDEsupport`
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/system_cw32l012.c`
- 开发板辅助代码：
  `assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/StartKit_Board`

## 回答方式要求

- 引脚类问题：
  给出候选引脚、功能、来源资料，以及是否有相关例程。
- 外设类问题：
  给出初始化顺序、关键 `SPL` 接口或寄存器、标志位/中断注意点，以及最接近的例程路径。
- 时钟或复位类问题：
  给出时钟源、切换路径、依赖配置，以及使用到的章节或源码文件。
