# Bad USB ESP32-S3 projects

A collection of small PlatformIO projects for ESP32-S3 USB HID experiments. Each demo lives in its own folder with its board profile, firmware, and instructions.

## Projects

| Project | What it does |
|---|---|
| [Ubuntu CPU stress](ubuntu-cpu-stress/) | Types a command into Ubuntu through USB HID, loads every logical CPU, and stops the load seven seconds after the ESP32 disconnects. |

## Start here

Open the project README for [Ubuntu CPU stress](ubuntu-cpu-stress/README.md). It covers the board connections, PlatformIO commands, how the host-side load works, and how to stop it.

## Add another project

Create a sibling folder for each new demo. Give it its own `platformio.ini`, `src/`, board profile when needed, and README. Keep generated PlatformIO output in the project’s ignored `.pio/` directory.
