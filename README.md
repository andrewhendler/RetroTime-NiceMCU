# RetroTime – NiceMCU Edition

A starter project for the NiceMCU-32S DEV2.0 2.8-inch ESP32 touchscreen board.

## Current prototype
- 12-hour red digital clock with AM/PM
- Central Time with automatic daylight-saving rules
- Date/day display
- Brightness adjustment from the touchscreen
- Saved Wi-Fi credentials can be added in a later setup-screen update

## Hardware
Board wiring is based on the manufacturer's documentation:
- ST7789: MOSI 13, SCLK 14, CS 15, DC 12; backlight GPIO25
- CST816D touch: SDA 33, SCL 32, INT 36
- ESP32 Dev Module, 4 MB flash, DIO/40 MHz, PSRAM disabled

## Publish the browser flasher
1. Create a **public** GitHub repository named `RetroTime-NiceMCU` in account `andrewhendler81`.
2. Upload the contents of this folder to the repository root and commit to `main`.
3. In the repository, open **Settings → Pages** and set the build source to **GitHub Actions**.
4. Open **Actions** and wait for “Build and publish RetroTime” to finish successfully.
5. The deployed page will be at `https://andrewhendler81.github.io/RetroTime-NiceMCU/`.

The first build is a prototype and should be checked for a successful compile before flashing.
The touchscreen setup screen currently adjusts brightness; it does not yet provide an on-screen Wi-Fi credential entry form.
