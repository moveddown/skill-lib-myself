# CW32L010 外设索引

## 外设查找表

| 外设 | 数据手册锚点 | 用户手册章节 | 例程目录 |
| --- | --- | --- | --- |
| GPIO | `4.7 通用输入输出端口（GPIO）` | `8 通用输入输出端口（GPIO）` | `Examples/GPIO` |
| ADC | `4.9 模拟数字转换器（ADC）` | `20 模数转换器（ADC）` | `Examples/ADC` |
| RTC | `4.13 实时时钟（RTC）` | `10 实时时钟（RTC）` | `Examples/RTC` |
| BTIM | `4.12.4 基本定时器（BTIM1..3）` | `11 基本定时器（BTIM）` | `Examples/BTIM` |
| LPTIM | `4.12.3 低功耗定时器（LPTIM）` | `12 低功耗定时器（LPTIM）` | `Examples/LPTIM` |
| GTIM | `4.12.2 通用定时器（GTIM）` | `13 通用定时器（GTIM）` | `Examples/GTIM` |
| ATIM | `4.12.1 高级定时器（ATIM）` | `14 高级定时器（ATIM）` | `Examples/ATIM` |
| UART | `4.15 串行接口（UART）` | `16 通用异步收发器（UART）` | `Examples/UART` |
| SPI | `4.16 串行外设接口（SPI）` | `17 串行外设接口（SPI）` | `Examples/SPI` |
| I2C | `4.14 I2C接口（I2C）` | `18 I2C接口` | `Examples/I2C` |
| VC | `4.10 模拟电压比较器（VC）` | `21 模拟电压比较器（VC）` | `Examples/VC` |
| LVD | `4.11 低电压检测器（LVD）` | `22 低电压检测器（LVD）` | `Examples/LVD` |
| PWR | `4.5 电源管理` | `3 电源控制（PWR）与功耗` | `Examples/PWR` |
| FLASH | `4.2 存储器` | `7 FLASH存储器` | `Examples/FLASH` |
| CRC | `4.4 循环冗余校验计算单元（CRC）` | 必要时查 SPL 源码 | `Examples/CRC` |
| IWDT | `4.12.5 独立看门狗（IWDT）` | 必要时结合复位章节和 SPL 源码 | `Examples/IWDT` |

## 用法建议

- 先从表里定位目标外设。
- 先看用户手册章节，确认工作流程和寄存器行为。
- 再看例程目录，确认最小可运行配置。
- 如果要写代码或改代码，再看对应头文件和源文件。

## 已整理专题文档

- `UART`：
  [cw32l010-uart.md](cw32l010-uart.md)
- `I2C`：
  [cw32l010-i2c.md](cw32l010-i2c.md)
- `SPI`：
  [cw32l010-spi.md](cw32l010-spi.md)
- `ADC`：
  [cw32l010-adc.md](cw32l010-adc.md)
- `PWR`：
  [cw32l010-low-power.md](cw32l010-low-power.md)
- `BTIM/LPTIM/GTIM/ATIM`：
  [cw32l010-timers.md](cw32l010-timers.md)
- `SysTick`：
  [cw32l010-systick.md](cw32l010-systick.md)
- `FLASH`：
  [cw32l010-flash.md](cw32l010-flash.md)

## 例程入口建议

- `GPIO`：
  `gpio_blink`、`gpio_input_output`、`gpio_int_default`、`gpio_int_filter`、`gpio_swd_io`、`gpio_wakeup_filter`
- `ADC`：
  `adc_sgl_sw`、`adc_sgl_ext_trig`、`adc_sqr_irq_sw`、`adc_sgl_wdt`
- `UART`：
  `UART_Polling`、`UART_Interrupt`、`UART_Printf`、`UART_AutoBaudRate`、`UART_Interrupt_Recv_Timeout`
- `SPI`：
  `SPI_FLASH`、`SPI_FullDuplex_ComPolling`、`SPI_Simplex_Interrupt`
- `I2C`：
  `i2c_master_recv_send_poll`、`i2c_master_recv_send_int`、`i2c_slaver_recv_send_poll`、`i2c_slaver_recv_send_int`

## 下一步值得补充的内容

- 板级实际使用引脚的固定说明。
- 内部项目里验证过的初始化顺序。
- 容易踩坑的外设问题笔记，例如 `ADC`、`I2C`、定时器通道复用。
