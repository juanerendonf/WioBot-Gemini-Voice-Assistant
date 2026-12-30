# WioBot — Gemini Voice Assistant for Seeed Wio Terminal

An autonomous, standalone voice-interacting robot companion built on the **Seeed Wio Terminal** (SAMD51 + RTL8720DN) that connects directly to the **Google Gemini API** (`gemini-3.5-flash-lite`) over TLS without requiring an external computer, Python bridge, or relay server.

---

## Live Preview & Facial Animations

| Idle / Happy State (`HAPPY`) | Listening State (`LISTENING`) |
| :---: | :---: |
| ![WioBot Happy Idle](assets/wiobot-idle-happy.gif) | ![WioBot Listening](assets/wiobot-listening.gif) |
| Cyan arched eyes with natural blinking, smooth gaze tracking, and **`Press A to speak`** prompt. | Green concentric eyes with outer audio rings while capturing **3.5 seconds** of voice input. |

### All Supported Expressions & Feedback
* **`HAPPY` (Cyan):** Arched smiling eyes + ascending cheerful chime.
* **`LISTENING` (Green):** Concentric eyes with outer ring + start/stop capture beeps.
* **`THINKING` (Orange):** Asymmetric eyes scanning side-to-side while waiting for Gemini's response.
* **`SURPRISED` (Yellow):** Wide circular eyes with dilated pupils + rising frequency sweep.
* **`SAD` (Blue):** Drooping slanted eyes + descending three-note melody.
* **`ANGRY` (Red):** Sharp furrowed eyes + low double buzz.
* **`ASLEEP` (Dark Grey):** Closed eyes with floating `zZ` indicator after 25 seconds of inactivity.

---

## Features
* **Direct Voice-to-Gemini Pipeline:** Captures **3.5 seconds** of 16-bit linear PCM WAV audio (**10,000 Hz** mono, 70 KB) via the onboard analog microphone (`WIO_MIC`), auto-calibrates the resting DC midpoint, encodes to Base64 in chunks, and transmits directly over HTTPS (`WiFiClientSecure` pinned with **GTS Root R1**).
* **Automatic Language Detection:** Detects the language you speak (English, Spanish, etc.) and replies in that exact same language using clean unaccented ASCII characters compatible with the TFT bitmap font.
* **Flicker-Free Facial Animations:** Uses a 1-bit `TFT_eSprite` off-screen buffer (`320x165` px, ~6.6 KB RAM) for smooth eye transitions.
* **Autonomous Idle Behavior:** Naturally blinks every 3–5.5 seconds, shifts gaze smoothly, and enters sleep mode (`zZz`) after 25 seconds of inactivity.
* **Synthesized Audio Feedback:** Plays distinct multi-tone melodies through the built-in buzzer (`WIO_BUZZER`) matching each detected emotion.

---

## Repository Structure

```text
WioBot-Gemini-Voice-Assistant/
├── assets/
│   ├── wiobot-idle-happy.gif   # Hardware demo: Happy / Idle state
│   └── wiobot-listening.gif   # Hardware demo: Listening state
├── bot/
│   └── bot.ino                 # Complete Arduino sketch for Wio Terminal
├── .gitignore
├── LICENSE
└── README.md
```

---

## Environment Setup & Library Installation

Follow these steps to prepare the Arduino IDE and install every required board package, firmware, and library used in the final build:

### 1. Arduino IDE & Board Package (`Seeed SAMD Boards`)
1. Download and install **Arduino IDE** (v1.8.19 or v2.x).
2. Open **File > Preferences** (Windows/Linux) or **Arduino IDE > Settings** (macOS).
3. In **Additional Boards Manager URLs**, add:
   ```text
   https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
   ```
4. Open **Tools > Board > Boards Manager...**, search for **`Seeed SAMD Boards`**, and install the latest version.
5. Select **Tools > Board > Seeed SAMD Boards > Seeeduino Wio Terminal**.

### 2. RTL8720DN Wi-Fi & TLS Firmware Requirement
Direct HTTPS/TLS connections to `generativelanguage.googleapis.com` require the **RTL8720DN wireless coprocessor firmware v2.1.3 or newer** (which includes `mbedTLS` root certificate support):
* If your Wio Terminal fails TLS handshakes (`No connection`), update the RTL8720DN firmware following Seeed Studio's official `ambd_flash_tool` guide before flashing the sketch:
  * **Official Guide:** [Seeed Studio Wiki — Update the Wireless Core Firmware](https://wiki.seeedstudio.com/Wio-Terminal-Network-Overview/#update-the-wireless-core-firmware)
  * **Flashing Tool Repository:** [Seeed-Studio/Seeed_Arduino_rpcUnified (`ambd_flash_tool`)](https://github.com/Seeed-Studio/Seeed_Arduino_rpcUnified)

#### Quick Upgrade Steps (`ambd_flash_tool`)
1. **Install `ambd_flash_tool`:**
   ```bash
   pip install ambd_flash_tool
   ```
2. **Erase the old wireless firmware** (with the Wio Terminal connected via USB-C):
   ```bash
   ambd_flash_tool erase
   ```
3. **Flash the latest RTL8720DN firmware:**
   ```bash
   ambd_flash_tool flash
   ```
4. **Reset the board:** Slide the Wio Terminal power switch off and back on before uploading `bot/bot.ino`.

### 3. Required Libraries & Official Repositories
Install or verify the following libraries in Arduino IDE (via Library Manager or manual `.zip` download from their official GitHub repositories):

| Library | Official Repository / Download URL | Installation Method & Purpose |
| :--- | :--- | :--- |
| **`TFT_eSPI`** | [Seeed-Studio/Seeed_Arduino_LCD](https://github.com/Seeed-Studio/Seeed_Arduino_LCD) | *Pre-installed* with `Seeed SAMD Boards`. Drives the 2.4" ILI9341 LCD (`320x240`) and provides `TFT_eSprite` (1-bit off-screen buffer) for flicker-free eye animations. |
| **`Seeed_Arduino_rpcWiFi`** | [Seeed-Studio/Seeed_Arduino_rpcWiFi](https://github.com/Seeed-Studio/Seeed_Arduino_rpcWiFi) | *Pre-installed* with `Seeed SAMD Boards` (`<rpcWiFi.h>`). Connects the SAMD51 MCU to Wi-Fi via the RTL8720DN chip. |
| **`Seeed_Arduino_rpcUnified`** | [Seeed-Studio/Seeed_Arduino_rpcUnified](https://github.com/Seeed-Studio/Seeed_Arduino_rpcUnified) | *Pre-installed* with `Seeed SAMD Boards`. Core RPC communication layer between SAMD51 and RTL8720DN. |
| **`Seeed_Arduino_mbedtls`** | [Seeed-Studio/Seeed_Arduino_mbedtls](https://github.com/Seeed-Studio/Seeed_Arduino_mbedtls) | *Pre-installed* with `Seeed SAMD Boards` (`<WiFiClientSecure.h>`). Handles TLS 1.2+ SSL sockets and `setCACert(root_ca)` verification. |
| **`ArduinoJson`** *(v6.x or v7.x)* | [bblanchon/ArduinoJson](https://github.com/bblanchon/ArduinoJson) | Install via **Arduino Library Manager** (`Sketch > Include Library > Manage Libraries...` -> search **`ArduinoJson`** by *Benoit Blanchon*). Parses the JSON response from the Gemini REST API (`candidates[0].content.parts[0].text`). |

> **Note:** No external eye-animation libraries (such as `FluxGarage_RoboEyes`) are needed. All facial expressions, smooth gaze interpolation, and blinking are rendered natively via `TFT_eSprite` to avoid macro collisions (`N`/`E`) with `mbedtls` and `ArduinoJson`.

---

## Configuration & Usage

1. **Get a Gemini API Key:**
   * Create a free API key in [Google AI Studio](https://aistudio.google.com/).
   * Ensure your project has access to **`gemini-3.5-flash-lite`**.
2. **Configure Credentials:**
   * Open `bot/bot.ino` in the Arduino IDE and fill in lines 7–9:
     ```cpp
     const char* ssid = "YOUR_WIFI_SSID";
     const char* password = "YOUR_WIFI_PASSWORD";
     const char* apiKey = "YOUR_GEMINI_API_KEY";
     ```
3. **Upload to Wio Terminal:**
   * Connect the Wio Terminal via USB-C and select its serial port under **Tools > Port**.
   * *(Tip: If the port is not detected, slide the power switch down twice quickly to enter bootloader mode—the blue LED will pulse—and select the new COM port).*
   * Click **Upload**.
4. **Interact:**
   * Wait until the cyan happy eyes appear with **`Press A to speak`**.
   * Press **Button A** (top-left button on the bezel) and speak clearly for **3.5 seconds** in any language.

---

## License
This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.
