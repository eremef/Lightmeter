# Arduino Photography Lightmeter

An ESP8266-based digital light meter for photography, featuring a high-dynamic-range TSL2591 lux sensor and a compact SSD1306 OLED display.

## Features

- **High Precision:** Uses the Adafruit TSL2591 sensor for accurate light measurement.
- **Modes:** Supports both **ISO-Priority** and **Aperture-Priority** (Incident/Ambient logic) calculation modes.
- **Dual Display:** Shows real-time Lux and EV (Exposure Value) alongside calculated settings.
- **Physical Controls:** Three-button interface for quick adjustment of ISO, Aperture, and Mode switching.
- **Calculated Shutter Speeds:** Displays fractional shutter speeds (e.g., 1/125) for easy camera entry.

## Hardware Components

- **MCU:** ESP8266 (e.g., Wemos D1 Mini / NodeMCU)
- **Sensor:** TSL2591 High Dynamic Range Digital Light Sensor
- **Display:** SSD1306 128x32 I2C OLED
- **Controls:** 3x Momentary Push Buttons

## Wiring Diagram

| Component | ESP8266 Pin | Note |
|-----------|-------------|------|
| **SSD1306 SCL** | `D1` (GPIO 5) | I2C Clock |
| **SSD1306 SDA** | `D2` (GPIO 4) | I2C Data |
| **TSL2591 SCL** | `D1` (GPIO 5) | I2C Clock (shared) |
| **TSL2591 SDA** | `D2` (GPIO 4) | I2C Data (shared) |
| **Switch Button** | `D5` (GPIO 14) | Toggle ISO/Aperture adjustment |
| **Increase Button** | `D6` (GPIO 12) | Increase value |
| **Decrease Button** | `D7` (GPIO 13) | Decrease value |
| **Button Common** | `GND` | Ground |

## Software Requirements

The following libraries are required (installable via Arduino Library Manager):

- `Adafruit GFX Library`
- `Adafruit SSD1306`
- `Adafruit TSL2591 Library`
- `Adafruit Unified Sensor`

## How to Use

1. **Power On:** The display will show current Lux and calculated parameters.
2. **Switch Mode:** Hold the **Switch Button** (D5) to toggle between Aperture adjustment and ISO adjustment modes.
3. **Adjust Values:** Use **Increase** (D6) and **Decrease** (D7) to step through standard ISO and Aperture stop values.
4. **Read Results:** The calculated shutter speed (`t:`) will update in real-time based on the measured illumination.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
Includes code snippets based on Adafruit's open-source SSD1306 example.
