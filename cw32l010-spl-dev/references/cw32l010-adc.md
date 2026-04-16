# CW32L010 ADC 速查

## 资料来源

- 数据手册：
  第 `5 引脚定义` 章，重点看第 `24`、`25` 页的表 `5-2`、`5-3`、`5-4`
- 用户手册：
  第 `20 模数转换器（ADC）` 章，章节起始页约 `502`
- SPL 头文件：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/inc/cw32l010_adc.h`
- 官方例程：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Examples/ADC`

## ADC 通道与引脚

根据数据手册第 `24`、`25` 页，可直接整理出以下映射：

| ADC 通道 | 引脚 |
| --- | --- |
| `ADC_IN0` | `PA00` |
| `ADC_IN1` | `PA01` |
| `ADC_IN2` | `PA02` |
| `ADC_IN3` | `PA03` |
| `ADC_IN4` | `PA04` |
| `ADC_IN5` | `PA05` |
| `ADC_IN6` | `PA06` |
| `ADC_IN7` | `PB00` |
| `ADC_IN8` | `PB01` |
| `ADC_IN9` | `PB02` |
| `ADC_IN10` | `PB03` |
| `ADC_IN11` | `PB04` |
| `ADC_IN12` | `PB05` |
| `ADC_IN13` | `PB06` |

## 关键配置结构

`ADC_InitTypeDef` 的关键字段：

- `ADC_ClkDiv`
  支持 `ADC_Clk_Div1`、`Div2`、`Div4`、`Div8`
- `ADC_ConvertMode`
  头文件里可见 `ADC_ConvertMode_Once`、`ADC_ConvertMode_Continuous`
- `ADC_SQREns`
  决定序列通道数量
- `ADC_IN0` 到 `ADC_IN7`
  每个元素都包含：
  `ADC_InputChannel`、`ADC_SampTime`

常见采样时间可在头文件中看到，例如：

- `ADC_SampTime1Clk`
- `ADC_SampTime9Clk`
- `ADC_SampTime390Clk`

## 常用接口

- 初始化：
  `ADC_Init()`
- 使能 / 关闭：
  `ADC_Enable()`、`ADC_Disable()`
- 软件启动：
  `ADC_SoftwareStartConvCmd()`
- 外部触发配置：
  `ADC_ExtTrigCfg()`
- 中断配置：
  `ADC_ITConfig()`
- 获取转换结果：
  `ADC_GetConversionValue()`
- 清中断：
  `ADC_ClearITPendingBit()`、`ADC_ClearITPendingAll()`

高频中断：

- 单次转换完成：
  `ADC_IT_EOC`
- 序列转换完成：
  `ADC_IT_EOS`

## 触发源

头文件中可以看到 ADC 支持多种外部触发源，例如：

- `ADC_TRIG_UART1`
- `ADC_TRIG_UART2`
- `ADC_TRIG_SPI1`
- `ADC_TRIG_BTIMxTRGO`
- `ADC_TRIG_GTIM1CCx`
- `ADC_TRIG_ATIMTRGO`

如果任务涉及定时器触发 ADC，优先回看：

- 用户手册第 `20` 章
- `Examples/ADC/adc_sgl_ext_trig`

## 官方单通道软件触发例程

- 例程：
  `Examples/ADC/adc_sgl_sw`
- 例程时钟：
  `HSI 6 分频`，`PCLK=HCLK=SysClk=8MHz`
- 例程配置：
  `ADC_Clk_Div1`、`ADC_ConvertMode_Once`、`ADC_SqrEns0to0`
- 例程结果获取方式：
  同时演示了查询方式和中断方式

## 推荐初始化顺序

1. 使能 ADC 对应 GPIO 时钟和 ADC 时钟。
2. 把目标引脚切到模拟模式。
3. 配置 `ADC_InitTypeDef`：
   时钟分频、转换模式、通道数量、通道号、采样时间。
4. 调用 `ADC_Init()`。
5. 如有需要，先清中断再配置 `ADC_ITConfig()`。
6. 调用 `ADC_Enable()`。
7. 调用 `ADC_SoftwareStartConvCmd(ENABLE)` 或配置外部触发。

## 注意事项

- 使用 ADC 前，目标引脚必须切到模拟输入模式，不能沿用普通 GPIO 模式。
- 官方 `adc_sgl_sw` 例程存在明显不一致：
  `readme.txt` 写的是 `AIN8:PB01`，
  代码注释写的是 “set PB01 as AIN8 INPUT”，
  但 `main.c` 实际执行的是 `PB06_ANALOG_ENABLE()` 并选择 `ADC_InputCH13`。
- 根据数据手册，`PB01 -> ADC_IN8`，`PB06 -> ADC_IN13`，所以这个例程在文档、注释、代码三者之间并不一致。
- 后续复用该例程时，应以数据手册和实际代码为准，并重新核对板级接线，不要直接照搬 `readme` 说明。
