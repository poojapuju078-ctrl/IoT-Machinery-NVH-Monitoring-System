# IoT Machinery NVH Monitoring System

## Project Overview

This project monitors machine health by measuring

- Vibration (MPU6050)
- Noise (Potentiometer Simulation)

The Raspberry Pi Pico processes sensor data and alerts users using LEDs, a buzzer, and an OLED display.

## Components

- Raspberry Pi Pico
- MPU6050
- SSD1306 OLED Display
- Potentiometer
- Green LED
- Red LED
- Buzzer
- Resistors

## Features

- Real-time vibration monitoring
- Noise simulation
- OLED status display
- Visual and audio alerts
- Industrial NVH monitoring concept

## Technologies

- Arduino C++
- Raspberry Pi Pico
- Wokwi Simulator
- I2C Communication

## Working

- Reads vibration using MPU6050.
- Reads noise from the potentiometer.
- Displays values on the OLED.
- If vibration or noise exceeds the threshold
  - Red LED turns ON
  - Buzzer sounds
  - OLED displays STATUS ALERT
- Otherwise
  - Green LED stays ON
  - OLED displays STATUS NORMAL

## Author

Upenderpal Singh