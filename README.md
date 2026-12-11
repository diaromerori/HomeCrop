# Home Crop

Open-source embedded system for automated substrate irrigation and
temperature control in domestic crop production. Companion firmware
for the paper *"Home Crop: An Open-Source Embedded System for
Automated Substrate Irrigation and Temperature Control in Domestic
Crop Production"*.

## License

This project is licensed under the **GNU General Public License v3.0**
(GPLv3) — see [LICENSE.txt](LICENSE.txt).

## Firmware structure

| File | Module |
|---|---|
| `HomeCrop.ino` | Main sketch (setup/loop) |
| `config.h` / `config.cpp` | Global configuration and calibration constants |
| `hardware.h` / `hardware.cpp` | Hardware abstraction layer |
| `sensors.h` / `sensors.cpp` | Soil-moisture and DS18B20 temperature reading |
| `control.h` / `control.cpp` | ON/OFF hysteresis control logic |
| `ui_menu.h` / `ui_menu.cpp` | LCD/keypad menu state machine |
| `lcd_chars.h` / `lcd_chars.cpp` | Custom LCD glyphs |
| `wifi_comm.h` / `wifi_comm.cpp` | ESP-01 Wi-Fi telemetry (AT commands) |

## Getting started

1. Clone this repository.
2. Before compiling, edit the placeholder network values with your
   own Wi-Fi and server details:
   - In `wifi_comm.cpp`, replace `"YOUR_WIFI_SSID"` and
     `"YOUR_WIFI_PASSWORD"` in the `connectToWiFi(...)` call with
     your own Wi-Fi credentials.
   - In `config.h`, replace `SERVER_IP` (currently the placeholder
     `192.0.2.1`, an address reserved for documentation and never
     routable) with the IP or hostname of your own monitoring
     server.
   - In `config.h`, set `SERVER_PORT` (8080 for the Docker dashboard) and
     replace `API_TOKEN` with a token created in the dashboard under
     **Dashboard > Tokens**. The token is shown only once when created.
     The firmware sends it as `Authorization: Bearer <token>` to
     `/dashboard/api/ingesta.php`.
   - **These values are specific to your local network — do not
     commit your real credentials back to this repository.**
3. Open `HomeCrop.ino` in the Arduino IDE (or PlatformIO) targeting
   an Arduino Mega.
4. Wire the hardware according to the pin assignment table in the
   paper (Section III-B).
5. Compile and upload.

## Hardware

Bill of materials, wiring diagram, and enclosure files to be added
(see open issue). Refer to the accompanying paper for the current
pin assignment table and hysteresis control parameters.

## Citation

If you use this project, please cite the accompanying paper (details
to be added upon publication).
