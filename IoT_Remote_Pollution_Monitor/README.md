# 🌿 IoT-Based Remote Pollution Monitoring System

![Platform](https://img.shields.io/badge/Platform-ESP32%20%7C%20ESP8266-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-green)
![Cloud](https://img.shields.io/badge/Cloud-ThingSpeak-orange)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

A low-cost, real-time **dual-unit pollution monitoring system** built using IoT and Embedded Systems. It simultaneously monitors **air quality** (CO₂, Temperature, Humidity) and **water quality** (TDS, Temperature) and transmits live data to the cloud via ThingSpeak for visualization, analytics, and threshold-based alerts.


## 📸 Hardware

<p align="center">
  <img src="hardware/hardware-photo-1.jpg" width="48%" alt="Hardware Setup - Top View"/>
  &nbsp;
  <img src="hardware/hardware-photo-2.jpg" width="48%" alt="Hardware Setup - Side View"/>
</p>

---

## 📋 Table of Contents

- [Overview](#-overview)
- [System Architecture](#-system-architecture)
- [Key Features](#-key-features)
- [Hardware Components](#-hardware-components)
- [Tech Stack](#-tech-stack)
- [Project Structure](#-project-structure)
- [Getting Started](#-getting-started)
- [ThingSpeak Setup](#-thingspeak-setup)
- [How It Works](#-how-it-works)
- [Results](#-results)
- [Future Scope](#-future-scope)
- [Applications](#-applications)

---

## 🔍 Overview

Environmental pollution — especially in industrially dense regions — poses critical challenges to public health and ecosystems. Traditional monitoring systems are costly, non-portable, and lack real-time capabilities.

This project addresses these limitations by developing a **portable, modular, and affordable** IoT-based system that:

- Monitors **air and water quality** parameters in real time
- Sends data wirelessly to **ThingSpeak cloud** for live dashboards
- Triggers **buzzer and LED alerts** when pollution thresholds are exceeded
- Is designed for use in industrial zones, rural communities, and research expeditions

---

## 🏗 System Architecture

```
┌─────────────────────────────────┐     ┌──────────────────────────────────┐
│   AIR QUALITY MONITORING UNIT   │     │  WATER QUALITY MONITORING UNIT   │
│   (AQMU) — ESP8266              │     │  (WQMU) — ESP32                  │
│                                 │     │                                  │
│  MQ135  ──► CO₂ / Gas Level     │     │  TDS Sensor ──► Dissolved Solids │
│  DHT11  ──► Temp & Humidity     │     │  DS18B20    ──► Water Temperature│
│  Buzzer ──► Gas Alert           │     │                                  │
│  LED    ──► Temp Alert          │     │                                  │
└────────────┬────────────────────┘     └──────────────┬───────────────────┘
             │  Wi-Fi (HTTP POST)                      │  Wi-Fi (HTTP POST)
             └──────────────────────┬──────────────────┘
                                    ▼
                        ┌─────────────────────┐
                        │   ThingSpeak Cloud  │
                        │  Real-Time Dashboard│
                        │  Analytics & Alerts │
                        └─────────────────────┘
```

---

## ✨ Key Features

| Feature | Description |
|---|---|
| 🌫️ Dual Monitoring | Simultaneous air and water quality tracking |
| ☁️ Cloud Integration | Real-time data push to ThingSpeak IoT platform |
| 🚨 Smart Alerts | Buzzer + LED trigger on threshold breach |
| 📊 Live Dashboard | Interactive charts for all parameters |
| 🔋 Low Cost | Built with affordable, widely available components |
| 📦 Portable | Compact breadboard design, easy to deploy |
| 🔧 Modular | Each unit (AQMU/WQMU) operates independently |

---

## 🔩 Hardware Components

### Air Quality Monitoring Unit (AQMU)
| Component | Function |
|---|---|
| ESP8266 (NodeMCU) | Microcontroller with Wi-Fi |
| MQ135 Gas Sensor | CO₂ / Air quality detection |
| DHT11 Sensor | Temperature & Humidity measurement |
| Buzzer | Audible alert for poor air quality |
| LED | Visual alert for high temperature |

### Water Quality Monitoring Unit (WQMU)
| Component | Function |
|---|---|
| ESP32 (NodeMCU) | Microcontroller with Wi-Fi |
| TDS Sensor | Total Dissolved Solids in water |
| DS18B20 Sensor | Waterproof water temperature probe |

---

## 🛠 Tech Stack

- **Microcontrollers:** ESP8266, ESP32
- **Programming Language:** Embedded C (Arduino Framework)
- **IDE:** Arduino IDE
- **Cloud Platform:** ThingSpeak IoT
- **Communication Protocol:** HTTP POST over Wi-Fi
- **Libraries:** `ESP8266WiFi`, `WiFi`, `DHT`, `OneWire`, `DallasTemperature`, `DFRobot_ESP_EC`, `Adafruit_ADS1X15`

---

## 📁 Project Structure

```
IoT-Pollution-Monitoring-System/
│
├── src/
│   ├── AQMU_ESP8266/
│   │   └── aqmu_code.ino          # Air Quality Unit — ESP8266 code
│   └── WQMU_ESP32/
│       └── wqmu_code.ino          # Water Quality Unit — ESP32 code
│
├── assets/
│   ├── hardware-photo-1.jpg       # Hardware setup photo 1
│   ├── hardware-photo-2.jpg       # Hardware setup photo 2
│   └── block-diagram.png          # System block diagram
│
├── docs/
│   └── Project_Report.pdf         # Full BTech project report
│
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites

- Arduino IDE (v1.8+ or v2.x)
- ESP8266 and ESP32 board packages installed
- ThingSpeak account (free)
- Required Arduino Libraries (listed below)

### Install Required Libraries

Open Arduino IDE → **Sketch → Include Library → Manage Libraries**, then install:

```
DHT sensor library        (by Adafruit)
OneWire                   (by Paul Stoffregen)
DallasTemperature         (by Miles Burton)
Adafruit ADS1X15          (by Adafruit)
DFRobot_ESP_EC            (by DFRobot)
```

### Flash the Code

#### AQMU (Air Quality Unit — ESP8266)

1. Open `src/AQMU_ESP8266/aqmu_code.ino` in Arduino IDE
2. Select board: **NodeMCU 1.0 (ESP-12E Module)**
3. Update your credentials in the code:
```cpp
const char *apiKey = "YOUR_THINGSPEAK_API_KEY";
const char *ssid   = "YOUR_WIFI_SSID";
const char *pass   = "YOUR_WIFI_PASSWORD";
```
4. Upload to the ESP8266

#### WQMU (Water Quality Unit — ESP32)

1. Open `src/WQMU_ESP32/wqmu_code.ino` in Arduino IDE
2. Select board: **ESP32 Dev Module**
3. Update your credentials in the code:
```cpp
String apiKey    = "YOUR_THINGSPEAK_API_KEY";
const char *ssid = "YOUR_WIFI_SSID";
const char *pass = "YOUR_WIFI_PASSWORD";
```
4. Upload to the ESP32

---

## ☁️ ThingSpeak Setup

1. Sign up at [thingspeak.com](https://thingspeak.com)
2. Create **two channels** — one for AQMU, one for WQMU
3. Configure fields as follows:

**AQMU Channel:**
| Field | Parameter |
|---|---|
| Field 1 | Temperature (°C) |
| Field 2 | Humidity (%) |
| Field 3 | Gas / CO₂ Level |

**WQMU Channel:**
| Field | Parameter |
|---|---|
| Field 1 | Water Temperature (°C) |
| Field 2 | EC Value (Electrical Conductivity) |

4. Copy each channel's **Write API Key** into the respective code file

---

## ⚙️ How It Works

### Alert Logic (AQMU)
```
Gas reading  > 600 ppm  →  Buzzer ON  (Poor Air Quality)
Temperature  > 30 °C    →  LED ON     (High Temperature)
```

### TDS Calculation (WQMU)
The TDS value is derived from Electrical Conductivity (EC):

```
TDS (ppm) = k × EC (μS/cm)
```
Where **k = 0.65** (conversion factor for natural water sources).

Example: EC = 200 μS/cm → TDS = 0.65 × 200 = **130 ppm**

---

## 📊 Results

The system was validated under indoor and outdoor conditions:

- ✅ **Real-time monitoring** — CO₂, temperature, humidity, and TDS successfully recorded and transmitted
- ✅ **Anomaly detection** — Elevated CO₂ and TDS anomalies correctly identified with instant alerts
- ✅ **Data visualization** — ThingSpeak dashboards rendered live graphical trends for all parameters
- ✅ **Reliability** — System performed consistently across controlled lab and field environments

---

## 🔭 Future Scope

- [ ] Add turbidity and MQ7 (CO) sensors for deeper analysis
- [ ] Integrate machine learning for pollution trend prediction
- [ ] Develop a dedicated mobile app / web dashboard
- [ ] Smart city integration via centralized IoT infrastructure
- [ ] Automated responses — activate air purifiers or water treatment on threshold breach

---

## 🏭 Applications

- 🔬 **Research & Field Studies** — portable monitoring in remote or challenging terrains
- 🏗️ **Industrial Compliance** — track emissions and water discharge near operational sites
- 🏛️ **Government Use** — remote pollution assessments and public health initiatives
- 🎓 **Education** — hands-on IoT and environmental monitoring demonstrations

---


## 🙋 Author

Feel free to raise an issue or fork this repo for your own environmental monitoring builds!

---

<p align="center">
  Made with ❤️ for a cleaner, healthier environment 🌍
</p>
