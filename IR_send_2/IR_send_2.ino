#include <IRremote.hpp>

#define IR_SEND_PIN 3  // IR LED connected to D3

// NEC 32-bit raw signal recorded from your remote
uint16_t rawData[68] = {
  9000, 4300,
  750, 300, 750, 450, 550, 500, 600, 500,
  650, 500, 600, 500, 600, 500, 700, 1550,
  550, 1600, 650, 1600, 600, 1600, 700, 1550,
  550, 1650, 600, 1600, 600, 1600, 600, 550,
  550, 550, 550, 500, 600, 1650, 600, 1600,
  600, 1650, 500, 550, 600, 550, 600, 1600,
  550, 1650, 600, 1600, 600, 550, 600, 450,
  600, 550, 600, 1600, 550, 1700, 550, 550,
  550
};

void setup() {
  Serial.begin(9600);
  Serial.println(F("IR sendRaw() test: Replaying recorded signal"));

  IrSender.begin(IR_SEND_PIN);

  delay(1000);  // Allow time to open Serial Monitor

  // Send the raw data once
  IrSender.sendRaw(rawData, 68, 38);  // 38kHz carrier
  Serial.println(F("IR signal sent using sendRaw()"));
}

void loop() {
  // Do nothing — one-time test
}
