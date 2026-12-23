# Smart Water Monitoring and Management System

An Arduino-based embedded systems prototype for monitoring water levels, classifying water conditions, generating alerts, and demonstrating automated actuator control.

## 1. Project Overview

The Smart Water Monitoring and Management System uses an HC-SR04 ultrasonic sensor to measure the distance between a sensor mounted above a water container and the water surface.

An Arduino Uno processes the readings, calculates the water level percentage, and determines whether the water condition is LOW, NORMAL or HIGH.

Based on the detected condition, the system updates an LCD, controls LED and buzzer alerts, simulates pump operation, and positions an SG90 servo motor to demonstrate automatic inlet-valve control.
## System Block Diagram

![Smart Water Monitoring System Block Diagram](docs/system_block_diagram.png)

## Circuit Connection Diagram

![Smart Water Monitoring System Circuit Diagram](docs/system_circuit_connection_diagram.png)

## Project Demonstration

Watch the working prototype demonstration:

[Smart Water Monitoring System — Demo Video](media/Smart_Water_Monitoring_Demo.mp4)

## 2. Project Features

- Ultrasonic water-level measurement.
- Averaging of multiple sensor readings.
- Water-depth calculation.
- Percentage-based water-level monitoring.
- LOW, NORMAL and HIGH classification.
- 16×2 I2C LCD monitoring.
- LED status indication.
- Audible alerts.
- Simulated automatic pump-control logic.
- Servo-based valve-position demonstration.
- Sensor-error detection and handling.

## 3. Hardware Components

- Arduino Uno.
- HC-SR04 ultrasonic sensor.
- 16×2 I2C LCD.
- SG90 servo motor.
- Green LED.
- Red LED.
- Buzzer.
- 220Ω resistors.
- Jumper wires.

## 4. Software Requirements

- Arduino IDE.
- LiquidCrystal_I2C library.
- Servo library (included with the Arduino AVR core).

## 5. System Operation

The HC-SR04 measures the distance from the sensor to the water surface.

The firmware collects five readings and requires at least three valid measurements before proceeding.

The average distance is converted into water depth and percentage using the calibrated measurement range.

### Water-Level Thresholds

| Water Level | Status |
|---|---|
| Below 30% | LOW |
| 30% to below 80% | NORMAL |
| 80% and above | HIGH |

### Automatic Response

| Condition | Pump Simulation | Servo |
|---|---|---|
| LOW | ON | 90° OPEN |
| NORMAL | Retains previous state | Retains previous position |
| HIGH | OFF | 0° CLOSED |
| SENSOR ERROR | OFF | 0° CLOSED |

## 6. Calibration

The current prototype uses:

- Empty reference distance: 8.28 cm.
- Full reference distance: 3.00 cm.
- Usable measurement span: 5.28 cm.

The displayed percentage represents the calibrated measurement span, not the total physical capacity of a water tank.

## 7. Repository Structure

```text
Smart-Water-Monitoring-and-Management-System/
│
├── README.md
│
├── docs/
│   ├── hardware_connections.md
│   ├── system_architecture.md
│   ├── system_block_diagram.png
│   └── system_circuit_connection_diagram.png
│
├── media/
│   └── Smart_Water_Monitoring_Demo.mp4
│
├── src/
│   └── Smart_Water_Monitoring/
│       └── Smart_Water_Monitoring.ino
│
└── test_results/
    └── system_testing.md

## 8. Testing and Results

Version 4.0 successfully passed the performed functional and integration tests.

Verified features include:

- LOW water-level detection.
- NORMAL water-level detection.
- HIGH water-level detection.
- LCD output.
- LED indicators.
- Buzzer alerts.
- Pump-control simulation.
- Physical servo movement.
- Sensor-error handling.

See [System Testing Report](test_results/system_testing.md).

## 9. Current Limitations

- Pump operation is simulated; no physical pump is connected.
- The servo demonstrates valve positioning but is not connected to a mechanical water valve.
- The prototype currently operates locally using Arduino Uno.
- No internet-based dashboard or remote monitoring is implemented.
- The water-level percentage is based on the calibrated usable measurement span.

## 10. Future Improvements

- ESP32 integration.
- IoT-based remote monitoring.
- Web dashboard.
- Historical water-level data logging.
- Python-based data analysis.
- Water consumption analysis and prediction.
- Integration with a suitable low-voltage pump-control system.

## 11. Engineering Notes

Designed, assembled, programmed, and tested as an Arduino-based embedded systems prototype.

The project demonstrates ultrasonic sensing, embedded control logic, actuator interfacing, fault handling, and hardware-software integration.