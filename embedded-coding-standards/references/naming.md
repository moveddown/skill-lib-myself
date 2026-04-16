# 命名规范

## 总原则

- 命名优先表达职责，不优先追求短。
- 公共符号必须能一眼看出模块归属。
- 同一模块的文件名、类型名、函数名前缀保持一致。

## 文件命名

- 文件名采用模块前缀风格，例如：
  `uart_drv.c`、`uart_drv.h`、`key_scan.c`、`key_scan.h`
- 头文件与源文件保持一一对应。
- 不使用 `misc.c`、`common2.c`、`temp.c` 这类无语义文件名。

## 公共函数命名

- 公共函数采用 `module_action()` 风格，例如：
  `uart_drv_init()`、`uart_drv_write()`、`key_scan_poll()`
- 动作名优先使用清晰动词：
  `init`、`deinit`、`config`、`enable`、`disable`、`read`、`write`、`poll`、`process`
- 不使用无上下文的公共函数名，例如：
  `Init()`、`ReadData()`、`Handle()`

## 静态函数命名

- 静态函数仍保持模块内可识别前缀，例如：
  `uart_drv_wait_txe()`、`key_scan_update_state()`
- 不使用含糊缩写或过短命名，例如：
  `proc()`、`hdl()`、`tmp_fn()`

## 类型命名

- 结构体、枚举、联合体优先带模块前缀。
- 配置结构体推荐使用：
  `module_config_t`
- 状态枚举推荐使用：
  `module_state_t`
- 错误码枚举推荐使用：
  `module_err_t`

## 宏命名

- 宏使用全大写加下划线。
- 宏名前缀必须体现模块归属，例如：
  `UART_DRV_TIMEOUT_MS`
- 位定义、寄存器掩码、编译开关、固定配置值分别保持一致命名风格。

## 变量命名

- 全局变量必须带模块前缀，避免跨文件重名。
- 静态文件域变量推荐带模块语义前缀，例如：
  `uart_drv_tx_busy`
- 局部变量可以简洁，但不能失去语义，例如：
  `write_len`、`timeout_ms`、`rx_byte`

## 禁止项

- 禁止单字母全局变量名。
- 禁止跨模块公共符号没有前缀。
- 禁止为了“短”而使用无法直接理解的缩写。
- 禁止同一模块中混用多套命名风格。
