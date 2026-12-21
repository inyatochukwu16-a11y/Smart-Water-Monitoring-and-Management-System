#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// =====================================
// COMPONENT CONFIGURATION
// =====================================

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo waterValve;

// Pin configuration
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

const int GREEN_LED = 4;
const int RED_LED = 5;
const int BUZZER = 7;

const int SERVO_PIN = 6;

// =====================================
// WATER LEVEL CALIBRATION
// =====================================

const float EMPTY_DISTANCE = 8.28;
const float FULL_DISTANCE = 3.00;

// Water thresholds
const float LOW_THRESHOLD = 30.0;
const float HIGH_THRESHOLD = 80.0;

// =====================================
// SYSTEM VARIABLES
// =====================================

bool pumpState = false;

const int NUMBER_OF_READINGS = 5;

// Servo positions
const int VALVE_OPEN = 90;
const int VALVE_CLOSED = 0;

// =====================================
// LCD DISPLAY FUNCTION
// =====================================

void displayLine(int row, String message) {

  lcd.setCursor(0, row);
  lcd.print(message);

  for (int i = message.length(); i < 16; i++) {
    lcd.print(" ");
  }
}

// =====================================
// ULTRASONIC SENSOR
// =====================================

float measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// =====================================
// SENSOR ERROR HANDLING
// =====================================

void sensorError() {

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  noTone(BUZZER);

  pumpState = false;

  // Close simulated water inlet valve
  waterValve.write(VALVE_CLOSED);

  displayLine(0, "SENSOR ERROR");
  displayLine(1, "P:OFF V:CLOSED");

  Serial.println("============================");
  Serial.println("SENSOR ERROR");
  Serial.println("PUMP: OFF (SIMULATED)");
  Serial.println("VALVE: CLOSED");
  Serial.println("============================");

  delay(1000);
}

// =====================================
// PUMP CONTROL SIMULATION
// =====================================

void updatePump(float waterPercentage) {

  if (waterPercentage < LOW_THRESHOLD) {

    pumpState = true;

  }

  else if (waterPercentage >= HIGH_THRESHOLD) {

    pumpState = false;

  }

  // NORMAL condition:
  // Retain previous pump state.
}

// =====================================
// AUTOMATIC VALVE CONTROL
// =====================================

void updateValve(float waterPercentage) {

  if (waterPercentage < LOW_THRESHOLD) {

    waterValve.write(VALVE_OPEN);

  }

  else if (waterPercentage >= HIGH_THRESHOLD) {

    waterValve.write(VALVE_CLOSED);

  }

  // NORMAL condition:
  // Retain previous valve position.
}

// =====================================
// LED AND BUZZER CONTROL
// =====================================

void updateIndicators(float waterPercentage) {

  if (waterPercentage < LOW_THRESHOLD) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    tone(BUZZER, 1000);

  }

  else if (waterPercentage >= HIGH_THRESHOLD) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    tone(BUZZER, 1500);

  }

  else {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    noTone(BUZZER);

  }
}

// =====================================
// SYSTEM INITIALIZATION
// =====================================

void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Initialize servo
  waterValve.attach(SERVO_PIN);
  waterValve.write(VALVE_CLOSED);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  displayLine(0, "SMART WATER");
  displayLine(1, "MONITORING SYS");

  delay(2000);

  lcd.clear();

  Serial.println("============================");
  Serial.println("SMART WATER MONITORING");
  Serial.println("SYSTEM VERSION 4.0");
  Serial.println("============================");

  Serial.println("SERVO VALVE: CLOSED");
}

// =====================================
// MAIN PROGRAM
// =====================================

void loop() {

  int validReadings = 0;

  float totalDistance = 0;

  // Collect five sensor readings
  for (int i = 0; i < NUMBER_OF_READINGS; i++) {

    float distance = measureDistance();

    if (distance >= 2.0 && distance <= 400.0) {

      totalDistance += distance;

      validReadings++;

    }

    delay(60);
  }

  // Check sensor reliability
  if (validReadings < 3) {

    sensorError();

    return;
  }

  // Calculate average distance
  float averageDistance = totalDistance / validReadings;

  // Check calibrated measurement range
  if (averageDistance > EMPTY_DISTANCE + 0.5 ||
      averageDistance < FULL_DISTANCE) {

    sensorError();

    return;
  }

  // =====================================
  // WATER DEPTH CALCULATION
  // =====================================

  float waterDepth = EMPTY_DISTANCE - averageDistance;

  waterDepth = constrain(
    waterDepth,
    0.0,
    EMPTY_DISTANCE - FULL_DISTANCE
  );

  // =====================================
  // WATER LEVEL PERCENTAGE
  // =====================================

  float waterPercentage =
    (waterDepth / (EMPTY_DISTANCE - FULL_DISTANCE)) * 100.0;

  waterPercentage = constrain(waterPercentage, 0.0, 100.0);

  // =====================================
  // WATER STATUS CLASSIFICATION
  // =====================================

  String waterStatus;

  if (waterPercentage < LOW_THRESHOLD) {

    waterStatus = "LOW";

  }

  else if (waterPercentage >= HIGH_THRESHOLD) {

    waterStatus = "HIGH";

  }

  else {

    waterStatus = "NORMAL";

  }

  // =====================================
  // UPDATE SYSTEM COMPONENTS
  // =====================================

  updatePump(waterPercentage);

  updateIndicators(waterPercentage);

  updateValve(waterPercentage);

  // =====================================
  // LCD DISPLAY
  // =====================================

  String firstLine = "Level: " +
                     String(waterPercentage, 2) + "%";

  String secondLine = waterStatus + " P:" +
                      (pumpState ? "ON" : "OFF");

  displayLine(0, firstLine);

  displayLine(1, secondLine);

  // =====================================
  // SERIAL MONITOR OUTPUT
  // =====================================

  Serial.println("============================");

  Serial.print("RAW DISTANCE: ");
  Serial.print(averageDistance);
  Serial.println(" cm");

  Serial.print("WATER DEPTH: ");
  Serial.print(waterDepth);
  Serial.println(" cm");

  Serial.print("WATER LEVEL: ");
  Serial.print(waterPercentage);
  Serial.println("%");

  Serial.print("WATER STATUS: ");
  Serial.println(waterStatus);

  Serial.print("PUMP STATUS: ");
  Serial.println(
    pumpState ? "ON (SIMULATED)" : "OFF (SIMULATED)"
  );

  Serial.print("VALVE STATUS: ");

  if (waterPercentage < LOW_THRESHOLD) {

    Serial.println("OPEN - 90 DEGREES");

  }

  else if (waterPercentage >= HIGH_THRESHOLD) {

    Serial.println("CLOSED - 0 DEGREES");

  }

  else {

    Serial.println("RETAINING PREVIOUS POSITION");

  }

  Serial.println("============================");

  delay(1000);
}