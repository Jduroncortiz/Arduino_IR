#include <IRremote.hpp>

#define IR_SEND_PIN 3  // Default IR LED pin for ATmega328P boards like Nano

// Define recorded raw NEC codes (MSB-first)
#define CMD_ON_OFF  0x639C7F80
#define CMD_PLUS    0x6B947F80
#define CMD_MINUS   0x6A957F80

void setup() {
  Serial.begin(9600);
  Serial.println("IR Airco Remote Ready. Type ON, PLUS, or MINUS to send signal.");

  // Initialize IR sender on pin 3
  IrSender.begin(IR_SEND_PIN);
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim(); // Remove newline/whitespace
    input.toUpperCase();

    if (input == "ON") {
      Serial.println("Sending: ON/OFF");
      IrSender.sendNEC(CMD_ON_OFF, 32);  // LSB-first
    } 
    else if (input == "PLUS") {
      Serial.println("Sending: + Temp");
      IrSender.sendNECMSB(CMD_PLUS, 32);
    } 
    else if (input == "MINUS") {
      Serial.println("Sending: - Temp");
      IrSender.sendNECMSB(CMD_MINUS, 32);
    } 
    else {
      Serial.println("Unknown command. Use: ON, PLUS, or MINUS");
    }
  }
}
