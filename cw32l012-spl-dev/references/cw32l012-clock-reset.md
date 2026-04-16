# CW32L012 时钟与复位

## 核心资料

- 用户手册中的时钟/复位章节
- `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/system_cw32l012.c`
- `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_sysctrl.h`
- `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/RCC`

## 使用规则

- 判断系统时钟来源、切换路径、时钟输出或外设时钟门控时，先看用户手册，再看 `system_cw32l012.c` 和 `sysctrl` 相关头文件。
- 判断复位入口、向量表、中断入口时，结合 `startup_cw32l012.s` 一起看。
- 遇到 `MCO`、`PCLKOUT`、`HSE/LSE` 等问题时，优先查看 `Examples/RCC` 下最接近的例程。

## 已知提示

- `CW32L012` 资料包中的 `RCC` 例程包含 `hsi_hse`、`hsi_lse`、`mco`、`pclkout`，适合做时钟切换和输出参考。
- 若问题最终影响外设复用或板级时钟脚占用，还需要回到数据手册的引脚相关章节确认。
