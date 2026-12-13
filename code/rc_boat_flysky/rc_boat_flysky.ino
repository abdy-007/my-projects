// FlySky RC Boat
// Restored version (2026): rewritten from the project description because the
// original code was lost. Not tested on hardware yet.
//
// Hardware: Arduino Uno, FlySky transmitter and receiver, steering servo
// (rudder), DC motor with a 3D-printed propeller driven through an H-bridge.
// CH1 steers the rudder, CH2 sets motor speed and direction.
// Note: the Servo library disables PWM on pins 9 and 10, so the motor uses 5 and 6.

#include <Servo.h>

const int CH_STEER_PIN = 2;      // receiver CH1 (interrupt pin)
const int CH_THROTTLE_PIN = 3;   // receiver CH2 (interrupt pin)
const int RUDDER_PIN = 9;
const int MOTOR_FWD_PIN = 5;
const int MOTOR_REV_PIN = 6;

const int RUDDER_CENTER = 90;
const int RUDDER_MAX_DEFLECTION = 35;    // degrees each way
const int DEADBAND_US = 40;
const unsigned long FAILSAFE_MS = 100;
const int MAX_REVERSE = 150;             // reverse is weaker for safety

Servo rudder;

volatile unsigned long steerRise = 0, throttleRise = 0;
volatile int steerUs = 1500, throttleUs = 1500;
volatile unsigned long lastPulseMs = 0;

// Function declarations
void steerISR();
void throttleISR();
void setMotor(int speed);

void setup() {
  pinMode(CH_STEER_PIN, INPUT);
  pinMode(CH_THROTTLE_PIN, INPUT);
  pinMode(MOTOR_FWD_PIN, OUTPUT);
  pinMode(MOTOR_REV_PIN, OUTPUT);
  rudder.attach(RUDDER_PIN);
  rudder.write(RUDDER_CENTER);
  setMotor(0);
  attachInterrupt(digitalPinToInterrupt(CH_STEER_PIN), steerISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(CH_THROTTLE_PIN), throttleISR, CHANGE);
}

void loop() {
  noInterrupts();
  int s = steerUs, t = throttleUs;
  unsigned long last = lastPulseMs;
  interrupts();

  if (millis() - last > FAILSAFE_MS) {   // signal lost: stop and straighten
    setMotor(0);
    rudder.write(RUDDER_CENTER);
    return;
  }

  int steerOffset = s - 1500;
  if (abs(steerOffset) < DEADBAND_US) steerOffset = 0;
  int angle = RUDDER_CENTER + map(steerOffset, -500, 500,
                                  -RUDDER_MAX_DEFLECTION, RUDDER_MAX_DEFLECTION);
  rudder.write(constrain(angle, RUDDER_CENTER - RUDDER_MAX_DEFLECTION,
                         RUDDER_CENTER + RUDDER_MAX_DEFLECTION));

  int throttleOffset = t - 1500;
  if (abs(throttleOffset) < DEADBAND_US) throttleOffset = 0;
  int speed = map(throttleOffset, -500, 500, -255, 255);
  setMotor(constrain(speed, -MAX_REVERSE, 255));
}

void steerISR() {
  if (digitalRead(CH_STEER_PIN)) {
    steerRise = micros();
  } else {
    int w = micros() - steerRise;
    if (w > 900 && w < 2100) { steerUs = w; lastPulseMs = millis(); }
  }
}

void throttleISR() {
  if (digitalRead(CH_THROTTLE_PIN)) {
    throttleRise = micros();
  } else {
    int w = micros() - throttleRise;
    if (w > 900 && w < 2100) { throttleUs = w; lastPulseMs = millis(); }
  }
}

// speed: -255 (full reverse) .. 255 (full forward)
void setMotor(int speed) {
  analogWrite(MOTOR_FWD_PIN, speed > 0 ? speed : 0);
  analogWrite(MOTOR_REV_PIN, speed < 0 ? -speed : 0);
}
