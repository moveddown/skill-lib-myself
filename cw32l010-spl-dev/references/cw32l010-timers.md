# CW32L010 定时器速查

## 资料来源

- 数据手册：
  第 `5 引脚定义` 章，重点看第 `24`、`25` 页的表 `5-2`、`5-3`、`5-4`
- 用户手册：
  第 `11 基本定时器（BTIM）`、`12 低功耗定时器（LPTIM）`、`13 通用定时器（GTIM）`、`14 高级定时器（ATIM）`
- SPL 头文件：
  `cw32l010_btim.h`、`cw32l010_lptim.h`、`cw32l010_gtim.h`、`cw32l010_atim.h`
- 官方例程：
  `Examples/BTIM`、`Examples/LPTIM`、`Examples/GTIM`、`Examples/ATIM`

## 定时器分类

- `BTIM`
  基本定时器，适合基础定时、中断、TOG 输出、外部触发计数
- `LPTIM`
  低功耗定时器，适合低功耗计时、LSE/LSI 场景、休眠保持
- `GTIM`
  通用定时器，适合通用定时、PWM 输入输出、捕获比较
- `ATIM`
  高级定时器，适合高级 PWM、互补输出、死区、编码器、触发 ADC

## BTIM

### 关键结构

`BTIM_TimeBaseInitTypeDef` 的常用字段：

- `BTIM_Prescaler`
- `BTIM_Mode`
- `BTIM_Period`
- `BTIM_CountMode`

常用接口：

- `BTIM_TimeBaseInit()`
- `BTIM_ITConfig()`
- `BTIM_Cmd()`

### 典型例程

- 基础定时中断：
  `Examples/BTIM/BaseTimer`
- TOG 硬件翻转输出：
  `Examples/BTIM/BaseTimer_Toggle_10Hz`
- ETR 外部触发：
  `Examples/BTIM/BaseTimer_ETR`

### 已核对的常用引脚

- `BTIM1_TOGP`:
  `PA00`
- `BTIM1_TOGN`:
  `PA01`
- `BTIM1_ETR`:
  `PA03`
- `BTIM2_ETR`:
  `PA06`
- `BTIM2_TOGP`:
  `PA07`
- `BTIM2_TOGN`:
  `PA08`

## LPTIM

### 关键结构

`LPTIM_InitTypeDef` 的常用字段：

- `LPTIM_ClockSource`
- `LPTIM_CounterMode`
- `LPTIM_Period`
- `LPTIM_Prescaler`

常用接口：

- `LPTIM_Init()`
- `LPTIM_InternalClockConfig()`
- `LPTIM_ITConfig()`
- `LPTIM_Cmd()`
- `LPTIM_SelectOnePulseMode()`
- `LPTIM_PWMStart()`

### 典型例程

- 定时器模式：
  `Examples/LPTIM/lptim_timer_mode`
- 计数器模式：
  `Examples/LPTIM/lptim_counter_mode`
- `LSE` 驱动 PWM：
  `Examples/LPTIM/lptim_pwm_LSE`

### 已核对的常用引脚

- `LPTIM_CH1`:
  `PA03`
- `LPTIM_CH2`:
  `PA04`
- `LPTIM_OUT`:
  `PA05`、`PA07`
- `LPTIM_ETR`:
  `PA06`

## GTIM

### 关键结构

`GTIM_InitTypeDef` 的常用字段：

- `ARRBuffState`
- `AlignMode`
- `Direction`
- `PulseMode`
- `EventOption`
- `UpdateOption`
- `Prescaler`
- `ReloadValue`

常用接口：

- `GTIM_TimeBaseInit()`
- `GTIM_Cmd()`
- `GTIM_ITConfig()` / `GTIM_GetITStatus()` / `GTIM_ClearITPendingBit()`
- `GTIM_OCxModeCfg()`
- `GTIM_ICxModeCfg()`

### 典型例程

- 基础定时：
  `Examples/GTIM/gtim_timer`
- PWM 输出：
  `Examples/GTIM/gtim_pwm_output`
- PWM 输入：
  `Examples/GTIM/gtim_pwm_input`

### 已核对的常用引脚

- `GTIM1_CH1`:
  `PA06`
- `GTIM1_CH2`:
  `PA05`
- `GTIM1_CH3`:
  `PA01`、`PA04`、`PB04`
- `GTIM1_CH4`:
  `PA03`、`PB03`
- `GTIM1_ETR`:
  `PB02`、`PB05`

## ATIM

### 关键结构

`ATIM_InitTypeDef` 的常用字段：

- `BufferState`
- `CounterAlignedMode`
- `CounterDirection`
- `CounterOPMode`
- `Prescaler`
- `ReloadValue`
- `RepetitionCounter`

常用接口：

- `ATIM_Init()`
- `ATIM_Cmd()`
- `ATIM_ITConfig()`
- `ATIM_OCxInit()`
- `ATIM_ICxInit()`
- `ATIM_SetComparex()`
- `ATIM_CtrlPWMOutputs()`
- `ATIM_SetPWMDeadtime()`

### 典型例程

- 基本计数：
  `Examples/ATIM/atim_basetimer`
- 外部计数：
  `Examples/ATIM/atim_counter_etr`
- 编码器：
  `Examples/ATIM/atim_encoder`
- 输入捕获：
  `Examples/ATIM/atim_input_capture`
- PWM 互补输出：
  `Examples/ATIM/atim_pwm_output_comp`
- 相位 PWM：
  `Examples/ATIM/atim_pwm_phaser`
- 触发 ADC：
  `Examples/ATIM/atim_trigger_adc`

### 已核对的常用引脚

- `ATIM_CH1`:
  `PB00`、`PB04`
- `ATIM_CH1N`:
  `PA02`、`PA04`
- `ATIM_CH2`:
  `PB01`、`PB02`
- `ATIM_CH2N`:
  `PA05`
- `ATIM_CH3`:
  `PA03`
- `ATIM_CH3N`:
  `PA06`
- `ATIM_CH4`:
  `PA00`
- `ATIM_CH5`:
  `PB05`
- `ATIM_CH5N`:
  `PB06`
- `ATIM_CH6`:
  `PA07`
- `ATIM_CH6N`:
  `PA08`

## 代表性例程配置

- `BTIM/BaseTimer`
  `8MHz` 系统时钟，`PCLK/8`，`ARR=49999`，50ms 溢出
- `GTIM/gtim_timer`
  `4MHz` 系统时钟，`Prescaler=1000-1`，`ARR=200-1`，50ms 溢出
- `ATIM/atim_basetimer`
  `8MHz` 系统时钟，`Prescaler=80-1`，`ARR=9999`，100ms 溢出
- `LPTIM/lptim_timer_mode`
  `LSE=32768Hz`，`ARR=32767`，每秒中断一次

## 使用建议

1. 先决定要的是基础定时、PWM、捕获、编码器，还是低功耗计时。
2. 再决定用 `BTIM / LPTIM / GTIM / ATIM` 哪一类。
3. 先看对应例程，确认时钟、分频、ARR、通道选择。
4. 最后回数据手册核引脚复用，避免只靠例程猜引脚。

## 注意事项

- 定时器问题常常不是外设本身错，而是：
  时钟没开、引脚 AF 没切、ARR/PSC 算错、更新事件没开
- `LPTIM` 和低功耗强相关，涉及休眠时优先联动看 `PWR`
- `ATIM` 互补输出和死区功能很强，但引脚冲突也最多，必须先核引脚表
- `PA07`、`PA08` 涉及 `SWDIO/SWCLK` 复用，拿来做 `ATIM/LPTIM/UART` 前要先确认调试接口策略

