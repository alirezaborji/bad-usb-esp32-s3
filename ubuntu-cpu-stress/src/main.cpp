#include <Arduino.h>
#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

// Start one Ubuntu CPU worker per logical CPU. Keep them running while this
// ESP32-S3's USB device (VID:PID 303a:0002) is present, then stop after 7 s.
constexpr char UBUNTU_STRESS_COMMAND[] = R"STRESS(pids=''; echo 'CPU stress running; disconnect the ESP32 to stop it in 7 seconds.'; for i in $(seq "$(nproc)"); do yes >/dev/null & pids="$pids $!"; done; gone=; while :; do found=; for d in /sys/bus/usb/devices/*; do [ "$(cat "$d/idVendor" 2>/dev/null)" = 303a ] && [ "$(cat "$d/idProduct" 2>/dev/null)" = 0002 ] && found=1; done; if [ -n "$found" ]; then gone=; else [ -n "$gone" ] || gone=$(date +%s); [ $(( $(date +%s) - gone )) -ge 7 ] && break; fi; sleep 0.2; done; kill $pids 2>/dev/null; wait 2>/dev/null)STRESS";

void setup() {
  Keyboard.begin();
  USB.VID(0x303A);
  USB.PID(0x0002);
  USB.begin();

  // Give Ubuntu time to enumerate the HID device and open a terminal.
  delay(5000);
  Keyboard.press(KEY_LEFT_CTRL);
  Keyboard.press(KEY_LEFT_ALT);
  Keyboard.press('t');
  delay(100);
  Keyboard.releaseAll();
  delay(1500);
  Keyboard.println(UBUNTU_STRESS_COMMAND);
}

void loop() {
  delay(1000);
}
