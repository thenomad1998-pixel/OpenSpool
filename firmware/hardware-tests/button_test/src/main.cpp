// Switch test: GPIO8 to GND, internal pull-up. Prints each press/release with
// a press counter and how long it was held. LED (already tested) lights white while held.
#include <Arduino.h>
#define BTN_PIN 8
#define LED_PIN 9

bool lastPressed = false;
uint32_t changedAt = 0, pressedAt = 0, presses = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);
  neopixelWrite(LED_PIN, 0, 0, 0);
  delay(1500);
  Serial.printf("Switch test ready. GPIO8 reads %s at rest.\n", digitalRead(BTN_PIN) ? "HIGH (good)" : "LOW (stuck pressed?)");
}

void loop() {
  bool pressed = digitalRead(BTN_PIN) == LOW;
  if (pressed != lastPressed && millis() - changedAt > 20) {  // 20 ms debounce
    changedAt = millis();
    lastPressed = pressed;
    if (pressed) {
      presses++;
      pressedAt = millis();
      Serial.printf("PRESSED  (#%lu)\n", presses);
      neopixelWrite(LED_PIN, 100, 100, 100);
    } else {
      Serial.printf("RELEASED (held %lu ms)\n", millis() - pressedAt);
      neopixelWrite(LED_PIN, 0, 0, 0);
    }
  }
}
