# AgroTimer — Hardware Demo
Setup notes: the soil probe was in air, not in soil, so the reading
sits at **SOIL 10%** — the dry end of the scale. The LM35 read
**28.0–33.5 °C** through the demo (room air, warmed a little while
it was held). Keypad is the external membrane 4×4; switches are the
board's active-low bank.

## 1. Normal screen — AUTO, pump off

![Normal screen: SOIL 10%, T 33.5C, AUTO, PUMP OFF](demo/01-normal-auto.jpg)

Soil is dry (10%, below the 35% dry level) but no schedule time has
come, so the pump stays off.

## 2. Emergency stop — latch, then acknowledge

![Emergency stop latched](demo/02-emergency-stop.jpg)

SW4 (EINT2) pressed: the pump is forced off and the stop latches.
Release the switch, then press **D** and **#** to acknowledge:

![Back to normal after acknowledging](demo/03-after-ack-auto.jpg)

Back on the normal screen — AUTO, pump off, soil 10%, 28.0 °C.

## 3. Config menu — RTC

![Config menu](demo/04-config-menu.jpg)

SW3 (EINT1) opens the menu: `1.RTC 2.SOIL / 3.SCHED 4.TIME`.

![RTC set to 16:35, 02/12/2026](demo/05-rtc-set.jpg)

RTC set to **16:35, 02/12/2026** (`#` confirms).

![Success screen](demo/06-success.jpg)

## 4. Moisture limits

![Soil settings menu](demo/07-soil-menu.jpg)

![Dry moisture 35%](demo/08-dry-35.jpg)

![Target moisture 60%](demo/09-target-60.jpg)

Dry level **35%** and target **60%** confirmed — the same as the
defaults, re-entered through the keypad.

## 5. Schedules

![Schedule menu](demo/10-schedule-menu.jpg)

![Schedule 2 set to 16:03](demo/11-schedule2-1603.jpg)

Schedule 2 set to **16:03**.

(Schedule 1 stays at the default 06:00).

## 6. Max pump runtime

![Max pump runtime 120s](demo/12-max-runtime-120s.jpg)

Max run confirmed at **120 s**.

## 7. Manual mode — pump on, then off

![Manual mode, pump ON](demo/13-manual-pump-on.jpg)

MODE button → MANUAL, then the manual switch → pump **ON**
(soil 10%, 32.5 °C).

![Manual mode, pump OFF](demo/14-manual-pump-off.jpg)

Manual switch again → pump **OFF** (30.6 °C).

![Back to AUTO](demo/15-back-to-auto.jpg)

MODE button → back to **AUTO**, pump off (29.9 °C).

## 8. Hardware

![Active-low switch bank on the trainer board](demo/16-switch-banks.jpg)

![External membrane 4x4 keypad](demo/17-keypad.jpg)

![LM35 temperature sensor](demo/18-lm35-sensor.jpg)

![FC-28 soil moisture module, powered](demo/19-soil-module.jpg)

![Soil probe](demo/20-soil-probe.jpg)
## Full demo run — morning + evening schedules

[uart_demo_log_full.txt](uart_demo_log_full.txt) is a log:
the complete run-through — config, morning schedule at 06:00 firing
with the pump on, moisture crossing 60% in 17 s, RTC set forward to
the evening, evening schedule at 18:00 firing, moisture crossing 60%
in 18 s, then manual pump + emergency stop, with the demo plan written at the
top of the file.
