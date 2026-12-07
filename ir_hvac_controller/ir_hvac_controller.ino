/*
 * ir_hvac_controller.ino
 *
 * UART-controlled 38 kHz infrared HVAC transmitter for ESP32 / ESP8266 / AVR.
 * Modulates an IR emitter LED (via NPN driver stage) with captured microsecond
 * mark/space timing sequences, including stateful multi-pulse timer sequencing.
 */

#include <IRremote.hpp>
#include "airco_ir_codes.h"

#ifndef IR_SEND_PIN
#define IR_SEND_PIN 4
#endif

constexpr uint_fast8_t IR_CARRIER_KHZ = 38;
template <typename T, size_t N>
constexpr size_t arrayLen(const T (&)[N]) { return N; }

static bool timerActive = false;

static void sendFrame(const uint16_t* frame, size_t len) {
  IrSender.sendRaw(frame, len, IR_CARRIER_KHZ);
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2000) {}

  IrSender.begin(IR_SEND_PIN);

  Serial.println(F("Airco 38 kHz IR Controller Ready."));
  Serial.println(F("Commands: ON, TEMP_UP, TEMP_DOWN, FAN, MODE, SLEEP, TIMER_OFF, TIMER_<1..12>"));
}

void loop() {
  if (!Serial.available()) {
    return;
  }

  String command = Serial.readStringUntil('\n');
  command.trim();
  command.toUpperCase();
  if (command.length() == 0) {
    return;
  }

  if (command == "ON" || command == "POWER") {
    sendFrame(rawData_power, arrayLen(rawData_power));
    Serial.println(F("OK: POWER"));
  } else if (command == "TEMP_UP") {
    sendFrame(rawData_tempUp, arrayLen(rawData_tempUp));
    Serial.println(F("OK: TEMP_UP"));
  } else if (command == "TEMP_DOWN") {
    sendFrame(rawData_tempDown, arrayLen(rawData_tempDown));
    Serial.println(F("OK: TEMP_DOWN"));
  } else if (command == "FAN") {
    sendFrame(rawData_fan, arrayLen(rawData_fan));
    Serial.println(F("OK: FAN"));
  } else if (command == "MODE") {
    sendFrame(rawData_mode, arrayLen(rawData_mode));
    Serial.println(F("OK: MODE"));
  } else if (command == "SLEEP") {
    sendFrame(rawData_sleep, arrayLen(rawData_sleep));
    Serial.println(F("OK: SLEEP"));
  } else if (command == "TIMER_OFF") {
    sendFrame(rawData_timer, arrayLen(rawData_timer));
    delay(250);
    sendFrame(rawData_timer, arrayLen(rawData_timer));
    timerActive = false;
    Serial.println(F("OK: TIMER_OFF"));
  } else if (command.startsWith("TIMER_")) {
    int hours = command.substring(6).toInt();
    if (hours < 1 || hours > 24) {
      Serial.println(F("ERR: TIMER_<hours> must be between 1 and 24"));
      return;
    }
    if (timerActive) {
      sendFrame(rawData_timer, arrayLen(rawData_timer));
      delay(250);
      sendFrame(rawData_timer, arrayLen(rawData_timer));
      delay(400);
    }
    sendFrame(rawData_timer, arrayLen(rawData_timer));
    delay(250);
    for (int i = 1; i < hours; i++) {
      sendFrame(rawData_tempUp, arrayLen(rawData_tempUp));
      delay(150);
    }
    timerActive = true;
    Serial.print(F("OK: TIMER_"));
    Serial.print(hours);
    Serial.println(F("H"));
  } else {
    Serial.println(F("ERR: Unknown command. Expected ON, TEMP_UP, TEMP_DOWN, FAN, MODE, SLEEP, TIMER_OFF, TIMER_<1..24>"));
  }
}
