# Automated Irrigation Controller

## Decode Labs - IoT Internship Project 2

This project is part of my Internet of Things (IoT) Internship at Decode Labs.

## Project Objective

The Automated Irrigation Controller is a closed-loop system that reads soil moisture data and automatically controls a water pump based on the moisture level.

The project was developed and tested using an ESP32 in an online simulation environment.

## Components Used

- ESP32
- Potentiometer (simulated soil moisture sensor)
- 5V Relay Module
- LED (simulated water pump)
- 220Ω Resistor

## Pin Connections

### Soil Moisture Sensor

The potentiometer is used to simulate the analog output of a soil moisture sensor.

| Sensor | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| Signal | GPIO 34 |

### Relay Module

| Relay | ESP32 |
|---|---|
| VCC | 5V |
| GND | GND |
| IN | GPIO 26 |

## Working Principle

The ESP32 reads the analog signal from the simulated soil moisture sensor using its ADC.

The ADC value is filtered and converted into a moisture percentage.

The system uses two moisture thresholds:

- Below 30% → Pump ON
- Above 45% → Pump OFF
- Between 30% and 45% → Maintain the previous pump state

This hysteresis approach prevents unnecessary relay switching when the moisture value is close to the threshold.

## Control Logic

```text
Moisture < 30%
      ↓
   Pump ON

30% ≤ Moisture ≤ 45%
      ↓
Maintain Previous State

Moisture > 45%
      ↓
   Pump OFF