# Alexa-Controlled Hall Light Switch

Control 230V AC panel lights with your voice using an ESP8266 NodeMCU and Amazon Alexa. No custom Alexa hardware needed — uses the free Sinric Pro cloud service.

---

## How It Works

- The house wall switch is kept **always ON**
- A 5V relay (controlled by ESP8266) replaces the switching function
- Saying **"Alexa, turn on Hall Lights"** triggers Alexa → Sinric Pro cloud → ESP8266 → relay → lights ON

---

## Hardware Required

| Component | Qty |
|-----------|-----|
| ESP8266 NodeMCU v3 | 1 |
| 5V Single Channel Relay Module | 1 |
| Mini Breadboard | 1 |
| Jumper Wires (Male-to-Male) | 3 |
| Micro USB cable (data, not charge-only) | 1 |
| 5V USB wall adapter | 1 |

---

## Wiring

See [docs/wiring-diagram.md](docs/wiring-diagram.md) for full ASCII wiring diagram.

**Low-voltage connections (breadboard):**

| ESP8266 Pin | Relay Pin |
|-------------|-----------|
| Vin | VCC |
| GND | GND |
| D1 (GPIO5) | IN |

**High-voltage (230V AC) — turn off circuit breaker first:**

- Relay **COM** → Live wire from house switch
- Relay **NO** → Live wire to both lights
- Neutral wire → both lights directly (no relay)

---

## Software Setup

### 1. Install Arduino IDE
Download from **arduino.cc/en/software** → Windows installer → install and open.

### 2. Add ESP8266 Board Support
- File → Preferences → Additional Boards Manager URLs → add:
  ```
  http://arduino.esp8266.com/stable/package_esp8266com_index.json
  ```
- Tools → Boards Manager → search `esp8266` → install **esp8266 by ESP8266 Community**

### 3. Install Libraries
Tools → Library Manager → search and install each:

| Library | Author |
|---------|--------|
| SinricPro | Boris Jaeger |
| ArduinoJson | Benoit Blanchon |
| WebSockets | Markus Sattler |
| WiFiManager | tzapu |

### 4. Create Sinric Pro Account
- Sign up at **sinric.pro**
- Go to **Devices** → Add Device → Name: `Hall Lights`, Type: `Switch` → Save
- Go to **Credentials** → copy **App Key** and **App Secret**
- Go back to **Devices** → click Hall Lights → copy **Device ID**

### 5. Add Your Credentials
Open `firmware/smart_light/smart_light.ino` and fill in:

```cpp
#define APP_KEY    "your-app-key-here"
#define APP_SECRET "your-app-secret-here"
#define SWITCH_ID  "your-device-id-here"
```

### 6. Upload Firmware
- Plug NodeMCU into PC via Micro USB
- Tools → Board → ESP8266 Boards → **NodeMCU 1.0 (ESP-12E Module)**
- Tools → Port → select the COM port for NodeMCU
- Click Upload

> **Windows driver note:** If the NodeMCU doesn't appear under Ports in Device Manager, install the CP2102 driver from **silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers**

---

## First Boot — WiFi Setup

1. Power on the NodeMCU
2. On your phone, connect to WiFi hotspot: **`ESP8266-SmartLight`**
3. A portal page opens — enter your home WiFi name and password
4. Click Save — the board restarts and connects to your WiFi automatically

Open Serial Monitor (Tools → Serial Monitor, baud: 115200) to confirm:
```
[WiFi] Connected! IP address: 192.168.x.x
[Sinric] Connected to Sinric Pro cloud
[Ready] Say: Alexa, switch on Hall Lights
```

---

## Link to Alexa

1. Open the **Amazon Alexa app** on your phone
2. More → Skills & Games → search **Sinric Pro** → Enable
3. Log in with your Sinric Pro account → Authorize
4. Alexa will discover **Hall Lights** automatically

---

## Usage

| Voice Command | Result |
|---------------|--------|
| "Alexa, turn on Hall Lights" | Lights ON |
| "Alexa, turn off Hall Lights" | Lights OFF |

---

## Reset WiFi Credentials

Hold the **FLASH button** on the NodeMCU for **5 seconds** while it is running. The board will clear saved WiFi and reopen the `ESP8266-SmartLight` hotspot for reconfiguration.

---

## Safety Notes

- **Turn off the circuit breaker** before touching any 230V AC wiring
- Never touch relay COM/NO/NC terminals while mains power is ON
- Power the ESP8266 from a 5V USB adapter — do not draw power from the light circuit
- Mount components in a plastic (non-conductive) enclosure for permanent installation
