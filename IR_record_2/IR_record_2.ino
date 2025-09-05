#include <IRremote.hpp>

#define IR_RECEIVE_PIN 9

void setup() {
  Serial.begin(115200);  // Faster output for longer raw data
  Serial.println("IR Receiver - Advanced Decoder");

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  if (IrReceiver.decode()) {
    Serial.println("\n--- IR SIGNAL RECEIVED ---");

    // Basic raw hex code (LSB-first format)
    Serial.print("Raw decoded value (LSB first): 0x");
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

    // Bit length
    Serial.print("Number of bits: ");
    Serial.println(IrReceiver.decodedIRData.numberOfBits);

    // Protocol
    Serial.print("Protocol: ");
    Serial.println(getProtocolString(IrReceiver.decodedIRData.protocol));

    // Address and command (if valid)
    if (IrReceiver.decodedIRData.protocol != UNKNOWN) {
      Serial.print("Address: 0x");
      Serial.println(IrReceiver.decodedIRData.address, HEX);

      Serial.print("Command: 0x");
      Serial.println(IrReceiver.decodedIRData.command, HEX);

      Serial.print("Flags: 0x");
      Serial.println(IrReceiver.decodedIRData.flags, HEX);
    }

    // Raw timing data (for unknown or long custom protocols)
    Serial.println("Raw timing data (useful for unknown/custom protocols):");
    IrReceiver.printIRResultRawFormatted(&Serial, true);  // true = Output as C array

    IrReceiver.resume();  // Prepare to receive next
  }
}

// Helper: Get protocol name as a string
/*String getProtocolString(decode_type_t protocol) {
  switch (protocol) {
    case NEC: return "NEC";
    case SONY: return "Sony";
    case RC5: return "RC5";
    case RC6: return "RC6";
    case SAMSUNG: return "Samsung";
    case PANASONIC: return "Panasonic";
    case JVC: return "JVC";
    case LG: return "LG";
    case KASEIKYO: return "Kaseikyo";
    case DENON: return "Denon";
    case SHARP: return "Sharp";
    case BOSEWAVE: return "BoseWave";
    case LEGO_PF: return "Lego PF";
    case MAGIQUEST: return "MagiQuest";
    case UNKNOWN: return "Unknown";
    default: return "Other";
  }
}*/
