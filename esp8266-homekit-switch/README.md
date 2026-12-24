# NodeMCU HomeKit 開關測試

用 ESP8266 NodeMCU 直接扮 HomeKit 配件（不需橋接器），先驗證配對與控制是否順暢。
HomeKit 裡的開關控制板載 LED（D4 / GPIO2，低電位亮）。

使用函式庫：[Arduino-HomeKit-ESP8266](https://github.com/Mixiaoxiao/Arduino-HomeKit-ESP8266)（Mixiaoxiao）

## 燒錄前準備

1. Arduino IDE 安裝 ESP8266 開發板支援（Boards Manager 搜尋 esp8266）。
2. Library Manager 搜尋並安裝 **HomeKit-ESP8266**（作者 Mixiaoxiao）。
3. 打開 `NodeMCU_HomeKit.ino`，把 `ssid` / `wifiPassword` 改成家裡 2.4GHz Wi-Fi。
4. 配對碼在程式裡是 `482-63-917`，可自行更換（格式 XXX-XX-XXX）。

## Arduino IDE 設定（重要）

- Board: **NodeMCU 1.0 (ESP-12E Module)**
- CPU Frequency: **160 MHz**（必須，否則配對時 iPhone 會逾時斷線）
- Flash Size: 4MB (FS:2MB OTA:~1019KB) 或依板子實際容量
- Upload Speed: 115200（不穩再降）

## 配對步驟

1. 燒錄後打開 Serial Monitor（115200），等它印出 IP 位址。
2. 開機後約需 9 秒預運算，之後「家庭」App → 加入配件 → 更多選項，應能看到 NodeMCU Switch。
3. 輸入配對碼 `482-63-917`，配對過程約 14 秒，耐心等（會出現未認證配件警告，選繼續）。
4. 成功後在家庭 App 開關，板載 LED 應跟著亮滅，Serial Monitor 會印 ON/OFF。

## 注意事項

- 配對資料存在 EEPROM；若想重置配對，需清除 EEPROM 或換配對碼並在家庭 App 移除配件後重新加入。
- 此函式庫幾乎停更（最後更新 2024 年），且沒有 OTA，改程式需插線重燒。
- 記憶體很緊：配對後剩餘 heap 約 41KB，之後疊加紅外線等功能需實測穩定性。
- Wi-Fi 斷線時程式不會自動重連（範例簡化版），重開機即可。
