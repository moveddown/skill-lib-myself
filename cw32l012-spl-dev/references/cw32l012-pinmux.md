# CW32L012 引脚与复用

## 资料优先级

- 引脚功能、复用关系、封装差异：
  先看数据手册。
- 外设复用方向、输入输出模式、初始化顺序：
  再看用户手册对应外设章节。
- 官方例程只能作为落地参考，不能替代数据手册做正式判定。

## 审查要点

- 先确认目标封装是否提供该物理引脚。
- 再确认该引脚是否支持目标外设功能或目标复用方向。
- 再检查是否与 `SWD`、外部时钟相关引脚、板级保留脚或用户声明的占用资源冲突。
- 若例程中的管脚写法与数据手册冲突，以数据手册为准。

## 查找入口

- 数据手册：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/CW32L012_DataSheet_CN_V1.0 (1).pdf`
- GPIO 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_gpio.h`
- GPIO 例程目录：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/GPIO`

## 与引脚审查 skill 的关系

- 若任务是正式判断“这组引脚能不能这样分配”，应交给 `cw32l012-pin-check`。
- `cw32l012-spl-dev` 负责事实查阅和资料定位，不承担固定格式的正式审查流程。
