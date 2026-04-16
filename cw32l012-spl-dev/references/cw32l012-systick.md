# CW32L012 SysTick 专题

## 主要资料

- 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_systick.h`
- 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_systick.c`

## 使用建议

- 简单系统节拍、毫秒延时、超时轮询时，先看 `systick` 头文件和源文件。
- 若项目已经有定时器或 `RTOS` 节拍，不要盲目再叠一套 `SysTick` 逻辑。
- 若节拍精度依赖系统时钟切换，需同步核对 `RCC` 配置和 `system_cw32l012.c`。
