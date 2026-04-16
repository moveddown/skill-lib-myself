# CW32L010 低功耗速查

## 资料来源

- 用户手册：
  第 `3 电源控制（PWR）与功耗` 章
- SPL 头文件：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/inc/cw32l010_pwr.h`
- SPL 源码：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/src/cw32l010_pwr.c`
- 官方例程：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Examples/PWR/PWR_ConsumptionTest`

## 关键结构与接口

`PWR_InitTypeDef` 的关键字段：

- `PWR_Sevonpend`
- `PWR_SleepDeep`
- `PWR_SleepOnExit`

常用取值：

- `PWR_Sevonpend_Enable` / `PWR_Sevonpend_Disable`
- `PWR_SleepDeep_Enable` / `PWR_SleepDeep_Disable`
- `PWR_SleepOnExit_Enable` / `PWR_SleepOnExit_Disable`

核心接口：

- `PWR_Config()`
- `PWR_GotoLpmMode()`

## 官方功耗测试例程

- 例程：
  `Examples/PWR/PWR_ConsumptionTest`
- 按键唤醒输入：
  `PA06`，下降沿中断
- 调试串口：
  `UART2`，`PB05 -> TXD`，`PB06 -> RXD`
- 例程行为：
  先在 `4MHz/8MHz/16MHz/24MHz/48MHz` 下运行并打印，再切回低频进入 `deepsleep`

## 例程里的唤醒源切换

官方例程演示了多种唤醒源组合：

- `GPIOA` 外部按键
- `IWDT`
- `LPTIM`
- `UART1`
- `RTC`

实际协作时，这个例程最有价值的地方不是“完整照搬”，而是拿来确认：

- 进入 `deepsleep` 前要关哪些外设
- 唤醒后要恢复哪些时钟
- 多种唤醒源叠加时，状态变量如何管理

## 推荐使用顺序

1. 明确目标模式是 `sleep` 还是 `deepsleep`。
2. 填充 `PWR_InitTypeDef`，重点确认 `PWR_SleepDeep`。
3. 配置好所有唤醒源和中断。
4. 如果系统还依赖 `SysTick` 周期中断，先评估是否需要暂停 tick。
5. 调用 `PWR_Config()`。
6. 调用 `PWR_GotoLpmMode()` 进入低功耗。
7. 醒来后重新确认时钟、串口和周期性外设状态。

## 注意事项

- 低功耗问题不能只看 `PWR`，通常还要联动检查：
  `RCC`、`LPTIM`、`RTC`、`IWDT`、`UART`
- 如果唤醒后串口异常，先检查：
  时钟源是否切回、波特率配置是否按当前 `PCLK` 重算
- 使用 `PA06`、`PA05`、`PB05`、`PB06` 时，要注意和 `LPTIM/UART` 等例程默认引脚是否冲突
