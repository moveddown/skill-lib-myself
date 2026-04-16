# CW32L012 原始资料映射

## 原始文档

| 资料 | 路径 | 主要用途 |
| --- | --- | --- |
| 数据手册 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/CW32L012_DataSheet_CN_V1.0 (1).pdf` | 引脚、复用、封装、电气限制 |
| 用户手册 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/CW32L012_UserManual_CN_V1.3.pdf` | 外设行为、寄存器、中断、时钟/复位 |

## 代码资料

| 资料 | 路径 | 主要用途 |
| --- | --- | --- |
| 例程根目录 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples` | 官方参考工程 |
| `SPL` 头文件 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc` | `API`、宏、结构体查询 |
| `SPL` 源码 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src` | 实现细节 |
| 系统初始化 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/system_cw32l012.c` | 系统时钟和内核初始化 |
| `MDK` 启动文件 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/IDEsupport/MDK/startup_cw32l012.s` | 向量表和复位入口 |
| `EWARM` 启动文件 | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/IDEsupport/EWARM/startup_cw32l012.s` | 向量表和复位入口 |
| `StartKit_Board` | `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/StartKit_Board` | 开发板辅助封装和板级参考 |

## 外设与代码映射

| 外设 | 头文件 | 源文件 | 例程目录 |
| --- | --- | --- | --- |
| GPIO | `cw32l012_gpio.h` | `cw32l012_gpio.c` | `Examples/GPIO` |
| ADC | `cw32l012_adc.h` | `cw32l012_adc.c` | `Examples/ADC` |
| UART | `cw32l012_uart.h` | `cw32l012_uart.c` | `Examples/UART` |
| SPI | `cw32l012_spi.h` | `cw32l012_spi.c` | `Examples/SPI` |
| I2C/LPI2C | `cw32l012_lpi2c.h` | `cw32l012_lpi2c.c` | `Examples/I2C` |
| RTC | `cw32l012_rtc.h` | `cw32l012_rtc.c` | `Examples/RTC` |
| BTIM | `cw32l012_btim.h` | `cw32l012_btim.c` | `Examples/BTIM` |
| LPTIM | `cw32l012_lptim.h` | `cw32l012_lptim.c` | `Examples/LPTIM` |
| GTIM | `cw32l012_gtim.h` | `cw32l012_gtim.c` | `Examples/GTIM` |
| ATIM | `cw32l012_atim.h` | `cw32l012_atim.c` | `Examples/ATIM` |
| DMA | `cw32l012_dma.h` | `cw32l012_dma.c` | `Examples/DMA` |
| DAC | `cw32l012_dac.h` | `cw32l012_dac.c` | `Examples/DAC` |
| CORDIC | `cw32l012_cordic.h` | `cw32l012_cordic.c` | `Examples/CORDIC` |
| EAU | `cw32l012_eau.h` | `cw32l012_eau.c` | `Examples/EAU` |
| OPA | `cw32l012_opa.h` | `cw32l012_opa.c` | `Examples/OPA` |
| HALLTIM | `cw32l012_halltim.h` | `cw32l012_halltim.c` | `Examples/HALLTIM` |
| IRDA | `cw32l012_irmod.h` | `cw32l012_irmod.c` | `Examples/IRDA` |
| PWR | `cw32l012_pwr.h` | `cw32l012_pwr.c` | 无独立例程目录 |
| FLASH | `cw32l012_flash.h` | `cw32l012_flash.c` | `Examples/FLASH` |
| VC | `cw32l012_vc.h` | `cw32l012_vc.c` | `Examples/VC` |
| LVD | `cw32l012_lvd.h` | `cw32l012_lvd.c` | `Examples/LVD` |
| CRC | `cw32l012_crc.h` | `cw32l012_crc.c` | `Examples/CRC` |
| IWDT | `cw32l012_iwdt.h` | `cw32l012_iwdt.c` | `Examples/IWDT` |
| WWDT | `cw32l012_wwdt.h` | `cw32l012_wwdt.c` | `Examples/WWDT` |

## 建议查找顺序

1. 先判断问题属于引脚能力、外设行为，还是 `SPL` 用法。
2. 先打开对应 `PDF`。
3. 再打开对应头文件和源文件。
4. 最后看最接近的官方例程，对照初始化顺序和配置方法。
