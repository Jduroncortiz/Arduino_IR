// ----------------------------
// main.ino (MAIN FILE)
// ----------------------------
#include <IRremote.hpp>
#include "airco_ir_codes.h"

#define IR_SEND_PIN 4

bool timerActive = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  IrSender.begin(IR_SEND_PIN);
  
  Serial.println("Airco IR Controller Ready.");
  Serial.println("Send one of the following commands via Serial:");
  Serial.println("ON, TEMP_UP, TEMP_DOWN, FAN, MODE, TIMER_OFF, TIMER_X (X in hours)");
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();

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
            
    } else if (command == "SLEEP") {
      IrSender.sendRaw(rawData_sleep, 70, 38);
      Serial.println("Sent: SLEEP");
      
    } else if (command == "TIMER_OFF") {
      IrSender.sendRaw(rawData_timer, 70, 38);
      delay(250);
      IrSender.sendRaw(rawData_timer, 70, 38);
      timerActive = false;
      Serial.println("Sent: TIMER OFF");
      } else if (command.startsWith("TIMER_")) {
        int hour = command.substring(6).toInt();  // "TIMER " is 6 characters
      if (timerActive) {
          IrSender.sendRaw(rawData_timer, 70, 38);
          delay(250);
          IrSender.sendRaw(rawData_timer, 70, 38);
          delay(400);
        }
        IrSender.sendRaw(rawData_timer, 70, 38);
        delay(250);
        for (int i = 1; i < hour; i++) {
          IrSender.sendRaw(rawData_tempUp, 70, 38);
          delay(150);
        }
        timerActive = true;
        Serial.print("Sent: TIMER ");
        Serial.print(hour);
        Serial.println(" hours");
   
    } else {
      Serial.println("Unknown command. Use: ON, TEMP_UP, TEMP_DOWN, FAN, MODE, TIMER");
    }
  }
}
