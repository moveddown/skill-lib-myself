# CW32L012 定时器专题

## 主要资料

- `ATIM`：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/ATIM`
- `GTIM`：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/GTIM`
- `BTIM`：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/BTIM`
- `LPTIM`：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/LPTIM`
- `HALLTIM`：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/HALLTIM`

## 参考方向

- `ATIM`：
  高级定时器、互补输出、输入捕获等场景。
- `GTIM`：
  通用定时、PWM 输入输出等场景。
- `BTIM`：
  基本定时和简单翻转输出。
- `LPTIM`：
  低功耗定时和计数场景。
- `HALLTIM`：
  霍尔相关计时场景。

## 使用建议

- 先确认自己用的是哪一类定时器，不要在不同定时器之间直接套初始化流程。
- 涉及触发输出、输入捕获、互补输出、霍尔接口时，优先看对应专用例程。
- 若定时器又影响外设触发或引脚复用，还要回到用户手册和数据手册联合判断。
