# CW32L012 DMA 专题

## 主要资料

- 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_dma.h`
- 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_dma.c`
- 例程目录：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/DMA`

## 可直接参考的例程

- `DMA_SoftTrigger_Poll`
- `ADC/adc_results_with_dma_transfer`
- `UART/UART_DMA_Transfer`

## 使用建议

- 独立看 `DMA` 时先从 `DMA_SoftTrigger_Poll` 建立最小流程。
- 若 `DMA` 是为 `ADC` 或 `UART` 服务，要同时看目标外设例程，不要只看 `DMA` 单一示例。
- 传输方向、触发源、完成标志和中断处理要以用户手册和头文件定义为准。
