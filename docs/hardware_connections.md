# Hardware Connections

## 1. Project Overview

The Smart Water Monitoring and Management System uses an Arduino Uno to monitor water levels through an HC-SR04 ultrasonic sensor.

The system provides visual and audible alerts, displays measurements on a 16×2 I2C LCD, simulates pump control, and uses an SG90 servo motor to demonstrate automatic inlet-valve positioning.

## 2. Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| 16×2 I2C LCD | 1 |
| SG90 Servo Motor | 1 |
| Green LED | 1 |
| Red LED | 1 |
| Buzzer | 1 |
| 220Ω Resistors | 2 |
| Jumper Wires | As required |

## 3. Pin Connections

### HC-SR04 Ultrasonic Sensor

| Sensor Pin | Arduino Uno |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | Digital Pin 9 |
| ECHO | Digital Pin 10 |

### I2C LCD

| LCD Pin | Arduino Uno |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

I2C address: `0x27`

### LED Indicators

| Component | Arduino Connection |
|---|---|
| Green LED Anode | D4 through 220Ω resistor |
| Red LED Anode | D5 through 220Ω resistor |
| Both LED Cathodes | GND |

### Buzzer

| Buzzer Pin | Arduino Uno |
|---|---|
| Positive | D7 |
| Negative | GND |

### SG90 Servo Motor

| Servo Wire | Arduino Uno |
|---|---|
| Orange/Yellow (Signal) | D6 |
| Red (Power) | 5V |
| Brown/Black (Ground) | GND |

The servo was tested without a mechanical load. Its movement demonstrates valve positioning; no physical water valve is connected.

## 4. System Pin Configuration

| Arduino Pin | Function |
|---|---|
| D4 | Green LED |
| D5 | Red LED |
| D6 | Servo Signal |
| D7 | Buzzer |
| D9 | Ultrasonic Trigger |
| D10 | Ultrasonic Echo |
| A4 | LCD SDA |
| A5 | LCD SCL |

## 5. Power and Safety Notes

- The Arduino Uno supplies the sensor and LCD during prototype testing.
- The SG90 servo should initially be tested without mechanical load.
- If the servo causes resets, flickering or erratic movement, disconnect it and use a suitable regulated external 5V supply with a shared ground.
- Keep the ultrasonic sensor protected from water splashes.
- The pump output is simulated in firmware. No physical pump or mains-powered equipment is connected.

## 6. Implementation Notes

The system uses the HC-SR04 to measure the distance between the sensor and the water surface.

The measured distance is converted into water depth and a percentage based on the calibrated measurement range.

The Arduino processes the readings and controls the LCD, LEDs, buzzer, simulated pump state and servo position.