# ESP32 WiFi Rotator (Safe Edition)

ESP32 sketch that creates **one WiFi Access Point at a time** and **rotates its SSID** through a predefined list of funny/crazy names.  
⚠️ This version is **safe** — it does **not spam multiple SSIDs simultaneously**. Instead, it just disconnects and re-hosts a single AP with a new name at an interval.

---

## ✨ Features
- Runs on ESP32 boards with Arduino IDE or PlatformIO.
- Rotates through 100+ SSID names (English + Vietnamese + memes).
- Random or sequential switching.
- Configurable interval between name changes.
- Auto-truncates SSID > 32 chars (WiFi standard limit).
- Simple, single `.ino` file.

---

## 📦 Installation
1. Clone this repo or copy the `.ino` file into Arduino IDE:
   ```bash
   git clone https://github.com/YOUR-USERNAME/esp32-wifi-rotator.git
