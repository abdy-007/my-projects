// Custom ARGB PC Controller
// Restored version (2026): rewritten from the project description because the
// original code was lost. Not tested on hardware yet.
//
// Hardware: Arduino Nano/Uno inside the PC, 5 V addressable (WS2812-type)
// fan lighting on one data pin. Power the LEDs from the PC's 5 V rail and
// connect all grounds together.
// Library: ALA (Arduino Light Animation) by bportaluri, which includes its own
// WS2812 driver.
//
// Control from a serial terminal over the COM port (115200 baud), one command per line:
//   mode <on|off|rainbow|cycle|fade|comet|glow|sparkle|fire|larson>
//   color <r> <g> <b>      e.g.  color 0 120 255
//   bright <0..255>
//   speed <ms>             animation period, smaller = faster
//   help

#include <AlaLedRgb.h>
#include <string.h>
#include <stdlib.h>

const int LED_PIN = 6;
const int NUM_LEDS = 24;          // e.g. two fans with 12 LEDs each

AlaLedRgb strip;

int animation = ALA_MOVINGGRADIENT;
long speedMs = 4000;
bool usePalette = true;
AlaPalette palette = alaPalRainbow;
AlaColor color(0x0078FF);

char line[40];
int lineLen = 0;

// Function declarations
void applyAnimation();
void handleCommand(char* cmd);
void printHelp();

void setup() {
  Serial.begin(115200);
  strip.initWS2812(NUM_LEDS, LED_PIN);
  strip.setBrightness(AlaColor(160, 160, 160));
  applyAnimation();
  printHelp();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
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
  strip.runAnimation();           // must run every loop, never block here
}

void applyAnimation() {
  if (usePalette) strip.setAnimation(animation, speedMs, palette);
  else strip.setAnimation(animation, speedMs, color);
}

void handleCommand(char* cmd) {
  char* word = strtok(cmd, " ");
  if (word == NULL) return;

  if (strcmp(word, "mode") == 0) {
    char* m = strtok(NULL, " ");
    if (m == NULL) return;
    usePalette = false;
    if (strcmp(m, "on") == 0)           animation = ALA_ON;
    else if (strcmp(m, "off") == 0)     animation = ALA_OFF;
    else if (strcmp(m, "glow") == 0)    animation = ALA_GLOW;
    else if (strcmp(m, "comet") == 0)   animation = ALA_COMET;
    else if (strcmp(m, "sparkle") == 0) animation = ALA_SPARKLE;
    else if (strcmp(m, "larson") == 0)  animation = ALA_LARSONSCANNER;
    else if (strcmp(m, "rainbow") == 0) { animation = ALA_MOVINGGRADIENT; usePalette = true; palette = alaPalRainbow; }
    else if (strcmp(m, "cycle") == 0)   { animation = ALA_CYCLECOLORS; usePalette = true; palette = alaPalRainbow; }
    else if (strcmp(m, "fade") == 0)    { animation = ALA_FADECOLORSLOOP; usePalette = true; palette = alaPalRgb; }
    else if (strcmp(m, "fire") == 0)    { animation = ALA_FIRE; usePalette = true; palette = alaPalFire; }
    else { Serial.println("Unknown mode"); return; }
    applyAnimation();
    Serial.print("Mode: ");
    Serial.println(m);
  }
  else if (strcmp(word, "color") == 0) {
    char* r = strtok(NULL, " ");
    char* g = strtok(NULL, " ");
    char* b = strtok(NULL, " ");
    if (r == NULL || g == NULL || b == NULL) { Serial.println("Use: color r g b"); return; }
    color = AlaColor(constrain(atoi(r), 0, 255), constrain(atoi(g), 0, 255), constrain(atoi(b), 0, 255));
    if (usePalette) { usePalette = false; animation = ALA_ON; }
    applyAnimation();
    Serial.println("Color set");
  }
  else if (strcmp(word, "bright") == 0) {
    char* v = strtok(NULL, " ");
    if (v == NULL) return;
    int b = constrain(atoi(v), 0, 255);
    strip.setBrightness(AlaColor(b, b, b));
    Serial.print("Brightness: ");
    Serial.println(b);
  }
  else if (strcmp(word, "speed") == 0) {
    char* v = strtok(NULL, " ");
    if (v == NULL) return;
    speedMs = constrain(atol(v), 100L, 60000L);
    strip.setSpeed(speedMs);
    Serial.print("Speed: ");
    Serial.println(speedMs);
  }
  else {
    printHelp();
  }
}

void printHelp() {
  Serial.println("ARGB controller commands:");
  Serial.println("  mode on|off|rainbow|cycle|fade|comet|glow|sparkle|fire|larson");
  Serial.println("  color <r> <g> <b>");
  Serial.println("  bright <0..255>");
  Serial.println("  speed <ms>");
}
