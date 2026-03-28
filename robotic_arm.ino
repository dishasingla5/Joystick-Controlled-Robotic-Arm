#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// Joystick pins
const int joy1_X = A0;
const int joy1_Y = A1;
const int joy2_X = A2;
const int joy2_Y = A3;

// Positional servo limits
const int servoMin = 150;
const int servoMax = 600;

// Continuous rotation servo neutral value (calibrated)
int contNeutral = 350;
const int contRange = 175; // full speed range

// Deadzone for joystick
const int deadzone = 50;

// ---- Mapping Functions ----
int mapWithDeadzone(int val, int center, int dz, int minOut, int maxOut) {
  if (abs(val - center) <= dz) {
    return (minOut + maxOut) / 2; // stay centered
  } else {
    int output = map(val, 0, 1023, minOut, maxOut);
    return constrain(output, minOut, maxOut); // safety
  }
}

int mapContinuous(int val, int center, int dz) {
  if (abs(val - center) <= dz) {
    return contNeutral; // stop
  } else if (val > center) { // forward
    int output = map(val, center + dz, 1023, contNeutral, contNeutral + contRange);
    return constrain(output, contNeutral, contNeutral + contRange);
  } else { // reverse
    int output = map(val, 0, center - dz, contNeutral - contRange, contNeutral);
    return constrain(output, contNeutral - contRange, contNeutral);
  }
}

// ---- Setup ----
void setup() {
  Serial.begin(9600);
  pwm.begin();
  pwm.setPWMFreq(50); // 50Hz for servos
  delay(10);
}

// ---- Main Loop ----
void loop() {
  // Read joystick values
  int baseVal     = analogRead(joy1_X);
  int shoulderVal = analogRead(joy1_Y);
  int elbowVal    = analogRead(joy2_X);
  int gripperVal  = analogRead(joy2_Y);

  // Map joystick → servo outputs
  int basePulse     = mapContinuous(baseVal, 512, deadzone); 
  int shoulderPulse = mapWithDeadzone(shoulderVal, 512, deadzone, servoMin, servoMax);
  int elbowPulse    = mapContinuous(elbowVal, 512, deadzone);

  // Gripper logic (only closes on forward push)
  int gripperPulse = contNeutral;
  if (gripperVal > (512 + deadzone)) {
    gripperPulse = map(gripperVal, 512 + deadzone, 1023,
                       contNeutral, contNeutral - contRange);
    gripperPulse = constrain(gripperPulse, contNeutral - contRange, contNeutral);
  }

  // Send pulses to PCA9685 channels
  pwm.setPWM(0, 0, gripperPulse);   // Gripper
  pwm.setPWM(1, 0, shoulderPulse);  // Shoulder
  pwm.setPWM(2, 0, elbowPulse);     // Elbow
  pwm.setPWM(3, 0, basePulse);      // Base

  // Debugging output
  Serial.print("Base: "); Serial.print(basePulse);
  Serial.print(" | Shoulder: "); Serial.print(shoulderPulse);
  Serial.print(" | Elbow: "); Serial.print(elbowPulse);
  Serial.print(" | Gripper: "); Serial.println(gripperPulse);

  delay(100); // keep original (safe)
}