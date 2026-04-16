# CW32L010 原始资料映射

## 原始文档

| 资料 | 路径 | 主要用途 |
| --- | --- | --- |
| 数据手册 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/CW32L010_DataSheet_CN_V1.2.pdf` | 引脚、复用、封装、电气限制 |
| 用户手册 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/CW32L010_UserManual_CN_V1.2.pdf` | 外设行为、寄存器、中断、时钟/复位 |

## 代码资料

| 资料 | 路径 | 主要用途 |
| --- | --- | --- |
| 例程根目录 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Examples` | 官方参考工程 |
| SPL 头文件 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/inc` | API、宏、结构体查询 |
| SPL 源码 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/src` | 实现细节 |
| 系统初始化 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/src/system_cw32l010.c` | 系统时钟和内核初始化 |
| MDK 启动文件 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/IDEsupport/MDK/startup_cw32l010.s` | 向量表和复位入口 |
| EWARM 启动文件 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/IDEsupport/EWARM/startup_cw32l010.s` | 向量表和复位入口 |
| `retarget` 示例 | `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Utilities/retarget.c` | `printf` 或底层 IO 重定向参考 |

## 外设与代码映射

| 外设 | 头文件 | 源文件 | 例程目录 |
| --- | --- | --- | --- |
| GPIO | `cw32l010_gpio.h` | `cw32l010_gpio.c` | `Examples/GPIO` |
| ADC | `cw32l010_adc.h` | `cw32l010_adc.c` | `Examples/ADC` |
| UART | `cw32l010_uart.h` | `cw32l010_uart.c` | `Examples/UART` |
| SPI | `cw32l010_spi.h` | `cw32l010_spi.c` | `Examples/SPI` |
| I2C | `cw32l010_i2c.h` | `cw32l010_i2c.c` | `Examples/I2C` |
| RTC | `cw32l010_rtc.h` | `cw32l010_rtc.c` | `Examples/RTC` |
| BTIM | `cw32l010_btim.h` | `cw32l010_btim.c` | `Examples/BTIM` |
| LPTIM | `cw32l010_lptim.h` | `cw32l010_lptim.c` | `Examples/LPTIM` |
| GTIM | `cw32l010_gtim.h` | `cw32l010_gtim.c` | `Examples/GTIM` |
| ATIM | `cw32l010_atim.h` | `cw32l010_atim.c` | `Examples/ATIM` |
| PWR | `cw32l010_pwr.h` | `cw32l010_pwr.c` | `Examples/PWR` |
| FLASH | `cw32l010_flash.h` | `cw32l010_flash.c` | `Examples/FLASH` |
| VC | `cw32l010_vc.h` | `cw32l010_vc.c` | `Examples/VC` |
| LVD | `cw32l010_lvd.h` | `cw32l010_lvd.c` | `Examples/LVD` |
| CRC | `cw32l010_crc.h` | `cw32l010_crc.c` | `Examples/CRC` |
| IWDT | `cw32l010_iwdt.h` | `cw32l010_iwdt.c` | `Examples/IWDT` |

## 建议查找顺序

1. 先判断问题属于引脚能力、外设行为，还是 SPL 用法。
2. 先打开对应 PDF。
3. 再打开对应头文件和源文件。
4. 最后看最接近的官方例程，对照初始化顺序和配置方法。
