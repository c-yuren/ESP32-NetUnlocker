# ESP32-NetUnlocker

[English](#english) | [繁體中文](#繁體中文)

---

<h2 id="english">English</h2>

A lightweight captive portal and DNS proxy implementation for ESP32 utilizing NAPT (Network Address and Port Translation). Designed to intercept DNS requests, enforce a captive portal, and proxy traffic to bypass network restrictions (specifically designed to bypass screen time network restrictions).

### Requirements
- ESP32 Development Board
- Arduino IDE

### Quick Start
1. Open `wifi_esp32.ino` in the Arduino IDE.
2. Update the target upstream Wi-Fi credentials:
   ```cpp
   const char *sta_ssid = "YOUR_WIFI_SSID";
   const char *sta_pass = "YOUR_WIFI_PASSWORD";
   ```
3. **(Optional)** Add your own desired websites to the captive portal by modifying the `bypassHTML` string in `wifi_esp32.ino`.
4. Upload the code to your ESP32.
5. Connect your client device to the `Bypass_Portal` Wi-Fi network.
6. The captive portal will appear automatically. Wait 2 seconds for the network to unlock.

### Disclaimer
This project is provided for educational and research purposes only. Ensure you have proper authorization before deploying or testing on any network.

### License
[MIT](LICENSE)

---

<h2 id="繁體中文">繁體中文</h2>

一個基於 ESP32 的輕量級 Captive Portal (強制引導入口) 與 DNS 代理伺服器實作。本專案利用 NAPT (網路位址與通訊埠轉換) 技術，攔截 DNS 請求並強制顯示入口網頁，隨後作為代理伺服器轉發流量以繞過特定網路限制（具體用途為繞過螢幕使用時間的聯網限制）。

### 需求
- ESP32 開發板
- Arduino IDE

### 快速開始
1. 在 Arduino IDE 中打開 `wifi_esp32.ino`。
2. 修改程式碼中的上游 Wi-Fi 帳號密碼：
   ```cpp
   const char *sta_ssid = "YOUR_WIFI_SSID";
   const char *sta_pass = "YOUR_WIFI_PASSWORD";
   ```
3. **(自訂網站)** 如果你想在強制引導網頁上新增其他的網站，可以在 `wifi_esp32.ino` 中修改 `bypassHTML` 變數。
4. 將程式碼編譯並上傳至 ESP32。
5. 使用手機或電腦連線至名為 `Bypass_Portal` 的 Wi-Fi 網路。
6. Captive Portal 網頁將自動彈出，等待 2 秒鐘後網路即會解鎖。

### 免責聲明
本專案僅供教育與學術研究用途。在任何網路上部署或測試前，請確保您已獲得適當的授權。

### 授權條款
[MIT](LICENSE)
