# CW32L012 Flash 专题

## 主要资料

- 头文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/inc/cw32l012_flash.h`
- 源文件：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Libraries/src/cw32l012_flash.c`
- 例程目录：
  `../assets/vendor/CW32L012_StandardPeripheralLib_V1.0.3/Examples/FLASH`

## 可直接参考的例程

- `flash_EraseWrite`
- `flash_FullChipErase`
- `flash_safety_lib_call`
- `flash_safety_lib_create`
- `OTP_Write`

## 使用建议

- 普通擦写优先看 `flash_EraseWrite`。
- 整片擦除、`OTP`、安全库相关操作要看对应专用例程，不要把普通擦写流程直接套过去。
- 擦写边界、保护行为、等待时序和失败路径要以用户手册和头文件定义为准。
