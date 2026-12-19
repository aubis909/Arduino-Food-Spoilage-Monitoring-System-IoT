# Arduino Food Spoilage Monitoring System IoT

An ESP32 project that monitors food storage temperature and humidity using a DHT22 sensor. Readings appear on an OLED, in the Arduino Serial Monitor, and on a Blynk dashboard.

## How it works

```text
DHT22 sensor → ESP32 → OLED display
                   ├→ Serial Monitor
                   └→ Wi-Fi → Blynk dashboard
```

The sketch schedules a reading every two seconds. The ESP32 displays the values locally and sends them to Blynk when connected.

## Components

| Component | Purpose |
| --- | --- |
| ESP32 development board | Runs the sketch and communicates with the sensor, display, and Blynk. |
| DHT22 | Measures temperature and relative humidity. |
| SSD1306 OLED, 128 × 64 | Shows the latest readings locally. |
| Blynk | Displays readings remotely using dashboard widgets. |
| Wi-Fi | Provides the connection used to send readings to Blynk. |

## Wiring

| Component pin | ESP32 connection |
| --- | --- |
| DHT22 DATA | GPIO 4 |
| DHT22 VCC | 3.3 V |
| DHT22 GND | GND |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| OLED VCC | 3.3 V if supported by the module |
| OLED GND | GND |

Check your module's pin labels and supply requirements. A bare DHT22 typically needs a pull-up resistor between DATA and VCC. Many modules include one. The sketch expects the OLED at I²C address `0x3C`.

## Software

Install the ESP32 board package in Arduino IDE. In Library Manager, install

- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Adafruit GFX Library
- Adafruit SSD1306
- Blynk

## Code walkthrough

### Libraries

| Header | Purpose |
| --- | --- |
| `WiFi.h` | Provides ESP32 Wi-Fi communication functions. |
| `BlynkSimpleEsp32.h` | Provides Blynk communication functions for ESP32. |
| `DHT.h` | Reads the DHT22 sensor. |
| `Wire.h` | Handles I²C communication with the OLED. |
| `Adafruit_GFX.h` | Provides text and graphics functions. |
| `Adafruit_SSD1306.h` | Controls the SSD1306 display. |

### Sensor and display

```cpp
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);
```

These lines select GPIO 4 and create the sensor object.

```cpp
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
```

These lines define the display size and create the display object. The `-1` indicates that the sketch does not use a dedicated reset pin.

### Reading and sending data

```cpp
float temp = dht.readTemperature();
float hum = dht.readHumidity();
```

The `readAndSendData()` function reads the sensor. It checks for failed readings with `isnan()`, prints valid values to the Serial Monitor, and updates the OLED.

```cpp
Blynk.virtualWrite(V0, temp);
Blynk.virtualWrite(V1, hum);
```

These calls send temperature to Blynk virtual pin V0 and humidity to V1 when connected. Virtual pins are dashboard data channels and need no physical wiring.

For the OLED, `clearDisplay()` clears the display buffer, `setCursor()` sets the text position, and `print()` adds text. `display()` sends the updated buffer to the screen.

### Startup and repeated work

- `setup()` runs once at startup. It initializes serial output, the sensor, OLED, Wi-Fi, Blynk, and the timer.
- `timer.setInterval(2000L, readAndSendData)` schedules readings every 2,000 milliseconds.
- `loop()` runs repeatedly. It checks the connection with `ensureBlynkConnection()`, calls `Blynk.run()` when connected, and runs scheduled tasks with `timer.run()`.
- `ensureBlynkConnection()` attempts to reconnect if Wi-Fi or Blynk is disconnected. Reconnection can delay scheduled readings.

## Arduino IDE setup

1. Open `Food_spoilage_monitor.ino` in Arduino IDE.
2. Select the appropriate ESP32 board and USB port.
3. Upload the sketch to the ESP32.
4. Open Serial Monitor at 115200 baud to view readings and status messages.
5. Check the OLED for temperature in °C and relative humidity in percent.

The sketch requires the project's Blynk and Wi-Fi values to be supplied for a connected run. The repository contains empty placeholders.

## Blynk dashboard

Create a Blynk template for the project and add two data streams.

| Name | Virtual pin | Type | Unit |
| --- | --- | --- | --- |
| Temperature | V0 | Double | °C |
| Humidity | V1 | Double | % |

Add a gauge for each data stream to the dashboard. Assign the temperature gauge to V0 and the humidity gauge to V1. A chart widget can display historical readings where available. When the ESP32 is connected, the widgets show incoming measurements.

## Project scope

Temperature and humidity indicate storage conditions. This version does not directly detect microbial spoilage, determine food safety, or generate spoilage alerts.
