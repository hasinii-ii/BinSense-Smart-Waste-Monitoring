# BinSense-Smart-Waste-Monitoring
ESP32-based IoT smart waste bin monitoring system using ultrasonic sensing and ThingSpeak

**Collect bins when they're full, not just because it's collection day.**

## Overview
BinSense is an ESP32-based IoT smart waste monitoring prototype that measures the fill level of a waste bin using an HC-SR04 ultrasonic sensor.

The system calculates the bin fill percentage, indicates its status through LEDs, and sends sensor readings to a ThingSpeak dashboard over Wi-Fi.

## Features
- Real-time ultrasonic distance measurement.
- Automatic bin fill percentage calculation.
- Green LED indication for normal status.
- Red LED indication for warning and full status.
- Wi-Fi connectivity using ESP32.
- ThingSpeak cloud dashboard for monitoring sensor readings.

## Components Used
- ESP32 development board
- HC-SR04 ultrasonic sensor
- Green LED
- Red LED
- Resistors
- Breadboard and jumper wires
- Waste bin

## Technology Stack
- Arduino IDE
- Embedded C++ / Arduino
- ESP32
- Wi-Fi
- ThingSpeak IoT platform

## Working Principle
1. The HC-SR04 sensor measures the distance between the lid and the waste surface.
2. ESP32 calculates the approximate bin fill percentage.
3. The LEDs indicate the bin status.
4. Sensor readings are transmitted to ThingSpeak through Wi-Fi.
5. The dashboard displays fill percentage, distance and bin status.

## Status Thresholds
- 0–69%: Normal
- 70–89%: Warning
- 90–100%: Full

## Project Status
Working prototype with ultrasonic sensing, LED indication and ThingSpeak dashboard integration.

## Future Improvements
- Add buzzer-based alerts.
- Introduce multiple-bin monitoring.
- Develop a waste collection notification system.
- Improve sensor calibration and enclosure design.

