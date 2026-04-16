# CW32L012 SPI 专题

## 主要资料

- 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_spi.h`
- 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_spi.c`
- 例程目录：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/SPI`

## 可直接参考的例程

- `SPI_FullDuplex_ComPolling`

## 使用建议

- 当前资料包里的 `SPI` 例程较集中，遇到片选管理、时序模式、收发流程问题时，应同时看用户手册和例程。
- 若要扩展到屏幕、Flash 或外部器件，先确认时钟极性/相位、片选管理方式和目标引脚复用。
- 例程可以作为最小可运行参考，但外设能力和引脚功能仍以手册为准。
