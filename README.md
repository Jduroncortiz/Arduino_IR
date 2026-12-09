# Arduino / ESP32 38 kHz Infrared Protocol Analyzer & HVAC Transmitter

[![Firmware Build](https://github.com/Jduroncortiz/Arduino_IR/actions/workflows/ci.yml/badge.svg)](https://github.com/Jduroncortiz/Arduino_IR/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Targets: ESP32 & AVR](https://img.shields.io/badge/Targets-ESP32%20%2F%20Arduino%20AVR-00979D.svg)](platformio.ini)
[![Carrier: 38 kHz IR](https://img.shields.io/badge/Modulation-38%20kHz%20Pulse%20Distance-f59e0b.svg)](ir_hvac_controller/airco_ir_codes.h)

Embedded C++ firmware toolkit for **reverse-engineering proprietary 38 kHz HVAC infrared protocols** (capturing microsecond mark/space pulse envelopes) and **synthesizing deterministic IR command bursts** over UART on **ESP32** and **AVR/Arduino** targets.

Developed as the hardware bring-up and protocol-capture testbench powering the networked HVAC transceiver node in **[`homeserver-platform`](https://github.com/Jduroncortiz/homeserver-platform)**.

---

## Hardware Signal Chain

```text
  [Capture Mode: ir_signal_recorder]
  38 kHz IR Remote ──► TSOP38238 / VS1838B Demodulator ──► GPIO14 (ESP32) / D9 (AVR) ──► UART Raw C Array Dump

  [Transmit Mode: ir_hvac_controller]
  UART Command ──► GPIO4 38 kHz Carrier PWM ──► NPN Driver Stage (2N2222 / S8050) ──► 940 nm IR Emitter LED
```

> **Hardware Design Note:** Drive the 940 nm IR LED through an NPN low-side switch (e.g., `2N2222` or `S8050` with a current-limiting resistor sized for 50–100 mA pulsed `I_F`) rather than directly from a microcontroller GPIO pin to achieve reliable multi-meter room coverage.

---

## Firmware Modules

1. **[`ir_signal_recorder/ir_signal_recorder.ino`](ir_signal_recorder/ir_signal_recorder.ino)** — *Protocol & Microsecond Timing Capture*
   - Decodes standard protocols (NEC, Samsung, LG, Panasonic, RC5/RC6, etc.) and dumps raw microsecond mark/space `uint16_t` C arrays at `115200` baud for long or non-standard stateful HVAC frames.
2. **[`ir_hvac_controller/ir_hvac_controller.ino`](ir_hvac_controller/ir_hvac_controller.ino)** & **[`airco_ir_codes.h`](ir_hvac_controller/airco_ir_codes.h)** — *38 kHz Carrier Replay & Timer Sequencer*
   - Replays verified 67–69-element mark/space envelopes at 38 kHz with compile-time array bounds (`arrayLen`) and multi-burst state sequencing for composite `TIMER_<hours>` commands:

| Serial Command (`115200` baud) | Action |
| :--- | :--- |
| `ON` / `POWER` | Toggle HVAC power state (`rawData_power`, 9.0 ms header + 65 pulses) |
| `MODE` | Cycle operating mode (`rawData_mode`) |
| `TEMP_UP` / `TEMP_DOWN` | Increment / decrement temperature setpoint |
| `FAN` | Cycle fan speed (`rawData_fan`) |
| `SLEEP` | Toggle night/sleep curve (`rawData_sleep`) |
| `TIMER_<1..24>` | Arm N-hour off-timer via timed multi-frame sequence (`TIMER` + `(N-1) × TEMP_UP`) |
| `TIMER_OFF` | Cancel active hardware timer (`2 × TIMER` burst with 250 ms inter-frame gap) |

---

## Building & Flashing

### Option A: Arduino IDE

1. Install **`IRremote`** (`>= 4.4.3`, by Shirriff /lennarthennigs / Armin Joachimsmeyer) via **Tools → Manage Libraries**.
2. Open either [`ir_signal_recorder/ir_signal_recorder.ino`](ir_signal_recorder/ir_signal_recorder.ino) or [`ir_hvac_controller/ir_hvac_controller.ino`](ir_hvac_controller/ir_hvac_controller.ino), select your ESP32 or Arduino Uno/Nano board, and click **Upload**.

### Option B: PlatformIO

[`platformio.ini`](platformio.ini) pins `z3t0/IRremote @ ^4.4.3` and compiles both sketches across `esp32dev` and `uno` targets:

```bash
# Compile ir_signal_recorder for ESP32 and Arduino Uno
PLATFORMIO_SRC_DIR=ir_signal_recorder pio run -e esp32dev -e uno

# Compile ir_hvac_controller for ESP32 and Arduino Uno
PLATFORMIO_SRC_DIR=ir_hvac_controller pio run -e esp32dev -e uno
```

---

## License

Released under the [MIT License](LICENSE).
