# CW32L010 UART 速查

## 资料来源

- 数据手册：
  第 `5 引脚定义` 章，重点看第 `24`、`25` 页的表 `5-2`、`5-3`、`5-4`
- 用户手册：
  第 `16 通用异步收发器（UART）` 章，章节起始页约 `390`
- SPL 头文件：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/inc/cw32l010_uart.h`
- 官方例程：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Examples/UART`

## 外设实例

- 根据 `cw32l010_uart.h` 的 `IS_UART_ALL_PERIPH`，当前芯片只支持：
  `CW_UART1`、`CW_UART2`

## 常用引脚候选

这些候选来自数据手册表 `5-3`、`5-4`，也可在 `cw32l010_gpio.h` 的 AF 宏中直接看到。

| 信号 | 候选引脚 |
| --- | --- |
| UART1_RXD | `PA00`、`PA05`、`PA07`、`PB00` |
| UART1_TXD | `PA01`、`PA06`、`PA08`、`PB01` |
| UART2_RXD | `PA04`、`PB03`、`PB06` |
| UART2_TXD | `PA03`、`PB02`、`PB04`、`PB05` |

## 官方轮询例程

- 例程：
  `Examples/UART/UART_Polling`
- 例程使用：
  `CW_UART2`
- 实际引脚：
  `PB05 -> UART2_TXD`，`PB06 -> UART2_RXD`
- 例程时钟：
  `HSIOSC 6 分频`，`PCLK=HCLK=SysClk=8MHz`
- 例程波特率：
  `9600`
- 例程典型配置：
  `UART_Over_16`、`UART_Source_PCLK`、`UART_StopBits_1`、`UART_Parity_No`、`UART_Mode_Rx | UART_Mode_Tx`

## 关键配置结构

`UART_InitTypeDef` 里最常用的字段：

- `UART_BaudRate`
- `UART_Over`
  可选 `UART_Over_16`、`UART_Over_8`、`UART_Over_4`、`UART_Over_sp`
- `UART_Source`
  可选 `UART_Source_PCLK`、`UART_Source_LSE`、`UART_Source_LSI`
- `UART_UclkFreq`
- `UART_StartBit`
- `UART_StopBits`
  常见 `UART_StopBits_1`、`UART_StopBits_2`
- `UART_Parity`
  常见 `UART_Parity_No`、`UART_Parity_Even`、`UART_Parity_Odd`
- `UART_HardwareFlowControl`
- `UART_Mode`
  常见 `UART_Mode_Tx`、`UART_Mode_Rx`

## 常用接口与标志位

- 初始化：
  `UART_Init()`
- 中断使能：
  `UART_ITConfig()`
- 发送 8 位数据：
  `UART_SendData_8bit()`
- 接收 8 位数据：
  `UART_ReceiveData_8bit()`
- 查询标志：
  `UART_GetFlagStatus()`
- 清除标志：
  `UART_ClearFlag()`、`UART_ClearITPendingBit()`

高频中断/标志位：

- 接收完成：
  `UART_IT_RC` / `UART_FLAG_RC`
- 发送数据寄存器空：
  `UART_IT_TXE` / `UART_FLAG_TXE`
- 发送完成：
  `UART_IT_TC` / `UART_FLAG_TC`

## 推荐初始化顺序

1. 使能系统时钟，并确认 UART 的 `UCLK` 来源。
2. 使能 GPIO 时钟和 UART 外设时钟。
3. 配置 TX/RX 引脚的 GPIO 模式。
4. 配置引脚 AF 复用。
5. 填充 `UART_InitTypeDef` 并调用 `UART_Init()`。
6. 如果使用中断，再配置 `NVIC` 和 `UART_ITConfig()`。
7. 收发数据时结合 `RC`、`TXE`、`TC` 标志位判断。

## 注意事项

- `PA07`、`PA08` 复位后默认为 `SWDIO`、`SWCLK`，如果要复用成 UART，需要先确认调试口占用问题。
- 不要只看例程选引脚，最终以数据手册表 `5-2` 到 `5-4` 为准。
- `UART_Source` 支持 `PCLK/LSE/LSI`，换时钟源时要同步更新 `UART_UclkFreq`。
