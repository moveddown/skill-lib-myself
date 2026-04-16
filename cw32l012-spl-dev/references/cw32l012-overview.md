# CW32L012 资料总览

## 资料范围

- 资料包：`../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3`
- 数据手册：`CW32L012_DataSheet_CN_V1.0 (1).pdf`
- 用户手册：`CW32L012_UserManual_CN_V1.3.pdf`

## 每类资料的作用

- 数据手册：
  用于查产品特性、封装、引脚定义、引脚复用、存储资源、电气特性。
- 用户手册：
  用于查外设工作流程、寄存器语义、中断行为、复位和时钟细节、模式切换流程。
- `Examples/`：
  用于查官方最小可运行参考实现。
- `Libraries/inc`：
  用于查 `SPL` 对外接口、宏、结构体和公开定义。
- `Libraries/src`：
  用于查 `SPL` 内部实现、寄存器写入顺序和封装行为。
- `StartKit_Board/`：
  用于查开发板级别的辅助封装和示例依赖。

## 快速查找规则

- 如果用户问“这个引脚能做什么”：
  先回到数据手册中的引脚定义和复用相关章节。
- 如果用户问“这个外设怎么初始化”：
  先看用户手册对应外设章节，再看对应 `SPL` 头文件/源码，最后看例程目录。
- 如果用户问“系统时钟怎么切换”或“复位源是什么”：
  先看用户手册中的时钟/复位章节，再看 `system_cw32l012.c`，然后看 `Examples/RCC`。
- 如果用户问“某个 API 或宏是什么意思”：
  先看 `Libraries/inc` 中对应头文件，再看 `Libraries/src` 中对应 `.c` 文件。
- 如果用户问 `I2C`：
  注意 `CW32L012` 的 `SPL` 头文件名为 `cw32l012_lpi2c.h`，不要按 `L010` 的命名习惯去找。

## L012 相对 L010 的显著差异

- `CW32L012` 增加了 `DMA`、`DAC`、`CORDIC`、`EAU`、`OPA`、`HALLTIM`、`WWDT` 等模块。
- `CW32L012` 的 `I2C` 在 `SPL` 中使用 `LPI2C` 命名。
- `CW32L012` 资料包中包含 `StartKit_Board`，可作为开发板连线和简单封装参考。

## 使用要求

- 优先给出简洁结论，并标出具体资料文件和例程路径。
- 如果知识沉淀文件不够支撑结论，就回到原始 `PDF` 或 `SPL` 源码继续核对，不要猜。

## 已整理专题

- UART：
  [cw32l012-uart.md](cw32l012-uart.md)
- I2C/LPI2C：
  [cw32l012-i2c.md](cw32l012-i2c.md)
- SPI：
  [cw32l012-spi.md](cw32l012-spi.md)
- ADC：
  [cw32l012-adc.md](cw32l012-adc.md)
- DMA：
  [cw32l012-dma.md](cw32l012-dma.md)
- DAC：
  [cw32l012-dac.md](cw32l012-dac.md)
- 低功耗：
  [cw32l012-low-power.md](cw32l012-low-power.md)
- 定时器：
  [cw32l012-timers.md](cw32l012-timers.md)
- SysTick：
  [cw32l012-systick.md](cw32l012-systick.md)
- Flash：
  [cw32l012-flash.md](cw32l012-flash.md)
