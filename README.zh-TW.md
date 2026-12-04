# Sample_Project_RH850_S1_ISP_Boot_loader_I2C_app

[繁體中文](README.zh-TW.md) | [English](README.md)

EVM R7F701684／16 MHz 的獨立 RH850／F1KM-S1 I2C App 工程。

| 項目 | 設定 |
| --- | --- |
| Boot／App | Boot 64 KiB、App 10000、metadata 10100／256 bytes、EBASE 10200、INTBP 10400／512 entries、code 11000 |
| I2C data | RIIC1 SCL P8_1、SDA P8_0，7-bit 0x20、100 kHz |
| 診斷 Log | RLIN30 TX P0_2／RX P0_3，115200 8-N-1，經 J14 連至板載 UART／USB |
| Flash | FCL 32 KiB App erase、256-byte page write，RAM copy／ECC-safe read guards |

- App identity 與 IRQ 由 app_image_config.h、app_irq_handlers.h 設定。image_metadata_config.h 負責 MCU／Flash／format，isp_transport_config.h 負責所選 bus。
- 可直接使用 CS+／CC-RH Build／Rebuild，既有 hooks 使用 PowerShell。build.ps1 是工程根目錄的替代入口。
- Boot 使用 DefaultBuild/boot0000_FFFF.hex，App 使用以工程命名的 _update.bin，Transfer 使用以工程命名的 standalone HEX。Build report 摘要實際 linked data。
- Smart Configurator Generate Code 後，執行相同 Rebuild 或 build.ps1。Hooks 重新產生受管理的 projections，並驗證 linked metadata、全部 512 IRQ entries 與 RAM execution sections。App-only 建置保留配對 Boot。
- I2C reset command 等待完整 reply 與 STOP 後才生效。Source warnings 已清除，目前 CC-RH 環境仍有 license diagnostics 及已審查的 prebuilt-library .text alignment mismatch。
- I2C ISP 使用以工程命名的 _update.bin。Installed App 在 startup 後回報 readiness 與 metadata。

## App 計時測試映像

- 成功建置 App 後，`test_bins/auto/` 會產生以 FF 填充的測試 BIN。`test_bins/auto/index.html` 依實際 size、CRC 與 hash 列出可選映像。
- 測試集包含支援的 Flash-budget tiers 與宣告的 App capacity。小於可執行映像或大於實體 Flash 的 tier 會略過。
- `DefaultBuild/*_update.bin`、code、IRQ tables 與 release 設定保持不變。僅更新測試映像的長度、FF padding 與最後 CRC。
- 自動重建僅更新這組受管理的檔案，遇到已變更或未知的檔案時停止取代。手動 `generate_test_bins.bat` 另建一批。
- 量測時使用相符的 ISP workflow，保留 JSON／HTML operation report。

詳見 [測試映像指南](https://released.github.io/slide_boot_loader_for_RL78/#device-test-images)。

## 相關範例與操作

[Transfer](https://github.com/released/Sample_Project_RH850_S1_I2C_Slave_Transfer) | [Boot](https://github.com/released/Sample_Project_RH850_S1_ISP_Boot_loader_I2C) | [RH850 I2C 指南](https://released.github.io/slide_boot_loader_for_RH850/i2c-device.html#upgrade-rh850-i2c)

## 工程入口

- `custom_func.c` 提供 `hardware_init()` 初始化與 `loop()` 前景服務。應用程式的初始化與前景工作放在這些 callback，保留既有通訊 service 呼叫。
- 所選的 main／startup adapter 管理入口與交接。
- 產生的周邊原始檔留在 `src/`。使用 Code Generator 或 Smart Configurator 後，保留 MTPJ 的來源檔選擇，再重建檢查映像與向量。

## 專案配置與獨立建置

此專案包含自己的來源碼、設定 header 與建置工具，不需要相鄰的 Boot、App 或 Transfer checkout 才能編譯。資料夾名稱須與 `.mtpj` 檔名相符，必要時移除 ZIP 下載附加的尾碼。可在 CS+ 執行 Rebuild，或使用以下本地 PowerShell 入口：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
```

| 位置 | 責任 |
| --- | --- |
| `custom_func.c` | `hardware_init()` 初始化、`loop()` 週期工作與 runtime orchestration |
| `hal/can` | 此專案使用的 CAN service、controller driver 與 adapter |
| `hal/device` | Device、clock、peripheral 與 CPU handoff APIs |
| `hal/image` | Metadata parser／profile、映像驗證與軟體 CRC |
| `hal/flash` | 所選映像需要的 Flash 存取與 geometry APIs |
| `hal/isp` | Update／Transfer protocol 與 transport APIs |
| 根目錄設定 header | 本地 MCU／Flash、handoff 與通訊契約 |
| `tools` 與根目錄 PowerShell helpers | 本地 metadata／IRQ 產生與已連結映像檢查 |
| `src` | Code Generator 或 Smart Configurator 周邊原始碼 |

- 只有目前 CS+ 專案設定註冊的原始檔會參與連結。
- 產生的 main／vector 實作不得成為第二個有效入口。
- 程式碼產生後，保留 `custom_func.c` callbacks 與所選 startup adapter。

- Boot 與 App 各自持有本地契約。安裝配對映像時，MCU、Flash layout、image format、IRQ ABI、handoff 與通訊設定須相容。
- App release 在 App 專案的 `app_image_config.h` 與 `app_irq_handlers.h` 編輯。重建所選 App 後，重新產生 metadata、vectors、update BIN 與 timing BINs。
- App-only 建置不需要 Boot sources，也不改寫 Boot。選用的合併映像封裝可在 validated Boot artifacts 存在時讀取它們。

## 診斷文字輸出

工程本地 `retarget_config.h` 在編譯時選擇 formatter：

```c
#define TINY_PRINTF_FULL 1 /* 1: Full C99-format mode; 0: Current mode. */
```

- Mode 變更後須 Rebuild。Full 為預設，支援 C99 integer、string／character、pointer、`f/F/e/E/g/G/a/A`、`n`、`hh/h/l/ll/j/z/t/L`、flags、numeric／dynamic width 與 precision。
- Current 保留既有 format subset、finite rounding 與 attempted-character counts。
- 兩者均保留 streamed precision 與工程有界的 UART0 等待，ISP data 使用獨立介面。

```c
#include "retarget.h"
/* Foreground, after UART0 initialization. Use types matching each format. */
tiny_printf("counter=%lu status=0x%08lX\r\n", counter, status);
tiny_printf("voltage=%*.*f size=%zu\r\n", 12, 3, voltage, size);
```

- Full 使用固定 C locale 與 nearest／ties-to-even rounding。精確十進位轉換不呼叫 vendor `printf`。
- Double／long-double precision 依所選 CC-RH `-Xdbl_size` 設定，兩種類型須相同。多印小數位不會增加 floating-point precision。
- `%lc`／`%ls` 接受 C-locale ASCII wide characters，無法表示的字元回傳負值。一般 `%s` 複製 encoded bytes。
- `%p` 使用 hexadecimal `0x...`，null 為 `0x0`。C standard 將 pointer notation 定義為 implementation-defined。

- Full 回傳 UART 接受的字元數，format／count／encoding error 或 UART timeout 則回傳負值。這不代表 receiver／wire acknowledgement。
- `SendChar()` 在既有等待上限內回傳接受的 unsigned byte 或 -1。Current mode 忽略 hook error，保留 attempted-output count。
- Formatting 在 foreground 執行，不在 ISR 或 Flash P／E 路徑執行。

Format 範例與 mode table 見 [RH850 Log 指南](https://released.github.io/slide_boot_loader_for_RH850/app-development.html#rh850-runtime-log)。

## UART0 本機 console

- 診斷 UART0 使用 115200、8-N-1，UART1 或 I2C 保持為二進位 ISP 資料通道。
- `z` 或 `Z` 在目前回覆完成後要求一般 MCU reset。I2C 的完成條件包含最後 NACK／STOP。
- 前景 RX／TX trace 顯示 16-bit sequence、command、length 與完整有效 payload。`LOG_DROP` 計算丟棄的文字記錄。
- G16 在接受下一個 framed request 前，最多使用既有 packet buffer 服務文字 200 ms。其他 MCU 使用有界 snapshot queue。

## 角色與啟動流程

- 角色：App。
- [RH850／I2C Boot／App 流程與平台差異](https://released.github.io/slide_boot_loader_for_RH850/architecture.html#boot-flow-rh850-i2c)。
- Transfer 使用自己的 programmer HEX，不進入 Flash 更新路徑。
- Boot 與 App 維持配對的映像及 IRQ 契約。
