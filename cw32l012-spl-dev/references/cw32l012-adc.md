# CW32L012 ADC 专题

## 主要资料

- 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_adc.h`
- 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_adc.c`
- 例程目录：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/ADC`

## 可直接参考的例程

- `adc_sgl_sw`
- `adc_sgl_wdt`
- `adc_sqr_ext_trig`
- `adc_sqr_trig_byBtim`
- `adc_multi-channel_sequence_continuous`
- `adc_results_with_dma_transfer`
- `adc_master_slave_sw`
- `adc_get_AVcc_temp_refBgr1v2`

## 使用建议

- 单次采样、序列采样、外部触发、定时器触发、`DMA` 搬运都有对应例程。
- 涉及温度传感器、内部参考或 `AVcc` 相关测量时，优先看专用例程，不要从普通单通道例程硬改。
- 若问题涉及采样引脚或模拟输入通道编号，必须回到数据手册确认。
