# Smart-Gas-Leakage-Monitoring-System
ESP32-based IoT gas leakage and temperature monitoring system using MQ-2, DHT22 and Blynk.
# IoT-Based Smart Gas Leakage and Temperature Monitoring System

## Project Overview

The **IoT-Based Smart Gas Leakage and Temperature Monitoring System** is an ESP32-powered safety monitoring prototype designed to detect gas concentration changes and monitor surrounding temperature and humidity in real time.

The system uses an MQ-2 gas sensor to monitor gas levels and a DHT22 sensor to measure temperature and humidity. The ESP32 processes the sensor readings and provides visual and audible alerts through LEDs and a buzzer whenever predefined safety thresholds are exceeded.

Using the **Blynk IoT platform**, sensor readings and alert statuses can also be monitored remotely through an interactive dashboard.

This project demonstrates the integration of embedded systems, sensor interfacing, wireless communication and IoT-based remote monitoring.

## Project Objectives

- Develop an IoT-based gas leakage monitoring prototype.
- Monitor gas levels, temperature and humidity in real time.
- Generate alerts when predefined gas or temperature thresholds are exceeded.
- Implement remote monitoring using the Blynk IoT platform.
- Integrate hardware components with an ESP32 microcontroller.
- Simulate and test the system using the Wokwi simulator.

## Key Features

- **Gas Monitoring:** MQ-2 sensor for monitoring changes in gas concentration.
- **Temperature Monitoring:** DHT22 sensor for measuring ambient temperature.
- **Humidity Monitoring:** Real-time humidity measurement.
- **Visual Alerts:** Red and green LEDs indicate alarm and normal states.
- **Audible Alerts:** Buzzer provides an alarm when a threshold is exceeded.
- **Remote Monitoring:** Live sensor data displayed on the Blynk dashboard.
- **Push Notifications:** Gas and temperature alerts through Blynk events.
- **Buzzer Control:** Remote buzzer mute functionality through the Blynk dashboard.
- **Wireless Connectivity:** ESP32 Wi-Fi connectivity for IoT communication.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller and Wi-Fi communication |
| MQ-2 Gas Sensor | Gas detection and monitoring |
| DHT22 Sensor | Temperature and humidity measurement |
| Red LED | Alert indication |
| Green LED | Normal operating indication |
| Active Buzzer | Audible warning |
| BC547 Transistor | Buzzer switching/driver |
| Resistors | Current limiting and circuit interfacing |
| Breadboard and Jumper Wires | Circuit connections |

## Software and Technologies

- **Arduino Framework:** Embedded programming.
- **Visual Studio Code:** Development environment.
- **PlatformIO IDE:** Project building and library management.
- **Wokwi:** Circuit simulation and testing.
- **Blynk IoT:** Remote monitoring and notification dashboard.
- **C/C++:** Firmware development.

## Working Principle

The system operates through the following sequence:

1. The ESP32 initializes the sensors, output devices and Wi-Fi connection.
2. The MQ-2 sensor provides an analog signal corresponding to the detected gas level.
3. The DHT22 sensor measures ambient temperature and humidity.
4. The ESP32 reads and processes the sensor data.
5. The readings are compared against predefined gas and temperature thresholds.
6. When a threshold is exceeded, the red LED and buzzer are activated.
7. Under normal conditions, the green LED indicates the normal monitoring state.
8. Sensor readings and alert statuses are transmitted to the Blynk IoT dashboard.
9. Users can remotely mute the buzzer through the Blynk interface without disabling the monitoring system.

## ESP32 Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| MQ-2 Analog Output | GPIO 34 |
| DHT22 Data | GPIO 4 |
| Green LED | GPIO 19 |
| Red LED | GPIO 18 |
| Buzzer Control | GPIO 26 |

## Blynk Dashboard

The Blynk dashboard provides remote access to the monitoring system.

The configured virtual datastreams are:

| Virtual Pin | Parameter |
|---|---|
| V0 | Gas Sensor ADC Reading |
| V1 | Temperature |
| V2 | Humidity |
| V3 | Gas Alert Status |
| V4 | Temperature Alert Status |
| V5 | Buzzer Mute Control |

The dashboard allows users to monitor sensor readings, view alert statuses and control the buzzer remotely.

## Simulation and Testing

The circuit is developed and tested using the Wokwi ESP32 simulator.

Simulation helps verify:
- Sensor interfacing and data acquisition.
- Gas and temperature threshold detection.
- LED and buzzer responses.
- Wi-Fi connectivity and Blynk communication.
- Remote monitoring and alert functionality.

## Applications

Potential applications of this concept include:

- Smart kitchen monitoring systems.
- LPG leakage monitoring prototypes.
- Industrial gas monitoring demonstrations.
- Smart building monitoring systems.
- IoT-based environmental monitoring.
- Educational embedded systems and IoT projects.

## Future Improvements

- Calibration for more reliable gas concentration estimation.
- Integration of additional gas sensors.
- Improved sensor fault detection.
- Data logging and historical trend visualization.
- Battery backup and power management.
- Development of a dedicated mobile monitoring interface.
- Integration with additional safety monitoring systems.

## Project Repository

The firmware source code is maintained separately in the project repository's code branch.

Refer to the relevant branch for the ESP32 program and implementation files.

## Safety Disclaimer

This project is an educational IoT prototype and is not a certified gas leakage or fire safety device. MQ-2 readings require appropriate calibration and environmental compensation; raw ADC values should not be treated as accurate ppm measurements. This prototype must not replace certified gas detectors or professional safety systems.

## Author

**Pratham Saini**

B.Tech – Electronics and Communication Engineering

Areas of Interest: Embedded Systems | Internet of Things (IoT) | VLSI | Semiconductor Technology

---

*Developed as an embedded systems and IoT project using ESP32, MQ-2, DHT22, Wokwi and Blynk.*
