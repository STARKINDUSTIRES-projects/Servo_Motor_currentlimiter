#include <Wire.h>
#include <INA226.h>
#include <Servo.h>

INA226 ina(0x44);

Servo servo1;
Servo servo2;

// Pin configuration
const int servoPin1 = 5;
const int servoPin2 = 6;

// Servo configuration
int currentAngle = 40;
int targetAngle = 40;

const int stepSize = 2;
const int stepDelay = 30;

// Current configuration
const float currentLimit = 0.8;

// Change according to your shunt resistor
const float shuntResistance = 0.1;  // 2 milliohm
const float maxCurrent = 0.8;

float current = 0;
float voltage = 0;
float power = 0;

bool overload = false;

unsigned long lastStep = 0;
unsigned long lastPrint = 0;

void setup() {

  Serial.begin(115200);
  Serial.setTimeout(100);

  Wire.begin();

  // Initialize INA226
  if (!ina.begin()) {
    Serial.println("INA226 not detected!");
    while (1) {
      delay(100);
    }
  }

  // Current sensor calibration
  int error = ina.setMaxCurrentShunt(
    maxCurrent, shuntResistance
  );

  if (error != 0) {
    Serial.println("INA226 calibration failed!");
    while (1) {
      delay(100);
    }
  }

  // Fast current measurement
  ina.setAverage(1);

  // Initialize servos
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);

  servo1.write(40);
  servo2.write(40);

  delay(500);

  Serial.println("System Ready");
  Serial.println("Enter angle (0-180):");
}

void loop() {

  // Read INA226 sensor
  current = -1*(ina.getCurrent());
  voltage = ina.getBusVoltage();
  power = voltage * current;

  // Read serial command
  if (Serial.available() > 0) {

    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() > 0 &&
        input.length() <= 3 &&
        input.toInt() >= 0 &&
        input.toInt() <= 180 &&
        (input == "0" || input.toInt() > 0)) {

      int receivedAngle = input.toInt();

      if (current < currentLimit) {

        targetAngle = receivedAngle;
        overload = false;

        Serial.print("Target Angle: ");
        Serial.println(targetAngle);

      } else {
        Serial.println("Current too high!");
      }
    }
  }

  // Overcurrent protection
  if (current >= currentLimit && !overload) {

  overload = true;

  // Stop at the current angle
  targetAngle = currentAngle;

  // Hold both servos at the overload angle
  servo1.write(currentAngle);
  servo2.write(currentAngle);

  Serial.println("OVERLOAD! Movement stopped.");

  Serial.print("Stopped Angle: ");
  Serial.println(currentAngle);

  Serial.print("Overload Current: ");
  Serial.print(current, 3);
  Serial.println(" A");
}

  // Move both servos in 2-degree steps
  if (!overload &&
      currentAngle != targetAngle &&
      millis() - lastStep >= stepDelay) {

    lastStep = millis();

    if (targetAngle > currentAngle) {

      currentAngle += stepSize;

      if (currentAngle > targetAngle)
        currentAngle = targetAngle;

    } else {

      currentAngle -= stepSize;

      if (currentAngle < targetAngle)
        currentAngle = targetAngle;
    }

    servo1.write(currentAngle);
    servo2.write(currentAngle);
  }

  // Display readings
  if (millis() - lastPrint >= 250) {

    lastPrint = millis();

    Serial.print("Angle: ");
    Serial.print(currentAngle);

    Serial.print(" | Current: ");
    Serial.print(current, 3);
    Serial.print(" A");

    Serial.print(" | Voltage: ");
    Serial.print(voltage, 2);
    Serial.print(" V");

    Serial.print(" | Power: ");
    Serial.print(power, 2);
    Serial.print(" W");

    Serial.print(" | Status: ");
    Serial.println(overload ? "OVERLOAD" : "NORMAL");
  }
}