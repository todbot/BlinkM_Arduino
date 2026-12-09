// SPDX-FileCopyrightText: Copyright (c) 2007-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkMScriptWriter -- write a light script to a BlinkM's EEPROM,
// read it back, and play it
//
// Open the Serial Monitor (115200) and type a command letter.
// Script 0 is the only writable script and holds up to 49 lines.
// Script durations are in ticks of about 1/30 sec.
//
// BlinkM wiring: '-' to GND, '+' to 5V or 3.3V, 'd' to SDA, 'c' to SCL

#include <BlinkM.h>

// Uncomment if BlinkM is plugged directly into Uno pins A2-A5
//#define BLINKM_POWER_PINS

const long BAUD = 115200;
const uint8_t SCRIPT_ID = 0;
const uint8_t SCRIPT_REPS = 0;  // 0 = forever

// dur, cmd, arg1, arg2, arg3
const BlinkMScriptLine script[] = {
  {1, 'f', 10, 0, 0},           // fade speed 10
  {10, 'c', 0x21, 0x22, 0x23},  // dim white
  {10, 'c', 0x41, 0x42, 0x43},
  {10, 'c', 0x61, 0x62, 0x63},
  {10, 'c', 0x81, 0x82, 0x83},
  {50, 'c', 0xa1, 0xa2, 0xa3},
  {50, 'c', 0xfd, 0xfd, 0x01},  // mostly orange
  {50, 'c', 0x02, 0xfe, 0xfe},  // mostly teal
  {50, 'C', 0x40, 0x40, 0x40},  // random wiggle around teal
};
const uint8_t SCRIPT_LEN = sizeof(script) / sizeof(script[0]);

BlinkM blinkm;

void help() {
  Serial.println(F(
      "\nBlinkMScriptWriter commands:\n"
      " W  write the script\n"
      " R  read back the script\n"
      " p  play the script\n"
      " o  stop the script\n"
      " 0  fade to black"));
}

void setup() {
  Serial.begin(BAUD);
  while (!Serial && millis() < 3000) {
  }
#ifdef BLINKM_POWER_PINS
  blinkm.powerPins(A3, A2);
#endif
  blinkm.begin();

  int a = BlinkM::findFirst();
  if (a < 0) {
    Serial.println(F("No BlinkM found"));
  } else {
    blinkm.talkTo(a);
    Serial.print(F("BlinkM at addr "));
    Serial.println(a);
  }
  help();
}

void loop() {
  if (!Serial.available()) {
    return;
  }
  char cmd = Serial.read();
  if (cmd == 'W') {
    Serial.print(F("Writing script..."));
    uint8_t rc = blinkm.writeScript(SCRIPT_ID, script, SCRIPT_LEN, SCRIPT_REPS);
    Serial.println(rc == 0 ? F("done") : F("I2C error"));
  } else if (cmd == 'R') {
    Serial.println(F("Reading script:"));
    for (uint8_t i = 0; i < SCRIPT_LEN; i++) {
      BlinkMScriptLine l;
      if (!blinkm.readScriptLine(SCRIPT_ID, i, l)) {
        Serial.println(F("no response"));
        break;
      }
      Serial.print(i);
      Serial.print(F(": {"));
      Serial.print(l.dur);
      Serial.print(F(", '"));
      Serial.print((char)l.cmd);
      Serial.print(F("', 0x"));
      Serial.print(l.arg1, HEX);
      Serial.print(F(", 0x"));
      Serial.print(l.arg2, HEX);
      Serial.print(F(", 0x"));
      Serial.print(l.arg3, HEX);
      Serial.println('}');
    }
  } else if (cmd == 'p') {
    Serial.println(F("Playing script"));
    blinkm.playScript(SCRIPT_ID);
  } else if (cmd == 'o') {
    Serial.println(F("Stopping script"));
    blinkm.stopScript();
  } else if (cmd == '0') {
    Serial.println(F("Fade to black"));
    blinkm.fadeToRGB(0, 0, 0);
  } else if (cmd == '?') {
    help();
  }
}
