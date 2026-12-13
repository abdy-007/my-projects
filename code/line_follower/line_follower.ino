// Line follower with PD control
// Restored in 2026 from memory; the original 2024 competition code was lost.
// Not tested on hardware yet.
//
// 5 analog IR sensors, A0 = leftmost ... A4 = rightmost
// Motor driver inputs: front = forward, back = backward on each side

int ir[5] = {A0, A1, A2, A3, A4};  // IR sensor pins, left to right
int irValues[5];                   // raw readings, 0..1023
int irMin[5], irMax[5];            // calibration limits
int irNorm[5];                     // 0 = floor, 1000 = line

// Set to false if the line gives LOWER readings than the floor
// (check the raw values in the Serial Monitor with DEBUG = true)
const bool LINE_READS_HIGH = true;

int rightFrontMotorPin = 9;
int rightBackMotorPin = 10;
int leftFrontMotorPin = 5;
int leftBackMotorPin = 6;

int baseSpeed = 150;  // PWM on a straight line (0..255)
int maxSpeed = 255;

float desiredPosition = 2.0;  // centre sensor
float position = 2.0;         // 0.0 = line under A0 ... 4.0 = line under A4
float KP = 40.0;              // error is in sensor units (-2..+2)
float KD = 20.0;

float error = 0;
float lastError = 0;
float motorSpeed = 0;  // steering correction from PD

const bool DEBUG = false;  // true = print values (slows the loop)
unsigned long lastPrint = 0;

// Function declarations (needed if the file is ever compiled as .cpp)
void ReadSensors();
void calibrate();
float readPosition();
void move(int rf, int rb, int lf, int lb);
void printDebug(int leftSpeed, int rightSpeed);

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 5; i++) {
    pinMode(ir[i], INPUT);
  }
  pinMode(rightFrontMotorPin, OUTPUT);
  pinMode(rightBackMotorPin, OUTPUT);
  pinMode(leftFrontMotorPin, OUTPUT);
  pinMode(leftBackMotorPin, OUTPUT);

  move(0, 0, 0, 0);
  calibrate();  // slide the robot across the line for 3 seconds
  delay(1000);
}

void loop() {
  ReadSensors();
  position = readPosition();

  error = position - desiredPosition;
  motorSpeed = KP * error + KD * (error - lastError);
  lastError = error;

  // Line to the right (error > 0): left wheel faster, right wheel slower.
  // If the robot steers AWAY from the line, swap the + and - here.
  int leftMotorSpeed = constrain(baseSpeed + motorSpeed, 0, maxSpeed);
  int rightMotorSpeed = constrain(baseSpeed - motorSpeed, 0, maxSpeed);

  move(rightMotorSpeed, 0, leftMotorSpeed, 0);

  if (DEBUG && millis() - lastPrint > 100) {
    lastPrint = millis();
    printDebug(leftMotorSpeed, rightMotorSpeed);
  }
}

void ReadSensors() {
  for (int i = 0; i < 5; i++) {
    irValues[i] = analogRead(ir[i]);
  }
}

void calibrate() {
  for (int i = 0; i < 5; i++) {
    irMin[i] = 1023;
    irMax[i] = 0;
  }
  unsigned long start = millis();
  while (millis() - start < 3000) {
    ReadSensors();
    for (int i = 0; i < 5; i++) {
      if (irValues[i] < irMin[i]) irMin[i] = irValues[i];
      if (irValues[i] > irMax[i]) irMax[i] = irValues[i];
    }
  }
}

float readPosition() {
  long weighted = 0;
  long sum = 0;
  bool onLine = false;

  for (int i = 0; i < 5; i++) {
    int range = irMax[i] - irMin[i];
    if (range < 1) range = 1;
    long v = (long)(irValues[i] - irMin[i]) * 1000 / range;
    v = constrain(v, 0, 1000);
    if (!LINE_READS_HIGH) v = 1000 - v;
    irNorm[i] = v;

    if (v > 200) onLine = true;   // this sensor clearly sees the line
    if (v > 50) {                 // ignore floor noise
      weighted += v * i;
      sum += v;
    }
  }

  // Line lost: turn hard toward the side where it was last seen
  if (!onLine || sum == 0) {
    return (position > desiredPosition) ? 4.0 : 0.0;
  }
  return (float)weighted / sum;
}

void move(int rf, int rb, int lf, int lb) {
  // analogWrite = PWM speed 0..255 (digitalWrite is only on/off)
  analogWrite(rightFrontMotorPin, rf);
  analogWrite(rightBackMotorPin, rb);
  analogWrite(leftFrontMotorPin, lf);
  analogWrite(leftBackMotorPin, lb);
}

void printDebug(int leftSpeed, int rightSpeed) {
  Serial.print("raw: ");
  for (int i = 0; i < 5; i++) {
    Serial.print(irValues[i]);
    Serial.print(i < 4 ? ", " : "  ");
  }
  Serial.print("pos: ");
  Serial.print(position, 2);
  Serial.print("  err: ");
  Serial.print(error, 2);
  Serial.print("  L/R: ");
  Serial.print(leftSpeed);
  Serial.print("/");
  Serial.println(rightSpeed);
}
