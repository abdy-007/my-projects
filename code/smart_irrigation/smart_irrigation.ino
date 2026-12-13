// Smart Irrigation System
// Restored version (2026): rewritten from the project description because the
// original code was lost. Not tested on hardware yet.
//
// Hardware: Arduino Mega, capacitive or resistive soil-moisture sensor,
// small water pump switched by a relay or MOSFET, 16x2 LCD (parallel), battery.
// Logic: water in short pulses when the soil is dry, then wait for the water
// to soak in before measuring again, so the plant is never flooded.

#include <LiquidCrystal.h>

// ---------- Pins ----------
const int SOIL_PIN = A0;
const int PUMP_PIN = 7;            // HIGH = pump on
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);  // RS, E, D4, D5, D6, D7

// ---------- Calibration (read the raw values in the Serial Monitor) ----------
const int RAW_DRY = 850;           // sensor in dry air / dry soil
const int RAW_WET = 400;           // sensor in a glass of water

// ---------- Watering rules ----------
const int DRY_PERCENT = 35;        // start watering below this
const int WET_PERCENT = 55;        // stop watering above this
const unsigned long PUMP_PULSE_MS = 4000;    // one watering pulse
const unsigned long SOAK_MS = 30000;         // wait after a pulse
const unsigned long MEASURE_EVERY_MS = 2000;

enum State { IDLE, PUMPING, SOAKING };
State state = IDLE;
unsigned long stateStart = 0;
unsigned long lastMeasure = 0;
int moisture = 0;
bool watering = false;             // inside a watering cycle (dry -> wet)

// Function declarations
int readMoisturePercent();
void setPump(bool on);
void showStatus();

void setup() {
  Serial.begin(9600);
  pinMode(PUMP_PIN, OUTPUT);
  setPump(false);
  lcd.begin(16, 2);
  lcd.print("Smart Irrigation");
  delay(1500);
  moisture = readMoisturePercent();
}

void loop() {
  unsigned long now = millis();

  if (now - lastMeasure >= MEASURE_EVERY_MS) {
    lastMeasure = now;
    moisture = readMoisturePercent();
    showStatus();
  }

  switch (state) {
    case IDLE:
      if (moisture < DRY_PERCENT) watering = true;
      if (watering && moisture < WET_PERCENT) {
        setPump(true);
        state = PUMPING;
        stateStart = now;
      } else {
        watering = false;
      }
      break;

    case PUMPING:
      if (now - stateStart >= PUMP_PULSE_MS) {
        setPump(false);
        state = SOAKING;
        stateStart = now;
      }
      break;

    case SOAKING:
      if (now - stateStart >= SOAK_MS) {
        state = IDLE;              // measure again and decide
      }
      break;
  }
}

int readMoisturePercent() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {   // average out sensor noise
    sum += analogRead(SOIL_PIN);
    delay(5);
  }
  int raw = sum / 10;
  Serial.print("raw: ");
  Serial.println(raw);
  int percent = map(raw, RAW_DRY, RAW_WET, 0, 100);
  return constrain(percent, 0, 100);
}

void setPump(bool on) {
  digitalWrite(PUMP_PIN, on ? HIGH : LOW);
}

void showStatus() {
  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  lcd.print(moisture);
  lcd.print("%   ");
  lcd.setCursor(0, 1);
  if (state == PUMPING)      lcd.print("Pump: ON        ");
  else if (state == SOAKING) lcd.print("Soaking...      ");
  else                       lcd.print("Pump: off       ");
}
