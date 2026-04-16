# CW32L010 Flash 速查

## 资料来源

- 用户手册：
  第 `7 FLASH存储器` 章
- SPL 头文件：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Libraries/inc/cw32l010_flash.h`
- 官方例程：
  `../assets/vendor/CW32L010_StandardPeripheralLib_V1.0.7/Examples/FLASH`

## 官方例程

- 擦除 / 写 / 读校验：
  `Examples/FLASH/flash_EraseWrite`
- 整片擦除：
  `Examples/FLASH/flash_FullChipErase`

`flash_EraseWrite` 例程特点：

- 系统时钟：
  `HSI 12 分频`，`4MHz`
- 操作页面：
  最后一个页面，例程按 `127` 页处理
- 流程：
  解锁页面 -> 擦除 -> 空白校验 -> 写入 -> 读回比对 -> 锁页

## 常用接口

- 设置等待周期：
  `FLASH_SetLatency()`
- 预取和缓存：
  `FLASH_PrefetchCmd()`、`FLASH_CacheCmd()`
- 读保护等级：
  `FLASH_GetReadOutLevel()`、`FLASH_SetReadOutLevel()`
- 页面解锁 / 上锁：
  `FLASH_UnlockPage()`、`FLASH_UnlockPages()`、`FLASH_LockPage()`、`FLASH_LockAllPages()`
- 擦除：
  `FLASH_ErasePage()`、`FLASH_ErasePages()`
- 写入：
  `FLASH_WriteBytes()`、`FLASH_WriteHalfWords()`、`FLASH_WriteWords()`
- 状态和中断：
  `FLASH_GetStatus()`、`FLASH_ITConfig()`、`FLASH_GetITStatus()`、`FLASH_ClearITPendingBit()`

## 常用状态位

- `FLASH_FLAG_BSY`
- `FLASH_FLAG_PGERR`
- `FLASH_FLAG_WRPRTERR`
- `FLASH_FLAG_PCERR`

## 常用参数限制

头文件中能直接看到：

- 地址范围检查：
  `IS_FLASH_ADDRESS(ADDRESS) < 0x00040000`
- 页面号检查：
  `IS_FLASH_PAGE_Number(PAGENUMBER) <= 511`

## 实际使用建议

1. 先根据芯片实际容量确认目标地址和页号。
2. 擦写前先解锁对应页面。
3. 擦除后先做空白校验，再写入。
4. 写入后必须读回校验。
5. 操作结束后重新上锁。

## 注意事项

- 头文件给出的页号上限是通用接口约束，不等于当前芯片实际页数。
- 当前资料包的数据手册写明 `CW32L010` 为 `64KB Flash`，`flash_EraseWrite` 例程按最后一页 `127` 页操作，这与 `64KB / 512B = 128` 页是一致的。
- 所以后续工程里不要直接照搬“<=511 页”，而要按当前具体芯片容量换算真实可用页号。
- Flash 擦写是高风险操作，涉及参数存储时，建议把：
  页号、地址范围、数据长度、掉电恢复策略
  单独写进你们自己的板级或业务级 reference。
