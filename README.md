# ESP32-WROOM-32 Baby Monitor

ESP-IDF firmware that captures audio from an INMP441 I2S microphone, runs the bundled Edge Impulse baby-cry classifier, and reports state changes through ESP RainMaker.

## Features

- Captures mono microphone audio at 16 kHz from the INMP441.
- Runs the included Edge Impulse model on the ESP32-WROOM-32.
- Reports a read-only crying state to an ESP RainMaker node and raises an alert when a confident crying classification begins.
- Logs internal memory use every five seconds and reports that PSRAM is absent on the WROOM-32.

## Build in VS Code

The firmware can be configured and compiled without connecting the board. Use ESP-IDF v4.4.6 and the Espressif ESP-IDF extension for VS Code. Internet access is needed on the first build so ESP-IDF Component Manager can download the pinned RainMaker component.

Open this repository in VS Code, select the `esp32` target in the ESP-IDF extension, then choose **Build Project**. The equivalent terminal commands are:

```sh
idf.py set-target esp32
idf.py build
```

The Edge Impulse model, model parameters, and SDK are included in the repository. Flashing, microphone capture, Wi-Fi provisioning, and RainMaker alerts require the hardware.

## Hardware-free checks and Wokwi diagram

Run the confidence/state-transition checks on Windows with MinGW g++ installed:

```powershell
.\tests\run_host_tests.cmd
```

The root `diagram.json` shows the ESP32-WROOM-32 DevKit and the INMP441 pin wiring. The custom INMP441 part is a visual pinout only: Wokwi's built-in microphone is analog, not an INMP441, and Wokwi lists ESP32 I2S support as partial/in progress. The diagram therefore cannot test microphone capture or prove cry-detection accuracy. The host tests cover only the firmware's `crying`/`noise` confidence and state-change rules.

To run the firmware itself in Wokwi, install ESP-IDF and build the project first; Wokwi needs the generated `build/flasher_args.json` and `build/baby_monitor.elf` files. The project currently targets ESP-IDF v4.4.6.

## Hardware and wiring

Prepare:

- ESP32-WROOM-32 development board (classic ESP32, typically with 4 MB flash).
- INMP441 omnidirectional I2S microphone breakout.
- Six jumper wires; a breadboard is optional.
- USB data cable.
- 2.4 GHz Wi-Fi and a phone with the ESP RainMaker app for cloud provisioning and alerts.

Connect the microphone to the ESP32 board by GPIO number:

| INMP441 pin | ESP32-WROOM-32 connection |
| --- | --- |
| VDD | 3V3 |
| GND | GND |
| SCK | GPIO26 (I2S BCLK) |
| WS | GPIO25 (I2S WS/LRCLK) |
| SD | GPIO33 (I2S data-in) |
| L/R | GND (selects the left channel) |

Power the microphone from 3.3 V, never 5 V. These GPIOs are the firmware defaults and can be changed in **menuconfig > INMP441 I2S microphone**. Make sure any replacement pins are available on your specific development board.

## Cry detection and module coverage

The bundled Edge Impulse model has two classes, `crying` and `noise`, and expects a one-second, 16 kHz audio window. Firmware changes state only when the winning class reaches the 0.8 confidence threshold; it waits for the first full audio window before making a decision. When crying begins, it updates the RainMaker parameter and raises the `crying` alert. A confident `noise` result clears the state.

The book's original hardware is an ESP32-S3-BOX-Lite with an ESP-SR audio front end. This port replaces that board-specific audio path with direct I2S capture from the requested INMP441 so it can target a classic WROOM-32 without relying on PSRAM. Because the raw microphone path does not run the original ESP-SR noise-suppression stage, the included model's real-world accuracy on this hardware still needs testing and may require retraining or threshold tuning. The software runs inference; this alone does not prove that it will reliably recognize every baby's cry.

The firmware implements the on-device classifier, RainMaker node/device/state, alert, and memory reporting. Alexa AVS or Alexa routines need RainMaker/account-side setup and are not configured by this firmware. The lab chapter itself describes AVS integration as an extension to try.

## Project layout

| Path | Purpose |
| --- | --- |
| `main/AppAudio.hpp` | INMP441 audio windowing and cry classification |
| `main/AppRmaker.hpp` | RainMaker node, device, state, and alert |
| `main/AppDriver.hpp` | NVS initialization and Wi-Fi provisioning |
| `main/AppMem.hpp` | Runtime memory reporting |
| `components/inmp441/` | Configurable I2S microphone driver |
| `components/app_wifi/`, `components/qrcode/` | RainMaker Wi-Fi provisioning |
| `edge-impulse-sdk/`, `model-parameters/`, `tflite-model/` | Included classifier runtime and model |
| `partitions.csv` | Application partition layout |
| `sdkconfig.defaults` | ESP32 target, 4 MB flash, and partition defaults |

ESP-IDF projects use `main/` for application code and `components/` for reusable drivers. A generic Arduino `lib/` folder is not used by this project.

## References

- [INMP441 datasheet](https://invensense.tdk.com/wp-content/uploads/2015/02/INMP441.pdf)
- [ESP32-WROOM-32 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32_datasheet_en.pdf)
- [ESP-IDF v4.4.6 I2S guide for ESP32](https://docs.espressif.com/projects/esp-idf/en/v4.4.6/esp32/api-reference/peripherals/i2s.html)
- [ESP-IDF Component Manager](https://docs.espressif.com/projects/idf-component-manager/en/latest/)
- [ESP RainMaker](https://components.espressif.com/components/espressif/esp_rainmaker/versions/1.0.0)
- [Packt book source repository](https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch12/baby_monitor)
