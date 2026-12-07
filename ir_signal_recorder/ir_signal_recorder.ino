/*
 * ir_signal_recorder.ino
 *
 * Captures 38 kHz infrared packets using a TSOP38238 / VS1838B demodulator
 * and prints both decoded protocol metadata (LSB-first hex, address, command)
 * and ready-to-compile C microsecond mark/space timing arrays over UART.
 */

#include <IRremote.hpp>

#ifndef IR_RECEIVE_PIN
#if defined(ESP32)
#define IR_RECEIVE_PIN 14
#else
#define IR_RECEIVE_PIN 9
#endif
#endif

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2000) {}

  Serial.println(F("=== 38 kHz Infrared Protocol & Raw Timing Analyzer ==="));
  Serial.print(F("Listening on GPIO / Pin: "));
  Serial.println(IR_RECEIVE_PIN);

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  if (IrReceiver.decode()) {
    Serial.println(F("\n--- IR FRAME CAPTURED ---"));

    Serial.print(F("Raw decoded value (LSB-first): 0x"));
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

    Serial.print(F("Bit count: "));
    Serial.println(IrReceiver.decodedIRData.numberOfBits);

    Serial.print(F("Protocol: "));
    Serial.println(getProtocolString(IrReceiver.decodedIRData.protocol));

    if (IrReceiver.decodedIRData.protocol != UNKNOWN) {
      Serial.print(F("Address: 0x"));
      Serial.println(IrReceiver.decodedIRData.address, HEX);
      Serial.print(F("Command: 0x"));
      Serial.println(IrReceiver.decodedIRData.command, HEX);
      Serial.print(F("Flags:   0x"));
      Serial.println(IrReceiver.decodedIRData.flags, HEX);
    }

    Serial.println(F("C uint16_t microsecond timing array (mark/space):"));
    IrReceiver.printIRResultRawFormatted(&Serial, true);

    IrReceiver.resume();
  }
}
