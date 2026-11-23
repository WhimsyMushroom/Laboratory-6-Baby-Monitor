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

## References

- [Packt book source repository](https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch12/baby_monitor)
- [ESP-IDF Component Manager](https://docs.espressif.com/projects/idf-component-manager/en/latest/)
- [ESP RainMaker](https://components.espressif.com/components/espressif/esp_rainmaker/versions/1.0.0)
- [ESP-SR](https://components.espressif.com/components/espressif/esp-sr/versions/1.3.1)
- [ESP Codec Device](https://components.espressif.com/components/espressif/esp_codec_dev/versions/1.0.1)
