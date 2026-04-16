# CW32L010 SysTick 速查

## 资料来源

- SPL 头文件：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/inc/cw32l010_systick.h`
- SPL 源码：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/src/cw32l010_systick.c`
- 使用示例：
  多个例程里直接调用 `InitTick()` 和 `SysTickDelay()`

## 核心接口

- `InitTick(uint32_t HclkFreq)`
- `SysTickDelay(uint32_t Delay)`
- `GetTick()`
- `SuspendTick()`
- `ResumeTick()`

## Tick 频率定义

头文件中定义了：

- `TICK_FREQ_10HZ`
- `TICK_FREQ_100HZ`
- `TICK_FREQ_1KHZ`
- 默认：
  `TICK_FREQ_DEFAULT = TICK_FREQ_1KHZ`

## 使用方式

最常见的调用方式是：

1. 系统时钟稳定后调用 `InitTick(HclkFreq)`
2. 需要粗粒度延时时调用 `SysTickDelay()`
3. 需要系统运行时间时调用 `GetTick()`

## 适用场景

- 例程初始化后的简单毫秒级延时
- 调试打印前后的节拍控制
- 按键消抖、状态切换等待

## 低功耗相关

如果系统准备进入低功耗，并且不希望 `SysTick` 周期中断持续唤醒内核，可考虑：

- 进入前：
  `SuspendTick()`
- 唤醒恢复后：
  `ResumeTick()`

## 注意事项

- `InitTick()` 依赖当前 `HCLK`，切换系统时钟后如果节拍异常，要重新初始化
- `SysTickDelay()` 更适合简单阻塞延时，不适合严格实时场景
- 长延时和低功耗场景，通常更适合让 `LPTIM` 或 `RTC` 接管，而不是一直靠 `SysTick`
