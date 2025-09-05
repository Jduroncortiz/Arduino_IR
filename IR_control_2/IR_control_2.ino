// ----------------------------
// main.ino (MAIN FILE)
// ----------------------------
#include <IRremote.hpp>
#include "airco_ir_codes.h"

#define IR_SEND_PIN 3

void setup() {
  Serial.begin(9600);
  IrSender.begin(IR_SEND_PIN);
  Serial.println("Airco IR Controller Ready.");
  Serial.println("Send one of the following commands via Serial:");
  Serial.println("ON, TEMP_UP, TEMP_DOWN, FAN, MODE, TIMER");
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toUpperCase();

    if (command == "ON") {
      IrSender.sendRaw(rawData_power, 68, 38);
      Serial.println("Sent: ON/OFF");
    } else if (command == "TEMP_UP") {
      IrSender.sendRaw(rawData_tempUp, 70, 38);
      Serial.println("Sent: TEMP +");
    } else if (command == "TEMP_DOWN") {
      IrSender.sendRaw(rawData_tempDown, 70, 38);
      Serial.println("Sent: TEMP -");
    } else if (command == "FAN") {
      IrSender.sendRaw(rawData_fan, 70, 38);
      Serial.println("Sent: FAN");
    } else if (command == "MODE") {
      IrSender.sendRaw(rawData_mode, 70, 38);
      Serial.println("Sent: MODE");
    } else if (command == "TIMER") {
      IrSender.sendRaw(rawData_timer, 70, 38);
      Serial.println("Sent: TIMER");
    } else if (command == "SLEEP") {
      IrSender.sendRaw(rawData_sleep, 70, 38);
      Serial.println("Sent: SLEEP");
    } else {
      Serial.println("Unknown command. Use: ON, TEMP_UP, TEMP_DOWN, FAN, MODE, TIMER");
    }
  }
}
