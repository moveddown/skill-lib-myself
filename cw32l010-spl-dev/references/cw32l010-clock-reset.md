# CW32L010 时钟与复位

## 主要来源

- 用户手册第 `4 复位和时钟（RCC）` 章
- `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/src/system_cw32l010.c`
- `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Examples/RCC`

## 优先查看内容

- 复位来源：
  用户手册 `4.1 系统复位`
- 外设复位：
  用户手册 `4.2 外设复位`
- 时钟源和时钟控制：
  用户手册 `4.3 时钟及控制`
- 时钟启动与状态检测：
  用户手册 `4.4 时钟启动、校准与状态检测`
- 系统时钟切换：
  用户手册 `4.5 SysClk系统时钟切换`

## 实战查找流程

1. 先确认目标时钟源是 `HSI`、`HSE`、`LSI` 还是 `LSE`。
2. 再确认目标外设是否还依赖 `AHBEN`、`APBEN1` 或 `APBEN2` 中的时钟使能位。
3. 查看 `system_cw32l010.c`，确认当前资料包默认初始化路径。
4. 查看最接近的 `Examples/RCC` 工程，看官方是否已经给出切换示例。
5. 如果涉及低功耗，再补看用户手册第 `3 电源控制（PWR）与功耗` 章。

## 相关例程

- `Examples/RCC/rcc_hsi_hse`
- `Examples/RCC/rcc_hsi_lse`
- `Examples/RCC/rcc_hsi_lsi`
- `Examples/RCC/rcc_mco`
- `Examples/RCC/rcc_pclkout`

## 知识沉淀模板

### 系统默认状态

- 建议来源：
  `system_cw32l010.c`

### 时钟切换流程

- 建议来源：
  用户手册 `4.5.1` 到 `4.5.6`

### 常见风险点

- 建议来源：
  时钟稳定检测、起振失败检测、外设时钟使能依赖。
