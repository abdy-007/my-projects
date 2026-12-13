// Maze Solver
// Restored version (2026): rewritten from the project description because the
// original code was lost. Not tested on hardware yet.
//
// Hardware: Arduino Uno, three HC-SR04 ultrasonic sensors (left, front, right),
// L298N motor driver.
// Strategy: PID keeps the robot centred between the walls; at junctions it
// follows the left-hand rule (left if open, else straight, else right, else U-turn).

// ---------- Pins ----------
const int TRIG_L = 2,  ECHO_L = 3;
const int TRIG_F = 4,  ECHO_F = 7;
const int TRIG_R = 8,  ECHO_R = 12;

const int rightFrontMotorPin = 9;
const int rightBackMotorPin = 10;
const int leftFrontMotorPin = 5;
const int leftBackMotorPin = 6;

// ---------- Tuning ----------
const int BASE_SPEED = 140;
const int TURN_SPEED = 150;
const float KP = 6.0;
const float KD = 4.0;
const float KI = 0.0;          // usually not needed

const int WALL_CM = 20;        // farther than this on a side = opening
const int SIDE_TARGET_CM = 10; // distance kept from the left wall when the right is open
const int FRONT_STOP_CM = 12;  // wall ahead closer than this = must turn
const unsigned long TURN_90_MS = 380;   // time for a 90 degree turn in place
const unsigned long CLEAR_MS = 250;     // drive forward into a new corridor

float lastError = 0;
float integral = 0;

// Function declarations
int readCm(int trig, int echo);
void turnLeft90();
void turnRight90();
void forwardFor(unsigned long ms);
void drive(int left, int right);
void move(int rf, int rb, int lf, int lb);

void setup() {
  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);
  pinMode(rightFrontMotorPin, OUTPUT);
  pinMode(rightBackMotorPin, OUTPUT);
  pinMode(leftFrontMotorPin, OUTPUT);
  pinMode(leftBackMotorPin, OUTPUT);
  drive(0, 0);
  delay(2000);
}

void loop() {
  int left = readCm(TRIG_L, ECHO_L);
  int front = readCm(TRIG_F, ECHO_F);
  int right = readCm(TRIG_R, ECHO_R);

  bool leftOpen = left > WALL_CM;
  bool frontOpen = front > FRONT_STOP_CM;
  bool rightOpen = right > WALL_CM;

  // Left-hand rule at junctions and dead ends
  if (leftOpen) {
    forwardFor(CLEAR_MS);   // move the robot's centre into the junction first
    turnLeft90();
    forwardFor(CLEAR_MS);
    lastError = 0; integral = 0;
    return;
  }
  if (!frontOpen) {
    drive(0, 0);
    if (rightOpen) {
      turnRight90();
    } else {
      turnRight90();        // dead end: U-turn
      turnRight90();
    }
    lastError = 0; integral = 0;
    return;
  }

  // Corridor: PID keeps equal distance to both walls
  float error = (float)(right - left);         // > 0: closer to the left wall
  if (rightOpen) error = SIDE_TARGET_CM - left;  // no right wall: follow the left one
  integral = constrain(integral + error, -100, 100);
  float correction = KP * error + KI * integral + KD * (error - lastError);
  lastError = error;

  drive(BASE_SPEED + correction, BASE_SPEED - correction);
}

int readCm(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long us = pulseIn(echo, HIGH, 12000);  // timeout ~2 m
  if (us == 0) return 200;                        // nothing in range
  return us / 58;
}

void turnLeft90() {
  drive(-TURN_SPEED, TURN_SPEED);
  delay(TURN_90_MS);
  drive(0, 0);
  delay(50);
}

void turnRight90() {
  drive(TURN_SPEED, -TURN_SPEED);
  delay(TURN_90_MS);
  drive(0, 0);
  delay(50);
}

void forwardFor(unsigned long ms) {
  drive(BASE_SPEED, BASE_SPEED);
  delay(ms);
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
