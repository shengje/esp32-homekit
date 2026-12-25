# ESP HomeKit 應用集

統一管理 ESP 系列開發板進 Apple Home 的應用，不需要橋接器主機，也不需要 Home Assistant。

| 應用 | 板子 | 方式 | 狀態 |
|---|---|---|---|
| SwitchBot Bot 按壓開關（本頁） | ESP32-WROOM-32 | ESPHome + HAP-ESPHome | 編譯驗證通過，待實機測試 |
| [NodeMCU HomeKit 開關](esp8266-homekit-switch/) | ESP8266 NodeMCU | Arduino-HomeKit-ESP8266 | 實機配對成功（2026-12-25） |
| [SwitchBot + 冷氣組合版](esp32-switchbot-ac/) | ESP32-WROOM-32 | ESPHome + 修好的 HAP-ESPHome | 編譯驗證通過，待實機測試 |

---

# ESP32 SwitchBot Bot HomeKit 橋

用一塊經典 ESP32-WROOM-32 開發板，把 SwitchBot Bot（開關機器人）直接橋進 Apple Home，不需要 SwitchBot Hub，也不需要 Home Assistant。

## 原理

- [HAP-ESPHome](https://github.com/rednblkx/HAP-ESPHome) 外部元件讓 ESP32 直接成為 HomeKit 橋（編譯時自動抓取，不包含在本 repo）。
- ESPHome 的 `ble_client` 連到 Bot，寫入 SwitchBot 官方 BLE open API 指令（按壓 = `57 01 00`）。
- HomeKit 裡的開關是「瞬時按鈕」：打開 → Bot 按一下 → 1 秒後自動跳回關閉，方便下次再按。

## 硬體

- ESP32-WROOM-32 經典 DevKit（30-pin，Micro-USB）
- SwitchBot Bot 本體（不需 Hub），建議切換為按壓模式、不要設密碼
- 能傳資料的 Micro-USB 線（純充電線不行）
- 2.4GHz Wi-Fi
- Apple Home 中樞（HomePod 或 Apple TV）

## 使用方式

1. 安裝 ESPHome **2026.11.3**（重要：2026.12 起預設 ESP-IDF 6.1.1，HAP-ESPHome 目前編不過）：
   ```bash
   pip install esphome==2026.11.3
   ```
2. 複製 `secrets.example.yaml` 為 `secrets.yaml`，填入 Wi-Fi、OTA 密碼與 Bot 的 MAC 位址（SwitchBot App → Bot → 裝置資訊 → BLE 位址）。
3. 把 `switchbot-homekit.yaml` 裡的 `setup_code` 改成自己的一組（格式 `XXX-XX-XXX`）。
4. 燒錄：
   ```bash
   esphome run switchbot-homekit.yaml
   ```
5. 在 Apple「家庭」App 加入配件，輸入 setup_code。會出現「未認證配件」警告，選繼續加入即可（DIY 橋的正常現象）。

## 注意事項

- Bot 沒有狀態回饋，HomeKit 顯示的開關狀態是假設值；手動按牆壁開關後狀態可能與實際不一致。按壓模式下影響不大。
- 經典 ESP32 的 IRAM 比較緊（本設定約 82%），建議這塊板子專心做 Bot，不要再疊加其他藍牙解碼工作。
- 若用途是「按一下開、再按一下關」的電器，把設定檔中 `turn_off_action` 也改成按壓指令即可。
- 編譯驗證：ESPHome 2026.11.3，RAM 56.3%、Flash 72.0%（2026-12-23）。

## 授權

本 repo 僅包含 ESPHome 設定檔。ESPHome 與 HAP-ESPHome 為各自的開源專案，SwitchBot BLE 指令來自官方公開文件。
