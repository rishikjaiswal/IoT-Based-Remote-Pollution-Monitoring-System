/**
 * ============================================================
 * IoT-Based Remote Pollution Monitoring System
 * AIR QUALITY MONITORING UNIT (AQMU)
 * Microcontroller : ESP8266 (NodeMCU)
 * Sensors         : MQ135 (Gas/CO2), DHT11 (Temp & Humidity)
 * Alerts          : Buzzer (Gas), LED (Temperature)
 * Cloud Platform  : ThingSpeak IoT
 * ============================================================
 */

#include <ESP8266WiFi.h>
#include <DHT.h>

// ─── ThingSpeak & Wi-Fi Configuration ───────────────────────
const char *apiKey = "YOUR_THINGSPEAK_API_KEY";  // Replace with your ThingSpeak Write API Key
const char *ssid   = "YOUR_WIFI_SSID";            // Replace with your Wi-Fi SSID
const char *pass   = "YOUR_WIFI_PASSWORD";         // Replace with your Wi-Fi password
const char *server = "api.thingspeak.com";

// ─── Pin Definitions ────────────────────────────────────────
const int smokeA0  = A0;   // MQ135 analog output pin
const int buzzerPin = D0;  // Buzzer pin (alert: poor air quality)
const int LED       = D1;  // LED pin (alert: high temperature)

// ─── DHT11 Configuration ────────────────────────────────────
#define DHTPIN  D4       // DHT11 data pin
#define DHTTYPE DHT11    // Sensor type
DHT dht(DHTPIN, DHTTYPE);

// ─── Alert Thresholds ───────────────────────────────────────
#define GAS_THRESHOLD  600   // Gas reading above this triggers buzzer
#define TEMP_THRESHOLD 30.0  // Temperature above this triggers LED

// ─── Function: Send Data to ThingSpeak ──────────────────────
void sendDataToThingSpeak(float temp, float hum, int gas) {
    WiFiClient client;
    if (client.connect(server, 80)) {
        String postStr = "api_key=";
        postStr += apiKey;
        postStr += "&field1=" + String(temp);
        postStr += "&field2=" + String(hum);
        postStr += "&field3=" + String(gas);
        postStr += "\r\n\r\n";

        client.print("POST /update HTTP/1.1\n");
        client.print("Host: ");
        client.print(server);
        client.print("\nConnection: close\n");
        client.print("Content-Type: application/x-www-form-urlencoded\n");
        client.print("Content-Length: ");
        client.print(postStr.length());
        client.print("\n\n");
        client.print(postStr);

        Serial.println("✓ Data sent to ThingSpeak");
    } else {
        Serial.println("✗ Failed to connect to ThingSpeak");
    }
    client.stop();
}

// ─── Function: Read Sensors & Trigger Alerts ────────────────
void sendSensorData() {
    int gasData = analogRead(smokeA0);
    float temp  = dht.readTemperature();
    float hum   = dht.readHumidity();

    // Validate DHT readings
    if (isnan(temp) || isnan(hum)) {
        Serial.println("✗ Failed to read from DHT11 sensor!");
        return;
    }

    // Print to Serial Monitor
    Serial.println("──────────────────────────────");
    Serial.print("Gas Level   : "); Serial.println(gasData);
    Serial.print("Temperature : "); Serial.print(temp); Serial.println(" °C");
    Serial.print("Humidity    : "); Serial.print(hum);  Serial.println(" %");

    // Send to ThingSpeak
    sendDataToThingSpeak(temp, hum, gasData);

    // ── Gas Alert ──
    if (gasData > GAS_THRESHOLD) {
        Serial.println("⚠ ALERT: Poor Air Quality Detected!");
        digitalWrite(buzzerPin, HIGH);
    } else {
        digitalWrite(buzzerPin, LOW);
    }

    // ── Temperature Alert ──
    if (temp > TEMP_THRESHOLD) {
        Serial.println("⚠ ALERT: High Temperature Detected!");
        digitalWrite(LED, HIGH);
    } else {
        digitalWrite(LED, LOW);
    }
}

// ─── Setup ──────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    pinMode(smokeA0,   INPUT);
    pinMode(buzzerPin, OUTPUT);
    pinMode(LED,       OUTPUT);

    dht.begin();

    // Connect to Wi-Fi
    Serial.print("Connecting to Wi-Fi");
    WiFi.begin(ssid, pass);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\n✓ Wi-Fi Connected! IP: " + WiFi.localIP().toString());
}

// ─── Loop ───────────────────────────────────────────────────
void loop() {
    static unsigned long lastTime = 0;
    unsigned long currentTime     = millis();

    // ThingSpeak minimum update interval: 15 seconds
    if (currentTime - lastTime >= 15000) {
        sendSensorData();
        lastTime = currentTime;
    }
}
