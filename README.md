# GasGuard – IoT Gas Monitoring System

GasGuard is an educational ESP32-based IoT prototype that monitors raw MQ-2 gas sensor readings, identifies threshold crossings and sends readings to ThingSpeak for cloud visualization.

## Features
- Real-time 12-bit analogue sensor readings
- NORMAL and WARNING threshold classification
- HTTP JSON endpoint for local monitoring
- ThingSpeak cloud logging at 20-second intervals
- Browser dashboard design

## Hardware
- ESP32 development board
- MQ-2 gas sensor module
- Suitable power supply and voltage protection for the ESP32 ADC

## Software
Arduino IDE | Embedded C++ | ESP32 Wi-Fi | HTTP | ThingSpeak

## System Workflow

MQ-2 Sensor → ESP32 → Local HTTP JSON & ThingSpeak → Dashboard

## How to Use
1. Open `GasGuard.ino` in Arduino IDE with ESP32 board support installed.
2. Configure your Wi-Fi and ThingSpeak Write API Key locally. Never commit real credentials.
3. Connect the sensor output to GPIO 34 through suitable voltage protection.
4. Upload the sketch and open Serial Monitor at 115200 baud.
5. Open `http://<ESP32-IP>/data` to see the raw reading and status.

## Dashboard Concept
The following image is an illustrative mockup, not live test data.

![GasGuard dashboard mockup](gasguard-dashboard-mockup.png)

## Documentation
[View detailed project report](GasGuard_Report.pdf)

## Limitations
This educational prototype uses raw ADC readings rather than calibrated gas concentrations. It is not a certified gas detector or emergency alarm. The firmware does not implement physical buzzer control, and TLS verification must be added before production use.
