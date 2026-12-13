// FlySky RC Car
// Restored version (2026): rewritten from the project description because the
// original code was lost. Not tested on hardware yet.
//
// Hardware: Arduino Uno, FlySky transmitter and receiver (e.g. FS-iA6),
// L298N motor driver, four TT geared motors, separate battery for the motors.
// The receiver outputs one PWM pulse per channel (1000..2000 us, 1500 = centre).
// Pulses are measured with interrupts, so the loop never waits on pulseIn().

const int CH_STEER_PIN = 2;      // receiver CH1 (interrupt pin)
const int CH_THROTTLE_PIN = 3;   // receiver CH2 (interrupt pin)

const int rightFrontMotorPin = 5;
const int rightBackMotorPin = 6;
const int leftFrontMotorPin = 9;
const int leftBackMotorPin = 10;

const int DEADBAND_US = 40;              // ignore small stick movements
const unsigned long FAILSAFE_MS = 100;   // no signal this long = stop

volatile unsigned long steerRise = 0, throttleRise = 0;
volatile int steerUs = 1500, throttleUs = 1500;
volatile unsigned long lastPulseMs = 0;

// Function declarations
void steerISR();
void throttleISR();
int stickToSpeed(int us);
void drive(int left, int right);
void move(int rf, int rb, int lf, int lb);

void setup() {
  pinMode(CH_STEER_PIN, INPUT);
  pinMode(CH_THROTTLE_PIN, INPUT);
  pinMode(rightFrontMotorPin, OUTPUT);
  pinMode(rightBackMotorPin, OUTPUT);
  pinMode(leftFrontMotorPin, OUTPUT);
  pinMode(leftBackMotorPin, OUTPUT);
  drive(0, 0);
  attachInterrupt(digitalPinToInterrupt(CH_STEER_PIN), steerISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(CH_THROTTLE_PIN), throttleISR, CHANGE);
}

void loop() {
  noInterrupts();
  int s = steerUs, t = throttleUs;
  unsigned long last = lastPulseMs;
  interrupts();

  if (millis() - last > FAILSAFE_MS) {   // transmitter off or out of range
    drive(0, 0);
    return;
  }

  int throttle = stickToSpeed(t);   // -255..255
  int steer = stickToSpeed(s);      // -255..255, positive = right
  // Arcade mixing: steering adds to one side and subtracts from the other
  drive(throttle + steer, throttle - steer);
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

int stickToSpeed(int us) {
  int offset = us - 1500;
  if (abs(offset) < DEADBAND_US) return 0;
  return constrain(map(offset, -500, 500, -255, 255), -255, 255);
}

// Signed speeds: positive = forward, negative = backward
void drive(int left, int right) {
  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);
  move(right > 0 ? right : 0, right < 0 ? -right : 0,
       left > 0 ? left : 0, left < 0 ? -left : 0);
}

void move(int rf, int rb, int lf, int lb) {
  analogWrite(rightFrontMotorPin, rf);
  analogWrite(rightBackMotorPin, rb);
  analogWrite(leftFrontMotorPin, lf);
  analogWrite(leftBackMotorPin, lb);
}
