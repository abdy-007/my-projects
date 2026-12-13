// Bluetooth RC Car
// Restored version (2026): rewritten from the project description because the
// original code was lost. Not tested on hardware yet.
//
// Hardware: Arduino Uno, HC-05 Bluetooth module, L298N motor driver,
// four TT geared motors (two per side), separate battery for the motors.
// Control: RoboRemo Android app. Each button sends a short text command
// on press and "s" on release; a slider sends "v <0..255>" for speed.
//   f = forward, b = backward, l = left, r = right, s = stop

#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11);   // RX, TX  (HC-05 TX -> 10, HC-05 RX -> 11 through a divider)

const int rightFrontMotorPin = 3;
const int rightBackMotorPin = 5;
const int leftFrontMotorPin = 6;
const int leftBackMotorPin = 9;

int speed = 200;
char line[16];
int lineLen = 0;

// Function declarations
void handleCommand(const char* cmd);
void drive(int left, int right);
void move(int rf, int rb, int lf, int lb);

void setup() {
  Serial.begin(9600);
  bt.begin(9600);            // HC-05 default baud rate
  pinMode(rightFrontMotorPin, OUTPUT);
  pinMode(rightBackMotorPin, OUTPUT);
  pinMode(leftFrontMotorPin, OUTPUT);
  pinMode(leftBackMotorPin, OUTPUT);
  drive(0, 0);
}

void loop() {
  while (bt.available()) {
    char c = bt.read();
    if (c == '\n' || c == '\r') {
      if (lineLen > 0) {
        line[lineLen] = '\0';
        handleCommand(line);
        lineLen = 0;
      }
    } else if (lineLen < (int)sizeof(line) - 1) {
      line[lineLen++] = c;
    }
  }
}

void handleCommand(const char* cmd) {
  Serial.println(cmd);
  switch (cmd[0]) {
    case 'f': drive(speed, speed); break;
    case 'b': drive(-speed, -speed); break;
    case 'l': drive(-speed, speed); break;   // spin left in place
    case 'r': drive(speed, -speed); break;   // spin right in place
    case 's': drive(0, 0); break;
    case 'v': speed = constrain(atoi(cmd + 1), 0, 255); break;
  }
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
