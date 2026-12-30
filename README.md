# Bad USB ESP32-S3 projects

This repository groups separate PlatformIO projects for ESP32-S3 USB HID experiments. Keep each demo in its own subfolder so its board profile, build settings, source, and documentation stay together.

## Projects

- [`ubuntu-cpu-stress/`](ubuntu-cpu-stress/): opens an Ubuntu terminal through USB HID, starts one CPU worker per logical CPU on the host, and stops the workers seven seconds after the board disconnects.

Add future projects as sibling folders with their own `platformio.ini`, `src/`, and README.
