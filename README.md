# nix-wrapper-esp-idf

自用 esp-idf 框架下的 C++ 风格组件封装。

主要对常用 esp-idf 本体组件和在线注册组件进行封装。

> 原名 `wrapper-esp32`，已更名为 `nix-wrapper-esp-idf`（registry 上旧的 `nixy4/wrapper-esp32` 保留，不再更新）。

## 为什么封装?

主要简化以下步骤的操作：

- esp-idf 初始化结构体 `xxx_config_t` 很多都结构复杂，封装后在新的 `XxxConfig` 构造函数处一次性填完，减少结构体嵌套填参的麻烦
- 部分组件初始化步骤较多，适当封装偷懒

## 安装

```bash
idf.py add-dependency "nixy4/nix-wrapper-esp-idf^0.2.2"
```

## 注意事项

- **必须启用 Log V2：`CONFIG_LOG_VERSION_2=y`**
  （`menuconfig` → `Component config` → `Log` → `Log version` → `V2`）
  `core/logger.hpp` 的 `Logger::Info(...)` 等接口用运行时格式串调用 `ESP_LOGx`；
  Log V1 的宏要求格式串是字面量，会直接报
  `error: expected ')' before 'fmt'` 编译失败。
  建议同时写入 `sdkconfig.defaults`：`CONFIG_LOG_VERSION_2=y`。
- ESP-IDF >= 5.5.4，targets：`esp32s3` / `esp32p4`。
- p4 专用源码（`core/display-dsi.cpp`、`driver/ili9881c.cpp`）只在 `IDF_TARGET=esp32p4` 时参与编译。
- 板级代码已拆分到独立组件 [`nix-board-esp-idf`](https://github.com/Nixy4/nix-board-esp-idf)，本组件不再包含 board 源码。

## 主要模块

- `core`：esp-idf 本身功能封装 —— 总线（I²C / SPI / I²S）、LEDC、显示、编码器、文件系统、FreeRTOS、OTA 等
- `middleware`：中间件封装 —— 音频编解码、LVGL 移植层、触摸、ELF loader 等
- `driver`：具体芯片驱动 —— AX P2101 / AW9523 / BQ25896 / XL9555 / ST7796 / GT911 / ILI9341 等

应用层的板级初始化在 `nix-board-esp-idf` 中，hal 层直接取 board 单例对硬件进行调用。

## License

GPL-3.0-only，详见 [LICENSE](LICENSE)。
