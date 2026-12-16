
# Carenuity Level 3 – RGB Color Controller with OLED Display

A web-based RGB color controller developed for the **Carenuity C3 Mini V2.2.1** using the ESP32-C3 microcontroller.

The project allows users to control an onboard RGB LED through a locally hosted Wi-Fi web interface. Three interactive sliders provide precise control over the red, green, and blue color channels (0–255). The selected color is displayed as a HEX code and RGB values, together with a live color preview.

The current HEX color code is also shown on a connected 0.66-inch OLED display.

## Features

- **Wi-Fi Access Point:** The C3 Mini creates its own Wi-Fi network.
- **Network Name (SSID):** `C3_Mini_WiFi`
- **Wi-Fi Password:** `Passwort123`
- **Web Interface:** Control the RGB LED from a browser on any connected device.
- **RGB Sliders:** Independently adjust red, green, and blue values from 0 to 255.
- **HEX Color Code:** Automatically generate and display the selected color in HEX format.
- **Live Color Preview:** See the selected color directly on the website.
- **OLED Display:** Display the current HEX color code and device IP address.
- **Turn Off Function:** Reset all RGB values to zero and switch off the LED.

## Hardware

- Carenuity C3 Mini V2.2.1 (ESP32-C3)
- Built-in NeoPixel RGB LED (GPIO 7)
- 0.66-inch OLED Display (64 × 48 pixels)
- Carenuity Triple Adapter

## Software and Libraries

- Arduino IDE
- `WiFi.h`
- `WebServer.h`
- `Adafruit NeoPixel`
- `Wire.h`
- `U8g2`

## How to Use

1. Power on the Carenuity C3 Mini.
2. Connect your device to the following Wi-Fi network:
   - **SSID:** `C3_Mini_WiFi`
   - **Password:** `Passwort123`
3. Open a web browser.
4. Navigate to `http://192.168.4.1`.
5. Use the RGB sliders to select your desired color.

The selected RGB values are sent to the microcontroller. The NeoPixel LED changes its color accordingly, while the HEX code is updated on both the website and the OLED display.

## Pin Configuration

| Component | GPIO |
|---|---|
| NeoPixel RGB LED | GPIO 7 |
| OLED SDA | GPIO 8 |
| OLED SCL | GPIO 10 |

## Project Information

- **Project:** Carenuity Level 3
- **Version:** 3.0
- **Platform:** Carenuity C3 Mini V2.2.1
