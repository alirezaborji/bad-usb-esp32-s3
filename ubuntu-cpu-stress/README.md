# Ubuntu CPU stress test over USB HID

After the YD ESP32-S3 enumerates as a native USB keyboard, it opens an Ubuntu terminal and starts one `yes >/dev/null` worker per logical CPU. Ubuntu checks for this board's USB ID (`303a:0002`) and stops the workers seven seconds after the board disconnects.

Connect the board's native USB connector to the Ubuntu computer before resetting it. The USB-to-serial connector is for upload and does not trigger the host stress test. The stress load runs on the Ubuntu computer, not on the ESP32. Disconnect the native USB cable to stop it after the seven-second grace period.

From this project directory:

```bash
pio run
pio run -t upload
```

Uploads use the port configured as `upload_port` in `platformio.ini`. Change that value if the YD board appears under a different serial port.

## Layout

- `src/main.cpp` contains the HID payload and setup code.
- `boards/yd-esp32-s3.json` describes the board.
- `platformio.ini` selects the platform, framework, memory settings, and upload port.
