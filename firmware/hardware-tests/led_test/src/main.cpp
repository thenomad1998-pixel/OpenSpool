// WS2812 LED test on GPIO9: cycles the five slot colours, 1 s each.
#include <Arduino.h>
#define LED_PIN 9

struct C { const char *name; uint8_t r, g, b; };
const C colors[] = {
  {"RED (AMS 1)", 128, 0, 0},
  {"GREEN (AMS 2)", 0, 128, 0},
  {"BLUE (AMS 3)", 0, 0, 128},
  {"YELLOW (AMS 4)", 128, 128, 0},
  {"WHITE (External)", 128, 128, 128},
};

void setup() { Serial.begin(115200); delay(1500); }

void loop() {
  for (auto &c : colors) {
    Serial.println(c.name);
    neopixelWrite(LED_PIN, c.r, c.g, c.b);  // core helper, sends GRB order
    delay(1000);
  }
}
