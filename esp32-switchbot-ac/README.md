# ESP32 組合版：SwitchBot Bot + Panasonic 冷氣恆溫器

一塊經典 ESP32-WROOM-32 同時掛兩個 HomeKit 配件，不需要 Hub、不需要 Home Assistant：

- **SwitchBot Bot**：按壓模式瞬時開關（BLE 指令 `57 01 00`）
- **Panasonic 冷氣**：紅外線控制，家庭 App 裡以**恆溫器**出現（模式、目標溫度）

## 為什麼有 hap-components/ 資料夾

[HAP-ESPHome](https://github.com/rednblkx/HAP-ESPHome) 其實有寫恆溫器（climate）程式碼，
但沒寫進文件、也沒人用過，跟目前的 ESPHome 版本對不上，直接用會編譯失敗。
本資料夾 vendored 一份修好的本機版，修正兩處：

1. `homekit/climate.hpp`：拿掉呼叫已移除函式
   `get_supports_current_humidity()` / `get_supports_target_humidity()` 的濕度判斷
   （Panasonic 冷氣沒有濕度感測，不影響功能）。
2. `homekit/__init__.py`：補上漏定義的 `ClimateEntity` 宣告。
3. `homekit/climate.hpp` 實機配對修正（2026-12-26，配對失敗 kCountErr）：
   目前/目標溫度為 NaN（無感測器）時給預設值 25/26°C；配件名稱與序號改用
   `strdup`（原版指標指向暫時字串）；補上狀態回呼註冊；濕度特性加空指標檢查。

設定檔用 `external_components: type: local` 指到這份本機版。
上游若修好這兩個 bug，可改回 `github://rednblkx/HAP-ESPHome@main` 並刪掉此資料夾。
各元件的 LICENSE 保留在原位置。

## 硬體

- ESP32-WROOM-32 經典 DevKit（30-pin，Micro-USB 資料線）
- SwitchBot Bot 本體（不需 Hub；按壓模式、不要設密碼）
- 紅外線發射：940nm IR LED + 電晶體（如 2N2222）+ 電阻，接 **GPIO27**
- 紅外線接收：VS1838B 模組，接 **GPIO14**（接收實體遙控器訊號同步狀態）
- 2.4GHz Wi-Fi、HomePod 或 Apple TV 當 HomeKit 中樞
- 板子要同時在 Bot 藍牙範圍內、且紅外線能打到冷氣

## 使用方式

1. 用 **ESPHome 2026.11.3** 編譯（`pip install esphome==2026.11.3`；
   2026.12 的 ESP-IDF 6.1.1 目前編不過 HAP-ESPHome）。
2. 在同資料夾建 `secrets.yaml`（不要 commit）：
   `wifi_ssid`、`wifi_password`、`ota_password`、`switchbot_bot_mac`。
3. 把 yaml 裡 `setup_code` 改成自己的一組（只改本機那份，不要推回公開 repo）。
4. `esphome run switchbot-ac-homekit.yaml` 燒錄。
5. 家庭 App 加入配件，輸入 setup_code；應該出現 Bot 開關和冷氣恆溫器。

## AHT20 溫濕度（2026-12-26 加入，待實機）
I2C SDA=GPIO21、SCL=GPIO22、VCC=3.3V。讀數寫進恆溫器目前溫度/濕度，
HomeKit 顯示真實室溫。紅外線發射 3W 模組吃獨立 5V（500-700mA），勿從板子 5V 腳取電，共地即可。

## 狀態與限制

- 2026-12-25 編譯驗證通過：RAM 57.3%、Flash 74.1%、IRAM 84.0%。
- 恆溫器程式碼是上游 alpha 品質，**尚未實機驗證**配對與操作。
- 「目前溫度」沒有感測器來源，家庭 App 可能顯示異常數值；
  之後可加 DHT22 / BME280 溫濕度感測器餵給 climate。
- Bot 開關狀態是假設值，實體牆壁開關被手動切換時會不同步（Bot 本身無狀態回報）。
