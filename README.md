# Arduino HC-SR04 parking aid course project

Author: Maksym Chonka, group IP-41. Report and defense materials are in Ukrainian.

## Files
- `sketch.ino` — final Arduino Uno R3 firmware.
- `diagram.json` — Wokwi wiring.
- `libraries.txt` — pinned library versions.
- `circuit.png`, `circuit.svg`, and `flowchart.png` — schematic and algorithm.
- `Курсова робота — Чонка Максим Андрійович — ІП-41.docx/.pdf` — report.
- `Презентація до захисту — Чонка Максим.pptx/.pdf` — defense slides.
- `Курсова_матеріали_Чонка_Максим_ІП-41.zip` — complete project package.
- `wokwi-05cm.jpg`, `wokwi-10cm.jpg`, `wokwi-11cm.jpg`, `wokwi-50cm.jpg` — genuine Wokwi screenshots; `wokwi-tests.md` — verification note.

## Pins
HC-SR04 TRIG/ECHO: D7/D8; DHT22 DATA: D4; LED: D5 through 220 Ω; buzzer: D6; OLED SSD1306 I2C: SDA A4, SCL A5, address 0x3C. For a bare DHT22, provide a 4.7–10 kΩ DATA pull-up; a breakout may already include it.

## Libraries
The firmware uses HCSR04 2.0.0, DHT sensor library 1.4.7, Adafruit GFX Library 1.12.6, Adafruit SSD1306 2.5.17, Adafruit Unified Sensor 1.1.15, and Arduino core `Wire.h`. Versions are pinned in `libraries.txt`.

## Verification and limits
The final firmware was compiled and run in Wokwi; see `wokwi-tests.md` for measured virtual results. The four genuine screenshots at the repository root and in the report are captures from an earlier Wokwi run and are labelled accordingly. The public Wokwi project URL is a previously published version; anonymous-editor changes were not saved remotely. No physical assembly or real-world measurement was performed. The nominal inclusive alarm threshold is exactly `distanceCm <= 10.0`; the simulation-only coefficient is documented in the report and must be recalibrated for a physical sensor.
