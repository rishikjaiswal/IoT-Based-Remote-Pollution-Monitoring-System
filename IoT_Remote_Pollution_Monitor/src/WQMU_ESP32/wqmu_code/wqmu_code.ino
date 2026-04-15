/**
 * ============================================================
 * IoT-Based Remote Pollution Monitoring System
 * WATER QUALITY MONITORING UNIT (WQMU)
 * Microcontroller : ESP32
 * Sensors         : TDS Sensor (Water Quality), DS18B20 (Water Temp)
 * Cloud Platform  : ThingSpeak IoT
 * Formula         : TDS (ppm) = k × EC (μS/cm), k = 0.65
 * ============================================================
 */

#include <Arduino.h>
#include <Wire.h>
#include <EEPROM.h>
#include <WiFi.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_ADS1X15.h>
#include <DFRobot_ESP_EC.h>

// ─── ThingSpeak & Wi-Fi Configuration ───────────────────────
String apiKey     = "YOUR_THINGSPEAK_API_KEY";  // Replace with your ThingSpeak Write API Key
const char *ssid  = "YOUR_WIFI_SSID";            // Replace with your Wi-Fi SSID
const char *pass  = "YOUR_WIFI_PASSWORD";         // Replace with your Wi-Fi password
const char *server = "api.thingspeak.com";

// ─── DS18B20 Temperature Sensor Configuration ───────────────
#define ONE_WIRE_BUS 5  // GPIO pin connected to DS18B20 data line
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// ─── EC (Electrical Conductivity) Sensor ────────────────────
DFRobot_ESP_EC ec;
Adafruit_ADS1115 ads;

// ─── Sensor Variables ────────────────────────────────────────
float voltage, ecValue, temperature = 25;

// ─── TDS Calculation ─────────────────────────────────────────
// TDS (ppm) = k × EC (μS/cm)
// k = 0.65 (standard conversion factor for natural water)
float calculateTDS(float ec_value) {
    const float k = 0.65;
    return k * ec_value;
}

// ─── Function: Send Data to ThingSpeak ───────────────────────
void sendToThingSpeak(float temp, float ec_val) {
    WiFiClient client;
    if (client.connect(server, 80)) {
        float tds = calculateTDS(ec_val);

        String postStr = "api_key=" + apiKey;
        postStr += "&field1=" + String(temp, 2);   // Field 1: Water Temperature
        postStr += "&field2=" + String(ec_val, 2); // Field 2: EC Value
        postStr += "\r\n\r\n";

        client.print("POST /update HTTP/1.1\n");
        client.print("Host: api.thingspeak.com\n");
        client.print("Connection: close\n");
        client.print("X-THINGSPEAKAPIKEY: " + apiKey + "\n");
        client.print("Content-Type: application/x-www-form-urlencoded\n");
        client.print("Content-Length: ");
        client.print(postStr.length());
        client.print("\n\n");
        client.print(postStr);

        Serial.println("✓ Data sent to ThingSpeak");
        Serial.print("  → TDS (calculated): ");
        Serial.print(tds, 2);
        Serial.println(" ppm");
    } else {
        Serial.println("✗ Failed to connect to ThingSpeak");
    }
    client.stop();
}

// ─── Setup ───────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    EEPROM.begin(32);  // Required for EC calibration data storage
    ec.begin();
    sensors.begin();

    // Connect to Wi-Fi
    Serial.print("Connecting to Wi-Fi");
    WiFi.begin(ssid, pass);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\n✓ Wi-Fi Connected! IP: " + WiFi.localIP().toString());
}

// ─── Loop ────────────────────────────────────────────────────
void loop() {
    // Read EC voltage from analog pin GPIO36 (A0 on ESP32)
    voltage = analogRead(36);

    // Read water temperature via DS18B20
    sensors.requestTemperatures();
    temperature = sensors.getTempCByIndex(0);

    // Calculate EC value with temperature compensation
    ecValue = ec.readEC(voltage, temperature);

    // Print to Serial Monitor
    Serial.println("──────────────────────────────");
    Serial.print("Water Temp  : "); Serial.print(temperature, 2); Serial.println(" °C");
    Serial.print("EC Value    : "); Serial.print(ecValue, 2);     Serial.println(" μS/cm");
    Serial.print("TDS (calc)  : "); Serial.print(calculateTDS(ecValue), 2); Serial.println(" ppm");

    // Run EC calibration if needed (enter calibration commands via Serial)
    ec.calibration(voltage, temperature);

    // Send data to ThingSpeak
    sendToThingSpeak(temperature, ecValue);

    delay(15000);  // ThingSpeak minimum update interval: 15 seconds
}
