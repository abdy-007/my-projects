// Autonomous Sumo Bot
// Restored in 2026 from memory. The original 2022 version was built in mBlock
// and was too slow and heavy to run from it; this is a rewrite in plain C++.
// Not tested on hardware yet.
//
// Hardware: Arduino Uno/Nano, HC-SR04 ultrasonic sensor on an SG90 servo
// ("radar"), L298N motor driver, optional IR edge sensors at the front.
//
// Note: the Servo library disables PWM on pins 9 and 10 (Timer1),
// so the motors use PWM pins 3, 5, 6 and 11 and the servo uses pin 9.

#include <Servo.h>

// ---------- Pins ----------
const int TRIG_PIN = 7;
const int ECHO_PIN = 8;
const int SERVO_PIN = 9;

const int rightFrontMotorPin = 3;   // right wheel forward
const int rightBackMotorPin = 5;    // right wheel backward
const int leftFrontMotorPin = 6;    // left wheel forward
const int leftBackMotorPin = 11;    // left wheel backward

const bool USE_EDGE_SENSORS = false;  // true if IR edge sensors are fitted
const int edgeLeftPin = A0;
const int edgeRightPin = A1;
const int EDGE_THRESHOLD = 500;
const bool EDGE_READS_LOW = true;     // many IR modules read LOW on the white border

// ---------- Radar ----------
const int SERVO_CENTER = 90;          // servo angle pointing straight ahead
const int SWEEP_MIN = 30;
const int SWEEP_MAX = 150;
const int SWEEP_STEP = 10;
const int TRACK_WINDOW = 20;          // +/- degrees scanned around a locked target
const unsigned long SERVO_SETTLE_MS = 25;  // time for the servo to reach the next step
const bool SERVO_LEFT_IS_HIGH = true; // angle > 90 points to the robot's left

const int DETECT_CM = 60;             // closer than this = opponent
const int ATTACK_CM = 25;             // close and straight ahead = full push
const int CENTER_TOLERANCE = 15;      // degrees from centre counted as "ahead"
const unsigned long LOST_MS = 400;    // no echo for this long = search again

// ---------- Speeds (PWM 0..255) ----------
const int SEARCH_TURN = 120;
const int TRACK_SPEED = 170;
const int ATTACK_SPEED = 255;
const unsigned long START_DELAY_MS = 5000;  // sumo start rule: wait 5 s

Servo radar;

enum State { SEARCH, TRACK, ATTACK, ESCAPE };
State state = SEARCH;

int servoAngle = SERVO_CENTER;
int sweepDir = 1;
unsigned long lastServoMove = 0;

int targetAngle = SERVO_CENTER;
int targetDistance = 999;
unsigned long lastSeen = 0;
bool everSeen = false;
int lastSide = 1;                     // +1 = right, -1 = left

unsigned long escapeStart = 0;
int escapeTurnDir = 1;                // +1 = turn right, -1 = turn left

// Function declarations
int readDistanceCm();
void updateRadar(unsigned long now);
void handleEscape(unsigned long now);
bool isEdge(int pin);
void drive(int left, int right);
void move(int rf, int rb, int lf, int lb);

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(rightFrontMotorPin, OUTPUT);
  pinMode(rightBackMotorPin, OUTPUT);
  pinMode(leftFrontMotorPin, OUTPUT);
  pinMode(leftBackMotorPin, OUTPUT);

  radar.attach(SERVO_PIN);
  radar.write(SERVO_CENTER);
  drive(0, 0);
  delay(START_DELAY_MS);
}

void loop() {
  unsigned long now = millis();

  // 1. Edge of the ring has top priority
  if (USE_EDGE_SENSORS && state != ESCAPE) {
    bool left = isEdge(edgeLeftPin);
    bool right = isEdge(edgeRightPin);
    if (left || right) {
      state = ESCAPE;
      escapeStart = now;
      escapeTurnDir = left ? 1 : -1;  // edge on the left -> turn right
    }
  }
  if (state == ESCAPE) {
    handleEscape(now);
    return;
  }

  // 2. Radar: one servo step and one measurement at a time, never blocking
  updateRadar(now);

  // 3. Decide what to do
  bool targetKnown = everSeen && (now - lastSeen < LOST_MS);
  if (!targetKnown) {
    state = SEARCH;
    drive(SEARCH_TURN * lastSide, -SEARCH_TURN * lastSide);  // spin toward last seen side
    return;
  }

  int offset = targetAngle - SERVO_CENTER;
  bool onLeft = SERVO_LEFT_IS_HIGH ? (offset > 0) : (offset < 0);
  lastSide = onLeft ? -1 : 1;

  if (abs(offset) <= CENTER_TOLERANCE) {
    if (targetDistance <= ATTACK_CM) {
      state = ATTACK;
      drive(ATTACK_SPEED, ATTACK_SPEED);
    } else {
      state = TRACK;
      drive(TRACK_SPEED, TRACK_SPEED);
    }
  } else {
    // Arc toward the target: the further off-centre, the sharper the turn
    state = TRACK;
    int k = map(min(abs(offset), 60), 0, 60, 0, TRACK_SPEED);
    if (onLeft) drive(TRACK_SPEED - k, TRACK_SPEED);
    else drive(TRACK_SPEED, TRACK_SPEED - k);
  }
}

int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  // Timeout of ~100 cm. Without it pulseIn() can block for a whole second.
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 6000);
  if (us == 0) return 999;
  return us / 58;
}

void updateRadar(unsigned long now) {
  if (now - lastServoMove < SERVO_SETTLE_MS) return;

  // The servo has settled: measure at the current angle
  int d = readDistanceCm();
  if (d < DETECT_CM) {
    targetAngle = servoAngle;
    targetDistance = d;
    lastSeen = now;
    everSeen = true;
  }

  // Choose the next angle: narrow window around a locked target, otherwise full sweep
  bool locked = everSeen && (now - lastSeen < LOST_MS);
  int lo = locked ? max(SWEEP_MIN, targetAngle - TRACK_WINDOW) : SWEEP_MIN;
  int hi = locked ? min(SWEEP_MAX, targetAngle + TRACK_WINDOW) : SWEEP_MAX;

  servoAngle += sweepDir * SWEEP_STEP;
  if (servoAngle >= hi) { servoAngle = hi; sweepDir = -1; }
  if (servoAngle <= lo) { servoAngle = lo; sweepDir = 1; }

  radar.write(servoAngle);
  lastServoMove = now;
}

void handleEscape(unsigned long now) {
  unsigned long t = now - escapeStart;
  if (t < 300) {
    drive(-255, -255);                                      // back away from the edge
  } else if (t < 550) {
    drive(200 * escapeTurnDir, -200 * escapeTurnDir);       // turn toward the centre
  } else {
    state = SEARCH;
  }
}

bool isEdge(int pin) {
  int v = analogRead(pin);
  return EDGE_READS_LOW ? (v < EDGE_THRESHOLD) : (v > EDGE_THRESHOLD);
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
