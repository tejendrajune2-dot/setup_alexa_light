/*
 * Alexa-Controlled Hall Light Switch
 * Hardware: ESP8266 NodeMCU v3 + 5V Relay Module
 * Cloud: Sinric Pro (free tier)
 * WiFi: Configured via phone portal (no hardcoded credentials)
 *
 * WIRING:
 *   ESP8266 Vin  → Relay VCC
 *   ESP8266 GND  → Relay GND
 *   ESP8266 D1   → Relay IN  (GPIO5)
 *
 * FIRST RUN:
 *   1. Power the board
 *   2. Connect phone to WiFi hotspot "ESP8266-SmartLight"
 *   3. Enter your home WiFi name + password in the portal
 *   4. Device saves credentials and connects automatically next time
 *
 * TO RESET WIFI:
 *   Hold the FLASH button (D3/GPIO0) for 5 seconds while powered on
 *   OR hold it while plugging in power — either works
 *   The setup hotspot will reappear
 */

#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <WebSocketsClient.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

// ==== FILL THESE IN FROM SINRIC PRO DASHBOARD (sinric.pro) ====
#define APP_KEY    "your-app-key-here"
#define APP_SECRET "your-app-secret-here"
#define SWITCH_ID  "your-device-id-here"
// ==============================================================

#define RELAY_PIN D1       // GPIO5 — relay IN pin
#define RESET_PIN D3       // GPIO0 — built-in FLASH button on NodeMCU

// Called by Sinric Pro when Alexa sends ON/OFF command
bool onPowerState(const String &deviceId, bool &state) {
  digitalWrite(RELAY_PIN, state ? HIGH : LOW);
  Serial.printf("[SinricPro] Light turned %s\r\n", state ? "ON" : "OFF");
  return true;
}

// Check if FLASH button held for 5 seconds → reset saved WiFi
void checkResetButton() {
  if (digitalRead(RESET_PIN) == LOW) {
    Serial.println("[WiFi] FLASH held — keep holding 5s to reset WiFi...");
    unsigned long pressStart = millis();
    while (digitalRead(RESET_PIN) == LOW) {
      delay(10);
      if (millis() - pressStart > 5000) {
        Serial.println("[WiFi] Resetting saved WiFi credentials...");
        WiFiManager wm;
        wm.resetSettings();
        delay(1000);
        ESP.restart();
      }
    }
    Serial.println("[WiFi] Button released — reset cancelled.");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n[Boot] Starting ESP8266 Smart Light...");

  // Relay: default OFF on startup
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // Reset button (D3 = GPIO0 = built-in FLASH button on NodeMCU)
  pinMode(RESET_PIN, INPUT_PULLUP);

  // Allow reset by holding FLASH button during boot as well
  checkResetButton();

  // WiFiManager: creates "ESP8266-SmartLight" hotspot if no WiFi credentials saved
  WiFiManager wm;
  wm.setConfigPortalTimeout(180);  // Portal open 3 min; if no input, restarts and retries saved WiFi

  Serial.println("[WiFi] Connecting...");
  bool connected = wm.autoConnect("ESP8266-SmartLight");

  if (!connected) {
    Serial.println("[WiFi] Failed to connect. Restarting in 3 seconds...");
    delay(3000);
    ESP.restart();
  }

  Serial.print("[WiFi] Connected! IP address: ");
  Serial.println(WiFi.localIP());

  // Register device with Sinric Pro and set callback
  SinricProSwitch &mySwitch = SinricPro[SWITCH_ID];
  mySwitch.onPowerState(onPowerState);

  SinricPro.begin(APP_KEY, APP_SECRET);
  Serial.println("[Sinric] Connected to Sinric Pro cloud");
  Serial.println("[Ready] Say: Alexa, switch on Hall Lights");
}

void loop() {
  checkResetButton();
  SinricPro.handle();
}
