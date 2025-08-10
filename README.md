# TRC Switch (Truly Remote Controlled Switch)

A smart light switch controller built with an ESP32, providing both physical and remote Wi-Fi control via the Blynk IoT platform.

## Project Goal

This project converts a standard wall switch into a TRC Switch. The goal is to allow a light fixture to be controlled by its original physical switch and simultaneously from a mobile app anywhere in the world. The system uses a relay to safely manage the high-voltage AC power, while the ESP32 handles the logic.

## Features

- **Dual Control:** Can be operated using the physical wall switch or remotely via the Blynk app.
- **State Synchronization:** The app's state is instantly updated when the physical switch is used, and vice-versa.
- **Secure Remote Access:** Uses the Blynk IoT cloud platform, which is secure and reliable without exposing the device directly to the internet.

## Hardware
- ESP32 Development Board
- 2-Channel Relay Module
- Standard Physical Wall Switch
- AC-to-DC 5V Power Supply for the ESP32

## Software & Services
- **Arduino IDE / arduino-cli**
- **Blynk IoT Platform**
- **C++** (for the ESP32 sketch)
