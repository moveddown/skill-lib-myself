# CW32L012 UART 专题

## 主要资料

- 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_uart.h`
- 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_uart.c`
- 例程目录：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/UART`

## 可直接参考的例程

- `UART_Printf`
- `UART_DMA_Transfer`
- `UART_Interrupt_Driven_TransmitReceive`
- `UART_Auto_BaudRate`
- `UART_SyncComm`

## 使用建议

- `printf` 或调试输出优先看 `UART_Printf`。
- 需要 `DMA` 配合传输时，先看 `UART_DMA_Transfer`，再结合 `DMA` 头文件和例程。
- 涉及同步通信、自动波特率、数据匹配时，优先找对应专用例程，不要从普通轮询例程硬推。
- 引脚复用和串口实例是否可落在目标引脚上，最终仍要回到数据手册确认。
