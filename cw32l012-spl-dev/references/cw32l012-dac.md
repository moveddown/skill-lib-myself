# CW32L012 DAC 专题

## 主要资料

- 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_dac.h`
- 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_dac.c`
- 例程目录：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/DAC`

## 可直接参考的例程

- `DAC_WaveNoise_SingleCh_SwTrig`
- `DAC_WaveTriangle_SingleCh_SwTrig`
- `DAC_Wave_DualCh_SwTrig`
- `DAC_Wave_DualCh_HwTrig`

## 使用建议

- 单通道、双通道、软件触发和硬件触发都有对应例程。
- 若 `DAC` 与 `VC`、`OPA` 或其他模拟模块联动，要额外查用户手册中的对应模块章节。
- 输出引脚和模拟链路约束仍要回到数据手册确认。
