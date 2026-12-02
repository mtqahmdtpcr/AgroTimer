# AgroTimer — Intelligent Plant Monitoring and Automated Irrigation System

An LPC2148-based irrigation controller. It reads soil moisture and
temperature, waters the plant on its own when the soil is dry, and lets
you change the settings from a keypad and LCD. A separate emergency
switch stops the pump at once.

Mini Project — Vector India. Project 41040 on the Vector portal.

## What it does

- Reads soil moisture (analog sensor) and temperature (LM35) through
  the LPC2148 ADC.
- **AUTO mode:** at the set times (06:00 and 18:00), it starts the pump
  if the soil is drier than 35%, and stops it when the soil reaches 60%
  or when the maximum run time (120 seconds) is over.
- **MANUAL mode:** the manual switch runs the pump. The run-time limit
  and the emergency stop still work in manual mode.
- **Emergency stop:** SW4 stops the pump at once and latches the
  emergency state. Release SW4, then press D and # to acknowledge.
  The pump never restarts by itself after an emergency.
- **Settings menu:** press SW3 to open it. You can set the RTC
  date/time, the dry/target moisture limits, the watering times, and
  the maximum pump run time — all from the 4x4 keypad and the 16x2 LCD.
- **Display and logs:** the LCD shows soil %, temperature, mode and
  pump state, refreshed every 5 seconds. UART0 (9600 baud, 8N1) sends
  timestamped logs of readings, pump events, settings changes and
  alerts to a PC terminal.
- **Safety first:** the pump is forced OFF at power-up. The settings
  live in RAM, so they are lost on reset.

## Hardware

LPC2148 development board, analog soil moisture sensor, LM35, DC pump
with a rated MOSFET/relay driver, 4x4 keypad, 16x2 LCD, mode/manual/
config/emergency switches, 32.768 kHz RTC crystal, UART0 to a PC
terminal. The pump needs its own supply and flyback protection — never
drive the pump directly from a GPIO pin.

Full pin list: see [CIRCUIT.md](CIRCUIT.md).

## Demo settings

| Setting | Value |
|---|---|
| Dry threshold (pump ON) | 35% soil moisture |
| Stop target (pump OFF) | 60% soil moisture |
| Watering times | 06:00 and 18:00 |
| Maximum pump run | 120 seconds |
| Sampling / LCD refresh | every 5 seconds |
| UART0 | 9600 baud, 8N1 |

Soil calibration for this sensor and soil: 35% = ADC 705,
60% = ADC 530. Moisture is clamped to 10–100%.

## How to build

1. Open `AGROTIMER.uvproj` in Keil uVision 5.29 (Arm Compiler 5.06,
   target LPC2148).
2. Build. It builds with **0 errors, 0 warnings**.
3. Flash it to the board and open a serial terminal at 9600 baud
   to see the logs.

## Two switches in `src/shared_vars.h`

- `PROTEUS_MODE` — `0` = real hardware with LPC2148 (this is how the
  project ships), `1` = Proteus simulation with LPC2129. It changes
  the PINSEL-toggle reads and the RTC prescaler branch.
- `DEBUG_MODE` — `0` = off (this is how the project ships),
  `1` = EINT3 on P0.20 steps the RTC forward 1 minute per press,
  for testing schedules without waiting.

## Code map

All source files are in `src/` — 29 files from the final verified
build (AGROTIMER-44513bdd, 0 errors, 0 warnings, hardware mode by
default). Every line has a short comment in simple English on its
right side. Pin and register constants live in the `*_defines.h`
files, and there is one pump-pin name, `PUMP_PIN`, everywhere.

| File | What it does |
|---|---|
| `main.c` | Starts everything up, runs the main loop |
| `gpio.c/.h` | Pump pin, mode and manual switches |
| `adc.c/.h` | Soil moisture and LM35 temperature readings |
| `rtc.c/.h` | Real-time clock, date and time |
| `timer.c/.h` | Hardware delays and the pump run-time stopwatch |
| `interrupt.c/.h` | EINT1 (settings) and EINT2 (emergency) setup |
| `irrigation.c/.h` | AUTO/MANUAL pump logic, schedules, alarms |
| `menu.c/.h` | Settings menu on the LCD and keypad |
| `keypad.c/.h` | 4x4 keypad scanning |
| `lcd.c/.h` | 16x2 LCD driver |
| `uart.c/.h` | UART0 logs to the PC |
| `clock.h`, `shared_vars.h`, `type.h` | Shared clock, mode switches, types |
| `*_defines.h` | Pin and register constants, one header per driver |

`docs/agrotimer-code-flow.pdf` is a 10-slide walkthrough of how the
code flows — startup, main loop, sensors, pump control, emergency
path, settings menu and schedules.

## Keypad

0–9: numbers. 1: RTC, 2: moisture limits, 3: schedule, 4: max run
time. `#`: confirm. `*`: clear/cancel. `D`: exit menu, and with `#`
it acknowledges an emergency stop.

## Still to add before submission

- Photos of the hardware setup and the LCD
- A short video of the demo (manual + automatic + emergency stop)
- A UART log capture from a real run
- A circuit diagram image (the pin table in CIRCUIT.md is the source)
