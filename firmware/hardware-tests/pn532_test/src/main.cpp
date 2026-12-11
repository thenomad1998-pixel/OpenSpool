#include <Arduino.h>
#include <Adafruit_PN532.h>

Adafruit_PN532 nfc(12, 13, 11, 10);  // SCK, MISO, MOSI, SS

void setup() {
  Serial.begin(115200);
  delay(2000);
  nfc.begin();
}

void loop() {
  static bool ready = false;
  if (!ready) {
    uint32_t ver = nfc.getFirmwareVersion();
    if (!ver) { Serial.println("PN532 NOT FOUND"); delay(2000); return; }
    Serial.printf("PN532 found, chip PN5%02X, firmware %d.%d\n", (ver >> 24) & 0xFF, (ver >> 16) & 0xFF, (ver >> 8) & 0xFF);
    nfc.SAMConfig();
    Serial.println("Hold a tag on the reader...");
    ready = true;
  }
  uint8_t uid[7], len;
  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &len, 1000)) {
    Serial.print("TAG UID: ");
    for (uint8_t i = 0; i < len; i++) Serial.printf("%02X", uid[i]);
    Serial.println();
    delay(1000);
  }
}
