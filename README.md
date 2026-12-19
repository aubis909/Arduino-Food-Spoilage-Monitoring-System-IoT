# Arduino Food Spoilage Monitoring System IoT

An ESP32-based monitoring project that displays temperature and humidity on an OLED and sends readings to Blynk.

## Hardware

- ESP32 development board
- DHT22 temperature and humidity sensor
- 128×64 SSD1306 I²C OLED display
- Jumper wires

## Wiring

| Component | ESP32 connection |
| --- | --- |
| DHT22 data | GPIO 4 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Power and ground | Appropriate board supply and GND |

The sketch uses OLED I²C address `0x3C`.

## Software

Install the ESP32 board package in Arduino IDE and the following libraries through Library Manager.

- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Adafruit GFX Library
- Adafruit SSD1306
- Blynk

## Operation

The sketch reads the DHT22 every two seconds, displays the measurements on the OLED, and sends temperature to Blynk virtual pin `V0` and humidity to `V1`. Serial output runs at 115200 baud.

Temperature and humidity provide environmental indicators. The system does not directly detect microbial spoilage or establish whether food is safe to eat.
