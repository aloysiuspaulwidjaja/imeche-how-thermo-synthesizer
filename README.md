# IMechE Hands-On Workshop (HOW): Thermistor Audio Synthesizer

## Overview

Curriculum materials, hardware schematics, breadboard layouts, and Arduino firmware for a 2-day hands-on embedded systems and rapid prototyping workshop founded and taught for the IMechE Sampoerna University Student Chapter.

Across the workshop, 20 students working in 10 pairs progressed from breadboard prototyping (Day 1) to perfboard-soldered, battery-powered thermistor audio synthesizers (Day 2), achieving an 80% completion rate.

Portfolio case study: https://aloysiuspaulwidjaja.github.io/#/imeche-how

## Repository Layout

```text
.
├── docs/
│   ├── IMechE_HOW_Handout.pdf
│   └── schematic.pdf
├── firmware/
│   └── workshop_project_temperature_synthesizer.ino
├── hardware/
│   ├── kicad/
│   │   ├── workshop_schematic.kicad_pcb
│   │   ├── workshop_schematic.kicad_prl
│   │   ├── workshop_schematic.kicad_pro
│   │   └── workshop_schematic.kicad_sch
│   └── workshop_temp_synthesizer_breadboard.fzz
├── .gitignore
├── LICENSE
└── README.md
```

## Bill of Materials (BOM)

Derived from the final circuit in `hardware/kicad/workshop_schematic.kicad_sch` and `docs/IMechE_HOW_Handout.pdf`:

| Reference | Part / Specification | Qty | Role |
| :--- | :--- | :---: | :--- |
| `A1` | Arduino Nano v3.x (ATmega328P, 5 V, USB-C) | 1 | Microcontroller and tone generator |
| `TH1` | NTC Thermistor (10 kΩ nominal) | 1 | Temperature sensing element |
| `R1` | 10 kΩ Resistor | 1 | Voltage divider pull-up |
| `R2` | 1 kΩ Resistor | 1 | Audio output current-limiting / attenuation |
| `SW1` | SPST Rocker Switch | 1 | Audio enable / mute switch |
| `U1` | 3.5 mm TRS Audio Jack (`PJ324`) | 1 | Audio output connector |
| `BT1` | 9 V Battery with snap connector | 1 | Standalone power supply |

Prototyping and assembly consumables (per pair):
- Solderless breadboard and jumper wires (Day 1)
- Perfboard and solder (Day 2)
- 3.5 mm headphones or powered speaker

## Pinout

Verified against `firmware/workshop_project_temperature_synthesizer.ino` and the final milestone circuit in `hardware/kicad/workshop_schematic.kicad_sch`:

| Arduino Nano Pin | Firmware Symbol | Mode | Connection |
| :--- | :--- | :--- | :--- |
| `D4` | `audio_pin` | `OUTPUT` | Audio PWM/tone output through `R2` (1 kΩ) to `U1` (`PJ324` pins 4 & 5, `L_Switch` and `R_Switch` tied for dual-mono output) |
| `D9` | `switch_pin` | `INPUT_PULLUP` | `SW1` (SPST rocker switch) to `GND`; active `LOW` enables audio output |
| `A0` | `thermistor_pin` | Analog Input | Voltage divider midpoint (`+5V` -> `R1` 10 kΩ -> `A0` -> `TH1` -> `GND`) |
| `VIN` | — | Power Input | `BT1` positive terminal (+9 V; onboard regulator supplies 5 V) |
| `+5V` | — | Power Output | Pull-up supply for `R1` (10 kΩ) in the thermistor voltage divider |
| `GND` | — | Ground | Common return (`BT1` negative, `U1` pin 1, `SW1` return, `TH1` return) |


## Firmware and Calibration

`firmware/workshop_project_temperature_synthesizer.ino` polls `switch_pin` (`D9`) every 50 ms. When pulled `LOW` (`SW1` closed), it samples the thermistor voltage divider on `A0`, streams the raw 10-bit ADC reading over serial at 9600 baud (`Raw Sensor Value: <adc>`), and generates a square wave via `tone()` on `D4`:

- `max_therm = 540` maps to `min_audio = 200` Hz (cooler / ambient baseline)
- `min_therm = 430` maps to `max_audio = 1500` Hz (warmer / pinched sensor)
- Output frequency is bounded with `constrain(pitch_value, min_audio, max_audio)`.

Because NTC thermistor resistance decreases as temperature rises, pinching the sensor lowers the ADC reading on `A0` and raises the output pitch. Adjust `min_therm` and `max_therm` using the Serial Monitor readings for your specific thermistor and ambient temperature.

## Build and Upload Instructions

### Arduino IDE

Arduino IDE requires sketch files to reside inside a folder sharing the same base name as the `.ino` file (`workshop_project_temperature_synthesizer/`). Opening `firmware/workshop_project_temperature_synthesizer.ino` directly in Arduino IDE will prompt to create the matching sketch folder, or you can copy it into a folder named `workshop_project_temperature_synthesizer/` before compiling.

1. Open the sketch in Arduino IDE.
2. Select **Tools -> Board -> Arduino AVR Boards -> Arduino Nano**.
3. Select **Tools -> Processor -> ATmega328P** (or **ATmega328P (Old Bootloader)** for clone boards).
4. Select the board's serial port under **Tools -> Port**.
5. Click **Upload**.

### Arduino CLI

Copy the sketch into a matching directory name and compile/upload:

```bash
mkdir -p /tmp/workshop_project_temperature_synthesizer
cp firmware/workshop_project_temperature_synthesizer.ino /tmp/workshop_project_temperature_synthesizer/
arduino-cli compile --fqbn arduino:avr:nano /tmp/workshop_project_temperature_synthesizer
arduino-cli upload -p <PORT> --fqbn arduino:avr:nano /tmp/workshop_project_temperature_synthesizer
```

Use `--fqbn arduino:avr:nano:cpu=atmega328old` if your board uses the old bootloader.

### Hardware Safety Notes

- Verify there are no short circuits between `+5V`, `3V3`, or `VIN` and `GND` before applying power.
- Disconnect the 9 V battery (`BT1`) before connecting the Arduino Nano to a computer over USB-C. Do not power the board simultaneously via USB-C and the 9 V battery.

## License

Licensed under the MIT License. See [LICENSE](LICENSE).
