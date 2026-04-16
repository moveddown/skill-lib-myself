---
name: cw32l012-pin-check
description: 当任务涉及 CW32L012 的引脚分配审查、功能到引脚映射合法性判断、复用冲突检查、SWD/时钟脚风险识别，或需要给出 1 组可落地替代引脚方案和配置方向时使用。适用于用户提供文字版“功能=引脚”清单和目标效果的场景；不负责芯片资料速查、代码规范或直接生成代码。
---

# CW32L012 引脚检查
## 适用范围

- 本 skill 只用于 `CW32L012` 的专用引脚检查。
- 输入至少应包含两类信息：
  一是“功能到引脚映射”的文字清单；
  二是目标效果，例如“串口打印”“I2C 读写 EEPROM”“SPI 驱动屏幕”。
- 适合处理以下任务：
  判断某组引脚映射是否合理；
  检查复用冲突、`SWD` 冲突、时钟脚冲突、明显资源冲突；
  在发现问题后给出 1 组更推荐的替代引脚方案；
  在映射成立时给出配置方向，但不展开成代码。

## 职责边界

- 本 skill 负责：
  基于 `CW32L012` 的真实资料做引脚审查，输出固定格式结论。
- 本 skill 不负责：
  重新承担芯片资料速查；
  编码规范、命名规范、注释规范；
  直接生成初始化代码或驱动代码；
  仅凭图片做正式判定。
- 若任务需要芯片事实细节，优先复用：
  [../cw32l012-spl-dev/SKILL.md](../cw32l012-spl-dev/SKILL.md)
- 若任务需要代码实现或代码整理，转交：
  [../embedded-coding-standards/SKILL.md](../embedded-coding-standards/SKILL.md)

## 默认工作原则

- 先判引脚，再谈配置。
- 不凭经验补全未给出的映射。
- 不在本 skill 内重复维护大段 `CW32L012` 引脚矩阵。
- 默认复用 `cw32l012-spl-dev` 中的芯片事实，尤其是：
  [../cw32l012-spl-dev/references/cw32l012-pinmux.md](../cw32l012-spl-dev/references/cw32l012-pinmux.md)
  [../cw32l012-spl-dev/references/cw32l012-clock-reset.md](../cw32l012-spl-dev/references/cw32l012-clock-reset.md)
  以及与目标外设对应的专题参考。
- 信息不足时只做有限判断，必须区分“已确认项”和“未判定项”。
- 发现冲突时只给 1 组最推荐替代，不罗列所有排列组合。

## 默认检查内容

- 引脚是否支持目标功能或目标复用方向。
- 同一引脚是否被映射为多个互斥功能。
- 是否占用了 `SWD` 相关引脚。
- 是否占用了时钟相关特殊引脚。
- 是否存在明显外设实例冲突。
- 是否违反用户明确声明的保留脚、禁用脚、占用资源、不可修改引脚。

## 输入要求

- v1 正式输入必须是文字清单。
- 推荐格式参考：
  [references/input-format.md](references/input-format.md)
- 若用户只给图片，不做正式判定；要求转成文字清单后再审查。

## 输出要求

- 统一使用以下结构：
  `结论`
  `问题列表`
  `推荐替代`
  `配置方向`
  `未判定项`
- 输出格式细节参考：
  [references/output-format.md](references/output-format.md)
- 配置方向只写到：
  外设实例、`GPIO` 模式、`AF` 方向、初始化顺序。
- 不直接写代码。

## 参考入口

- 审查流程：
  [references/review-flow.md](references/review-flow.md)
- 输入格式：
  [references/input-format.md](references/input-format.md)
- 冲突规则：
  [references/conflict-rules.md](references/conflict-rules.md)
- 输出格式：
  [references/output-format.md](references/output-format.md)
- 信息不足与边界处理：
  [references/fallback-and-boundaries.md](references/fallback-and-boundaries.md)
