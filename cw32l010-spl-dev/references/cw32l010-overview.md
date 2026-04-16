# CW32L010 资料总览

## 资料范围

- 资料包：`../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7`
- 数据手册：`CW32L010_DataSheet_CN_V1.2.pdf`
- 用户手册：`CW32L010_UserManual_CN_V1.2.pdf`

## 每类资料的作用

- 数据手册：
  用于查产品特性、封装、引脚定义、引脚复用、存储资源、电气特性。
- 用户手册：
  用于查外设工作流程、寄存器语义、中断行为、复位和时钟细节、模式切换流程。
- `Examples/`：
  用于查官方最小可运行参考实现。
- `Libraries/inc`：
  用于查 SPL 对外接口、宏、结构体和公开定义。
- `Libraries/src`：
  用于查 SPL 内部实现、寄存器写入顺序和封装行为。

## 快速查找规则

- 如果用户问“这个引脚能做什么”：
  从数据手册第 `5 引脚定义` 章开始。
- 如果用户问“这个外设怎么初始化”：
  先看用户手册对应外设章节，再看对应 SPL 头文件/源码，最后看例程目录。
- 如果用户问“系统时钟怎么切换”或“复位源是什么”：
  先看用户手册第 `4 复位和时钟（RCC）` 章，再看 `system_cw32l010.c`，然后看 `Examples/RCC`。
- 如果用户问“某个 API 或宏是什么意思”：
  先看 `Libraries/inc` 中对应头文件，再看 `Libraries/src` 中对应 `.c` 文件。

## 数据手册关键章节

- `4 功能一览`
- `5 引脚定义`
- `6 地址镜像`
- `7 电气特性`

## 用户手册关键章节

- `3 电源控制（PWR）与功耗`
- `4 复位和时钟（RCC）`
- `5 中断`
- `7 FLASH存储器`
- `8 通用输入输出端口（GPIO）`
- `10 实时时钟（RTC）`
- `11 基本定时器（BTIM）`
- `12 低功耗定时器（LPTIM）`
- `13 通用定时器（GTIM）`
- `14 高级定时器（ATIM）`
- `16 通用异步收发器（UART）`
- `17 串行外设接口（SPI）`
- `18 I2C接口`
- `20 模数转换器（ADC）`
- `21 模拟电压比较器（VC）`
- `22 低电压检测器（LVD）`

## 使用要求

- 优先给出简洁结论，并标出具体资料章节和例程路径。
- 如果知识沉淀文件不够支撑结论，就回到原始 PDF 或 SPL 源码继续核对，不要猜。

## 已整理专题

- UART：
  [cw32l010-uart.md](cw32l010-uart.md)
- I2C：
  [cw32l010-i2c.md](cw32l010-i2c.md)
- SPI：
  [cw32l010-spi.md](cw32l010-spi.md)
- ADC：
  [cw32l010-adc.md](cw32l010-adc.md)
- 低功耗：
  [cw32l010-low-power.md](cw32l010-low-power.md)
- 定时器：
  [cw32l010-timers.md](cw32l010-timers.md)
- SysTick：
  [cw32l010-systick.md](cw32l010-systick.md)
- Flash：
  [cw32l010-flash.md](cw32l010-flash.md)
