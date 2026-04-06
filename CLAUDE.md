# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

ESP8266 NodeMCU v3 smart light switch controlled via Amazon Alexa. Two 230V AC panel lights (India) wired in parallel are switched by a 5V relay module. Alexa integration uses Sinric Pro (free cloud). WiFi credentials are configured via a phone captive portal (WiFiManager) — never hardcoded.

## Uploading Firmware

This is an Arduino sketch — there is no build command. Compilation and upload are done through Arduino IDE:

1. Open `firmware/smart_light/smart_light.ino` in Arduino IDE
2. Tools → Board → ESP8266 Boards → **NodeMCU 1.0 (ESP-12E Module)**
3. Tools → Port → select the COM port for the NodeMCU
4. Tools → Upload Speed → 115200
5. Click Upload

Serial output is viewable at Tools → Serial Monitor (baud: 115200).

## Required Arduino Libraries

Install via Tools → Library Manager:

| Library | Author |
|---------|--------|
| SinricPro | Boris Jaeger |
| ArduinoJson | Benoit Blanchon |
| WebSockets | Markus Sattler |
| WiFiManager | tzapu |

Board support: ESP8266 Community package via `http://arduino.esp8266.com/stable/package_esp8266com_index.json`

## Architecture

The firmware has three responsibilities:

1. **WiFi provisioning** (`WiFiManager`) — On first boot with no saved credentials, the ESP8266 broadcasts a hotspot (`ESP8266-SmartLight`). The user connects via phone and enters home WiFi details through a captive portal. Credentials are saved to flash. Holding D3/GPIO0 (FLASH button) for 5 seconds clears saved credentials and re-opens the portal.

2. **Alexa integration** (`SinricPro`) — The device registers as a Switch on the Sinric Pro cloud. The `onPowerState` callback fires when Alexa sends an ON/OFF command via the SinricPro Alexa skill. `SinricPro.handle()` must be called every loop iteration to maintain the WebSocket connection.

3. **Relay control** — D1/GPIO5 drives the relay IN pin. HIGH = relay closed = lights ON. The relay defaults LOW (lights OFF) on boot.

## Credentials

Three values must be set at the top of `smart_light.ino` from the Sinric Pro dashboard (sinric.pro → Credentials and Devices):

```cpp
#define APP_KEY    "..."   // from Credentials page
#define APP_SECRET "..."   // from Credentials page
#define SWITCH_ID  "..."   // from Devices page → Hall Lights
```

Do not commit real credentials to version control.

## Hardware Reference

See `docs/wiring-diagram.md` for full ASCII wiring. Key connections:

- ESP8266 Vin → Relay VCC
- ESP8266 GND → Relay GND
- ESP8266 D1 (GPIO5) → Relay IN
- Relay COM → Live wire from house switch (always ON)
- Relay NO → Live wire to both lights
