// ======================
//  FOOD SPOILAGE MONITOR
// ======================

// --- Blynk Template Info ---
#define BLYNK_TEMPLATE_ID ""
#define BLYNK_TEMPLATE_NAME "Food Spoilage Monitor"
#define BLYNK_AUTH_TOKEN ""

// --- Libraries ---
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- DHT22 Configuration ---
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// --- OLED Configuration ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Wi-Fi Credentials ---
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "";  // <-- replace with your phone hotspot name
char pass[] = "";   // <-- replace with your hotspot password

// --- Reconnection Timers ---
BlynkTimer timer;
unsigned long lastReconnectAttempt = 0;

// --- Function to Ensure Blynk Connection ---
bool ensureBlynkConnection() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected, reconnecting...");
    WiFi.disconnect();
    WiFi.begin(ssid, pass);
    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
      Serial.print(".");
      delay(500);
    }
    Serial.println();
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("WiFi reconnected!");
    } else {
      Serial.println("WiFi reconnection failed.");
      return false;
    }
  }

  if (!Blynk.connected()) {
    Serial.println("Reconnecting to Blynk...");
    if (Blynk.connect(5000)) {
      Serial.println("Blynk reconnected!");
      return true;
    } else {
      Serial.println("Blynk reconnection failed.");
      return false;
    }
  }
  return true;
}

// --- Read Sensor and Send Data ---
void readAndSendData() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT read failed.");
    return;
  }

  Serial.print("Temp: "); Serial.print(temp);
  Serial.print(" °C  |  Humidity: "); Serial.print(hum); Serial.println(" %");

  // Send to Blynk (if connected)
  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, temp);
    Blynk.virtualWrite(V1, hum);
  }

  // Update OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.print("Temp: ");
  display.print(temp);
  display.println(" C");
  display.print("Hum: ");
  display.print(hum);
  display.println(" %");
  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(100);

  // Start DHT
  dht.begin();

  // Initialize I2C and OLED
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed!");
    while (1);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.println("Booting...");
  display.display();

  // Connect Wi-Fi
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Initialize Blynk
  Blynk.config(auth);
  Blynk.connect();

  // Set up timer for reading every 2s
  timer.setInterval(2000L, readAndSendData);
}

void loop() {
  if (!ensureBlynkConnection()) {
    Serial.println("Reconnection attempt failed, retrying soon...");
  } else {
    Blynk.run();
  }
  timer.run();
}
