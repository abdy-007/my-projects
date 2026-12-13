// Bluetooth Competition Catamaran
// Restored version (2026): rewritten from the project description because the
// original code was lost. Not tested on hardware yet.
//
// Hardware: Arduino Uno, HC-05 Bluetooth module, one DC motor and propeller
// in each hull, driven through an L298N. Steering by differential thrust.
// Control: RoboRemo app, buttons send a command on press and "s" on release:
//   f = forward, b = backward, l = left, r = right, s = stop, v <0..255> = speed
// Safety: the HC-05 STATE pin goes LOW when the phone disconnects,
// and the boat then stops instead of sailing away.

#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11);       // RX, TX
const int BT_STATE_PIN = 4;      // HC-05 STATE: HIGH while connected

const int rightFwdPin = 3;
const int rightRevPin = 5;
const int leftFwdPin = 6;
const int leftRevPin = 9;

int speed = 255;
const int TURN_INNER_PERCENT = 30;   // inner hull runs at 30% in a turn
char line[16];
int lineLen = 0;

// Function declarations
void handleCommand(const char* cmd);
void thrust(int left, int right);

void setup() {
  bt.begin(9600);
  pinMode(BT_STATE_PIN, INPUT);
  pinMode(rightFwdPin, OUTPUT);
  pinMode(rightRevPin, OUTPUT);
  pinMode(leftFwdPin, OUTPUT);
  pinMode(leftRevPin, OUTPUT);
  thrust(0, 0);
}

void loop() {
  if (digitalRead(BT_STATE_PIN) == LOW) {   // connection lost
    thrust(0, 0);
    lineLen = 0;
    return;
  }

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
  int inner = speed * TURN_INNER_PERCENT / 100;
  switch (cmd[0]) {
    case 'f': thrust(speed, speed); break;
    case 'b': thrust(-speed, -speed); break;
    case 'l': thrust(inner, speed); break;     // wide turn keeps speed up
    case 'r': thrust(speed, inner); break;
    case 's': thrust(0, 0); break;
    case 'v': speed = constrain(atoi(cmd + 1), 0, 255); break;
  }
}

// Signed thrust per hull: positive = forward
void thrust(int left, int right) {
  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);
  analogWrite(leftFwdPin, left > 0 ? left : 0);
  analogWrite(leftRevPin, left < 0 ? -left : 0);
  analogWrite(rightFwdPin, right > 0 ? right : 0);
  analogWrite(rightRevPin, right < 0 ? -right : 0);
}
