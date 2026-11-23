# ESP32-S3 Baby Monitor

ESP-IDF firmware for detecting a baby cry and reporting the event through ESP RainMaker. The project follows the Baby Monitor chapter from *Developing IoT Projects with ESP32, 2nd Edition* and includes the Edge Impulse model and SDK files used by the firmware.

## Features

- Captures 16 kHz audio through the ESP-SR audio front end.
- Runs the included Edge Impulse classifier on the ESP32-S3.
- Publishes the current cry state as a RainMaker parameter and raises an alert when a cry begins.
- Logs internal and external heap usage every five seconds.

## Build the firmware in VS Code

You can configure and compile the firmware without connecting a development board. The firmware targets the ESP32-S3-BOX-Lite, so the board is needed only when running it.

Prerequisites:

- ESP-IDF v4.4.6, with its toolchain and Python environment installed.
- The Espressif ESP-IDF extension for VS Code, if you want to build from the IDE.
- Internet access on the first build so ESP-IDF Component Manager can retrieve the pinned components in `main/idf_component.yml`.

Open this repository folder in VS Code, select the `esp32s3` target in the ESP-IDF extension, then run **Build Project**. The equivalent ESP-IDF commands are:

```sh
idf.py set-target esp32s3
idf.py build
```

No Edge Impulse account is needed for the software build; the model parameters, generated model, and Edge Impulse SDK are already included in this repository.

## Hardware for the lab demonstration

The firmware is configured for the **ESP32-S3-BOX-Lite**. You do not need hardware to edit or compile the project. To flash and demonstrate it, prepare:

- One ESP32-S3-BOX-Lite development kit.
- One USB-C data cable for power, flashing, and serial logs.
- A computer with the ESP-IDF setup above.
- A 2.4 GHz Wi-Fi network and a phone with the ESP RainMaker app if you want to show cloud status and alerts.

The BOX-Lite has its microphone and audio codec on the board, so you do not need a separate microphone, breadboard, resistors, or jumper wires. The microphone and codec pins below are already connected on the board; do not wire external parts to them.

| Board signal | GPIO | Use in this project |
| --- | ---: | --- |
| I2C SDA / SCL | 8 / 18 | Audio codec control |
| I2S MCLK | 2 | Audio codec clock |
| I2S BCLK | 17 | Audio bit clock |
| I2S WS/LRCK | 47 | Audio frame clock |
| I2S DIN | 16 | Microphone audio into the ESP32-S3 |
| I2S DOUT | 15 | Codec audio output; not needed for cry detection |
| Speaker amplifier enable | 46 | On-board speaker path; not needed for cry detection |

These GPIO assignments are the BOX-Lite board's internal connections as configured in `components/hardware_driver/boards/include/esp32_s3_box_lite_board.h`. They are not a list of wires to add. A different ESP32 board, including BOX-3, needs different board support and may not work with this configuration.

## Cry detection behavior and limits

The included Edge Impulse model has two labels, `crying` and `noise`, takes 16 kHz microphone audio, and has a default confidence threshold of 0.8. The firmware reports a crying state to RainMaker and raises an alert when the crying score reaches that threshold; it clears the state when the noise score reaches the threshold. Scores below the threshold leave the current state unchanged.

This confirms the model and inference path are included in software. It does not prove real-world accuracy: that still needs testing with the BOX-Lite and representative sounds after flashing. Compile-only work does not require the board, but flashing, microphone capture, Wi-Fi provisioning, and RainMaker alerts do.

## Project layout

| Path | Purpose |
| --- | --- |
| `main/AppAudio.hpp` | Audio capture and cry classification |
| `main/AppRmaker.hpp` | RainMaker node, device, parameter, and alert |
| `main/AppDriver.hpp` | NVS setup and Wi-Fi provisioning |
| `main/AppMem.hpp` | Heap usage reporting |
| `components/` | Board audio driver, RainMaker provisioning helper, QR code support, and ring buffer |
| `edge-impulse-sdk/`, `model-parameters/`, `tflite-model/` | Included classifier runtime and model |
| `partitions.csv` | Firmware partition layout from the chapter |
| `sdkconfig` | ESP32-S3-BOX-Lite and PSRAM configuration |

## Runtime notes

The current source is configured for the ESP32-S3-BOX-Lite audio hardware. When the firmware is run on that board, Wi-Fi provisioning and RainMaker cloud notifications require a RainMaker account and its companion mobile app. Those services are not needed to configure or compile the software.

This is an ESP-IDF project, not an Arduino project. ESP-IDF's standard layout uses `main/` for the application, `components/` for reusable components, and root-level model/runtime folders referenced by CMake. Moving everything into an Arduino-style `lib/` folder would break this project's build layout.

## References

- [Packt book source repository](https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch12/baby_monitor)
- [ESP-IDF Component Manager](https://docs.espressif.com/projects/idf-component-manager/en/latest/)
- [ESP RainMaker](https://components.espressif.com/components/espressif/esp_rainmaker/versions/1.0.0)
- [ESP-SR](https://components.espressif.com/components/espressif/esp-sr/versions/1.3.1)
- [ESP Codec Device](https://components.espressif.com/components/espressif/esp_codec_dev/versions/1.0.1)
