# CW32L012 外设与例程索引

## 常用外设

| 类别 | 资料入口 | 例程目录 |
| --- | --- | --- |
| UART | `cw32l012_uart.h` / `cw32l012_uart.c` | `Examples/UART` |
| I2C/LPI2C | `cw32l012_lpi2c.h` / `cw32l012_lpi2c.c` | `Examples/I2C` |
| SPI | `cw32l012_spi.h` / `cw32l012_spi.c` | `Examples/SPI` |
| ADC | `cw32l012_adc.h` / `cw32l012_adc.c` | `Examples/ADC` |
| DMA | `cw32l012_dma.h` / `cw32l012_dma.c` | `Examples/DMA` |
| DAC | `cw32l012_dac.h` / `cw32l012_dac.c` | `Examples/DAC` |
| FLASH | `cw32l012_flash.h` / `cw32l012_flash.c` | `Examples/FLASH` |
| GPIO | `cw32l012_gpio.h` / `cw32l012_gpio.c` | `Examples/GPIO` |

## 定时器与相关模块

| 类别 | 资料入口 | 例程目录 |
| --- | --- | --- |
| BTIM | `cw32l012_btim.h` / `cw32l012_btim.c` | `Examples/BTIM` |
| GTIM | `cw32l012_gtim.h` / `cw32l012_gtim.c` | `Examples/GTIM` |
| ATIM | `cw32l012_atim.h` / `cw32l012_atim.c` | `Examples/ATIM` |
| LPTIM | `cw32l012_lptim.h` / `cw32l012_lptim.c` | `Examples/LPTIM` |
| HALLTIM | `cw32l012_halltim.h` / `cw32l012_halltim.c` | `Examples/HALLTIM` |
| SysTick | `cw32l012_systick.h` / `cw32l012_systick.c` | 无独立目录 |

## 模拟与辅助模块

| 类别 | 资料入口 | 例程目录 |
| --- | --- | --- |
| VC | `cw32l012_vc.h` / `cw32l012_vc.c` | `Examples/VC` |
| LVD | `cw32l012_lvd.h` / `cw32l012_lvd.c` | `Examples/LVD` |
| OPA | `cw32l012_opa.h` / `cw32l012_opa.c` | `Examples/OPA` |
| CORDIC | `cw32l012_cordic.h` / `cw32l012_cordic.c` | `Examples/CORDIC` |
| EAU | `cw32l012_eau.h` / `cw32l012_eau.c` | `Examples/EAU` |

## 其他系统模块

| 类别 | 资料入口 | 例程目录 |
| --- | --- | --- |
| RTC | `cw32l012_rtc.h` / `cw32l012_rtc.c` | `Examples/RTC` |
| PWR | `cw32l012_pwr.h` / `cw32l012_pwr.c` | 无独立目录 |
| IWDT | `cw32l012_iwdt.h` / `cw32l012_iwdt.c` | `Examples/IWDT` |
| WWDT | `cw32l012_wwdt.h` / `cw32l012_wwdt.c` | `Examples/WWDT` |
| CRC | `cw32l012_crc.h` / `cw32l012_crc.c` | `Examples/CRC` |
| IRDA | `cw32l012_irmod.h` / `cw32l012_irmod.c` | `Examples/IRDA` |

## 使用建议

- 先用这个索引定位头文件、源文件和例程目录。
- 再回到用户手册对应外设章节确认寄存器和流程。
- 若任务涉及引脚合法性，不要只停在例程层面，应回到数据手册。
