# AgroTimer — Circuit and connections

Source: the project abstract, Section 5 (Hardware Connections).
Check that each pin is free and reachable on your trainer board
before wiring.

| Interface | LPC2148 pin | Purpose |
|---|---|---|
| Soil moisture sensor (analog) | P0.28 / AD0.1 | ADC input |
| LM35 temperature sensor | P0.29 / AD0.2 | ADC input |
| Pump driver | P0.4 | Digital output |
| Mode switch | P0.18 | GPIO input (momentary push button, active low) |
| Manual switch | P0.19 | GPIO input |
| SW3 — Configuration | P0.3 / EINT1 | Falling-edge interrupt |
| SW4 — Emergency stop | P0.7 / EINT2 | Falling-edge interrupt |
| Keypad rows | P1.16–P1.19 | GPIO outputs |
| Keypad columns | P1.20–P1.23 | GPIO inputs |
| UART0 TX / RX | P0.0 / P0.1 | PC serial terminal |
| LCD D0–D7 | P0.8–P0.15 | 8-bit data |
| LCD RS / EN | P0.16 / P0.17 | Control outputs |
| LCD RW | GND | Write-only |

## Notes

- **Pump:** use a rated MOSFET/relay driver, a separate pump supply
  and flyback protection. Never drive the pump directly from GPIO.
  The code forces the pump OFF at power-up, before the driver is
  enabled.
- **Interrupts:** EINT1 (settings) and EINT2 (emergency) are both
  falling-edge. EINT2 has the higher VIC priority and is handled as
  FIQ, so it stops the pump even while other code is running.
- **ADC:** inputs must stay within the reference range. PINSEL1 is
  `0x05000000` after ADC init (P0.28 + P0.29 both ADC). Note P0.4 is
  also AD0.6 — keep its PINSEL bits as GPIO.
- **LCD:** 8-bit mode, LCD first in the init order so it can show
  debugging output while the rest starts up.
- **RTC:** 32.768 kHz crystal. Settings are kept in RAM and are lost
  on reset; there is no EEPROM in this version.
