# Ubuntu CPU stress test over USB HID

This project turns the YD ESP32-S3 into a one-shot USB keyboard. The keyboard types a command into Ubuntu; Ubuntu runs the CPU load. The ESP32 itself is not being stress-tested.

## What happens

1. The board enumerates on its native USB connector as HID device `303a:0002`.
2. Five seconds after reset, the board sends **Ctrl+Alt+T** and types the stress command.
3. Ubuntu starts one `yes >/dev/null` process per logical CPU, using `nproc` to choose the count.
4. A watcher checks for the board’s USB ID. When the device disappears, the CPU workers are stopped after seven seconds.

The terminal stays open when the workers stop. Reconnect and reset the board to run the demo again.

## Connect the board

The board has two USB connections with different jobs:

- **Native USB** connects the HID keyboard to the Ubuntu computer. Keep this connected for the test to run.
- **USB-to-serial** is used to upload firmware. It does not count as the native HID connection.

Connect the native USB cable to an unlocked Ubuntu desktop before resetting the board. The desktop must have a terminal bound to **Ctrl+Alt+T**.

## Build and upload

Run these commands from this directory:

```bash
pio run
pio device list
pio run -t upload
```

`platformio.ini` currently sets `upload_port = /dev/ttyACM0`. If your YD board appears under another port, change that setting before uploading. If esptool says it found a classic ESP32 instead of an ESP32-S3, PlatformIO selected the wrong serial device; check `pio device list` and select the YD board’s port.

The custom board profile matches the detected board configuration: 8 MB flash and 2 MB PSRAM.

## Stop the test

Unplug the board’s native USB cable. The Ubuntu command notices that `303a:0002` disappeared and kills the CPU workers after seven seconds. While connected, the workers keep all logical CPUs busy, so the desktop may respond slowly.

## Project files

- `src/main.cpp` contains the HID payload.
- `boards/yd-esp32-s3.json` defines the custom board profile.
- `platformio.ini` selects the ESP32-S3 platform, USB OTG mode, memory settings, and upload port.
- `.gitignore` excludes PlatformIO’s generated `.pio/` output.
