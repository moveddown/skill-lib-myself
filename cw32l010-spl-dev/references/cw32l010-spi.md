# CW32L010 SPI 速查

## 资料来源

- 数据手册：
  第 `5 引脚定义` 章，重点看第 `24`、`25` 页的表 `5-2`、`5-3`、`5-4`
- 用户手册：
  第 `17 串行外设接口（SPI）` 章，章节起始页约 `431`
- SPL 头文件：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/inc/cw32l010_spi.h`
- 官方例程：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Examples/SPI`

## 外设实例

- 根据 `cw32l010_spi.h` 的 `IS_SPI_ALL_PERIPH`，当前芯片只支持：
  `CW_SPI`

## 常用引脚候选

| 信号 | 候选引脚 |
| --- | --- |
| SPI1_SCK | `PA00`、`PA05`、`PB00` |
| SPI1_MISO | `PA03`、`PA07`、`PB02`、`PB05` |
| SPI1_MOSI | `PA04`、`PA06`、`PB03`、`PB06` |
| SPI1_NCS | `PA01`、`PA02`、`PB01` |

## 官方全双工轮询例程

- 例程：
  `Examples/SPI/SPI_FullDuplex_ComPolling`
- 主机示例引脚：
  `PA05 -> SCK`，`PA03 -> MISO`，`PA04 -> MOSI`，`PA02 -> CS`
- 例程时钟：
  `HSIOSC 6 分频`，`PCLK=HCLK=SysClk=8MHz`
- 例程波特率：
  `PCLK / 8 = 1Mbps`

主机例程典型配置：

- `SPI_Direction_2Lines_FullDuplex`
- `SPI_Mode_Master`
- `SPI_DataSize_8b`
- `SPI_CPOL_High`
- `SPI_CPHA_2Edge`
- `SPI_NSS_Soft`
- `SPI_BaudRatePrescaler_8`
- `SPI_FirstBit_MSB`
- `SPI_Speed_Low`

## 关键配置结构

`SPI_InitTypeDef` 里最常用的字段：

- `SPI_Direction`
  支持全双工、单工单发、单工单收、单线半双工
- `SPI_Mode`
  主机 / 从机
- `SPI_DataSize`
  支持 `4` 到 `16` bit
- `SPI_CPOL`
- `SPI_CPHA`
- `SPI_NSS`
  `SPI_NSS_Soft` / `SPI_NSS_Hard`
- `SPI_BaudRatePrescaler`
  `2` 到 `256` 分频
- `SPI_FirstBit`
- `SPI_Speed`

## 常用接口

- 初始化：
  `SPI_Init()`
- 使能模块：
  `SPI_Cmd()`
- 发送数据：
  `SPI_SendData()`
- 接收数据：
  `SPI_ReceiveData()`
- 查询状态：
  `SPI_GetFlagStatus()`
- 中断配置：
  `SPI_ITConfig()`

## 推荐初始化顺序

1. 使能 GPIO 和 SPI 时钟。
2. 根据主从模式配置 GPIO 输入输出方向。
3. 配置引脚 AF 复用。
4. 如果是主机并使用软件片选，先把 CS 拉高。
5. 填充 `SPI_InitTypeDef` 并调用 `SPI_Init()`。
6. 调用 `SPI_Cmd()` 使能模块。

## 注意事项

- 官方例程主机模式使用的是 `SPI_NSS_Soft`，从机模式才切到 `SPI_NSS_Hard`，不要混用。
- `PA07` 作为 `SPI_MISO` 时涉及 SWD 复用风险，需要先确认调试口占用。
- 官方 `SPI_FullDuplex_ComPolling` 例程里有一处不一致：
  `SPI_CS_GPIO_PORT` 用的是 `PA02`，但 `SPI_CS_GPIO_CLK` 宏写成了 `SYSCTRL_AHB_PERIPH_GPIOB`。
  这大概率是示例宏定义笔误，只是因为 `SCK/MISO/MOSI` 已经打开了 `GPIOA` 时钟，所以没有暴露出来。
