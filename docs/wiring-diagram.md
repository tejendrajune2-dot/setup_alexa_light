# Wiring Diagram — ESP8266 Smart Light Switch

## Low-Voltage Side (Safe to handle, breadboard)

```
                    ┌─────────────────┐
                    │   ESP8266       │
                    │   NodeMCU v3    │
                    │                 │
    5V USB Power ──►│ Vin             │
                    │                 │         ┌──────────────────┐
              GND──►│ GND         GND │────────►│ GND   Relay      │
                    │                 │         │       Module     │
                    │ D1 (GPIO5)   D1 │────────►│ IN               │
                    │                 │         │       5V Relay   │
              GND──►│ GND         Vin │────────►│ VCC              │
                    │                 │         │                  │
                    │ D3 (FLASH)      │         │ COM  NO  NC      │
                    │  = Reset WiFi   │         └──┬───┬───┘       │
                    └─────────────────┘            │   │
                                                   │   │
                              ┌────────────────────┘   │
                              │                        │
                         Live IN                  Live OUT
                      (from switch)            (to both lights)
```

## High-Voltage Side (230V AC — TURN OFF CIRCUIT BREAKER FIRST)

```
  Circuit Board
       │
       │ Live (red/brown wire)
       ▼
  ┌─────────┐
  │  House  │ ← Keep this always ON
  │ Switch  │
  └────┬────┘
       │ Live wire (after switch)
       ▼
  ┌─────────┐
  │  Relay  │  COM terminal
  │  COM────┤◄─── Live wire from switch
  │  NO ────┤────► Live wire to both lights
  └─────────┘

  Neutral wire ─────────────────────────────────► Both lights (no relay needed)

  Both lights are wired in PARALLEL between Live (relay NO) and Neutral.
```

## Pin Reference

| ESP8266 Pin | Label | GPIO | Connected To |
|-------------|-------|------|-------------|
| Vin | 5V power | — | Relay VCC |
| GND | Ground | — | Relay GND |
| D1 | Data pin | GPIO5 | Relay IN |
| D3 | FLASH button | GPIO0 | WiFi reset (built-in button) |

## Relay Terminal Reference

| Terminal | Name | Function |
|----------|------|---------|
| VCC | Power | 5V from ESP8266 Vin |
| GND | Ground | Common ground |
| IN | Signal | GPIO5 (D1) from ESP8266 |
| COM | Common | Live wire from house switch |
| NO | Normally Open | Live wire to lights (circuit OPEN = lights OFF) |
| NC | Normally Closed | Not used |

## Safety Notes

- The relay optoisolator keeps ESP8266 (3.3V logic) isolated from 230V AC
- Use WAGO lever-nut connectors (or chocolate block connectors) for 230V splices
- Never touch COM/NO/NC terminals while mains power is ON
- Mount ESP8266 + relay in a plastic (non-conductive) project box
- Power the ESP8266 from a 5V USB adapter plugged into a wall socket
