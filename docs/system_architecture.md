# System Architecture

## 1. Overview

The Smart Water Monitoring and Management System is an Arduino-based prototype designed to monitor water levels and demonstrate automated responses to changing water conditions.

The system uses ultrasonic sensing, embedded control logic, visual and audible indicators, an LCD interface, and a servo actuator.

## 2. System Architecture

The system follows five main stages:

1. **Sensing:** The HC-SR04 measures the distance between the sensor and the water surface.
2. **Processing:** The Arduino Uno filters readings, calculates water depth and percentage, and classifies the water level.
3. **Decision-making:** The firmware determines the appropriate response based on water-level thresholds.
4. **Actuation:** The servo changes position to demonstrate automatic valve control. Pump operation is simulated.
5. **Feedback:** The LCD, LEDs, buzzer and Serial Monitor communicate system status.

## 3. Functional Architecture

```text
       WATER STORAGE CONTAINER
                  |
                  v
        HC-SR04 ULTRASONIC
              SENSOR
                  |
                  v
           ARDUINO UNO
                  |
        +---------+---------+
        |         |         |
        v         v         v
     WATER     DECISION   SENSOR
   CALCULATION   LOGIC     ERROR
        |         |         |
        +---------+---------+
                  |
                  v
          SYSTEM RESPONSES
                  |
       +----------+----------+
       |          |          |
       v          v          v
      LCD       LEDs       BUZZER
                  |
                  v
            SG90 SERVO
          VALVE POSITION
                  |
                  v
          PUMP SIMULATION
```

## 4. Water-Level Classification

The calibrated measurement range is:

- Empty reference distance: 8.28 cm
- Full reference distance: 3.00 cm

The water-depth calculation is:

`Water Depth = Empty Distance - Measured Distance`

The percentage calculation is:

`Water Level (%) = (Water Depth / Usable Measurement Span) × 100`

The system uses these thresholds:

| Water Level | Classification |
|---|---|
| Below 30% | LOW |
| 30% to below 80% | NORMAL |
| 80% and above | HIGH |

## 5. Automatic Response Logic

| Condition | Pump Simulation | Servo Position | Alert |
|---|---|---|---|
| LOW | ON | 90° OPEN | Red LED and buzzer |
| NORMAL | Retain previous state | Retain previous position | Green LED |
| HIGH | OFF | 0° CLOSED | Red LED and buzzer |
| SENSOR ERROR | OFF | 0° CLOSED | Error displayed |

## 6. Sensor Error Handling

The firmware checks the validity of ultrasonic readings.

When fewer than three valid readings are obtained from five measurement attempts, the system enters sensor-error mode.

It also checks whether the average distance falls outside the calibrated measurement range.

During an error:
- Pump simulation switches OFF.
- Servo is commanded to the closed position.
- Both LEDs switch OFF.
- Buzzer is silenced.
- LCD displays SENSOR ERROR.

## 7. Current System Limitations

- No physical water pump is connected.
- No mechanical inlet valve is connected to the servo.
- The percentage represents the calibrated usable measurement span, not the total physical capacity of a storage tank.
- The system currently operates locally using Arduino Uno.
- Internet connectivity and remote monitoring are not yet implemented.

## 8. Future Development

Potential improvements include:
- ESP32-based IoT integration.
- Remote water-level dashboard.
- Historical data logging.
- Python-based data analysis.
- Machine-learning-based water consumption prediction.
- Integration with an appropriate low-voltage pump-control system under suitable supervision.