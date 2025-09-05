#include <IRremote.hpp>  // Use .hpp in v4.x+

// ON LED: IR code: 0xFC03EF00
// OFF LED: IR code: 0xFC02EF00

// ON/OFF Airco: 0x639C7F80
// + temp:  IR code: 0x6B947F80
// - temp:  IR code: 0x6A957F80

#define IR_RECEIVE_PIN 9

void setup() {
  Serial.begin(9600);
  // Start the receiver
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);  
  Serial.println("IR Receiver Ready. Point a remote and press a button...");
}

void loop() {
  if (IrReceiver.decode()) {
    Serial.print("IR code: 0x");
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
    IrReceiver.resume();  // Prepare to receive the next signal
  }
}
