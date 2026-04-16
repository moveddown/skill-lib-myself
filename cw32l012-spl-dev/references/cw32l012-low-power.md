# CW32L012 低功耗专题

## 主要资料

- `PWR` 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_pwr.h`
- `PWR` 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_pwr.c`
- `LPTIM` 例程：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/LPTIM`
- `LVD` 例程：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/LVD`
- `RTC` 例程：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/RTC`

## 已知情况

- `CW32L012` 资料包中没有单独名为 `Examples/PWR` 的目录。
- 低功耗相关判断应主要依赖用户手册中的电源控制、唤醒源、低功耗定时器、实时时钟和电压检测章节。

## 使用建议

- 若任务是进入低功耗、唤醒或功耗路径设计，先看用户手册，再看 `PWR` 头文件/源码。
- 若低功耗依赖定时唤醒、掉电检测或时钟保持，则同时看 `LPTIM`、`RTC`、`LVD` 资料。
- 涉及唤醒脚或时钟脚占用时，要再回到数据手册确认引脚限制。
