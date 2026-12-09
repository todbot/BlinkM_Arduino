// SPDX-FileCopyrightText: Copyright (c) 2008-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkMFactoryReset -- return a BlinkM to factory settings:
// address 9, default EEPROM script, and play that script at startup
//
// WARNING: the address is set w/ the I2C broadcast address, so EVERY
// BlinkM on the bus gets address 9. Connect only one BlinkM.
//
// BlinkM wiring: '-' to GND, '+' to 5V or 3.3V, 'd' to SDA, 'c' to SCL

#include <BlinkM.h>

// Uncomment if BlinkM is plugged directly into Uno pins A2-A5
//#define BLINKM_POWER_PINS

const long BAUD = 115200;

// factory EEPROM script 0
const BlinkMScriptLine script0[] = {
  {1, 'f', 10, 0x00, 0x00},
  {100, 'c', 0xff, 0xff, 0xff},
  {50, 'c', 0xff, 0x00, 0x00},
  {50, 'c', 0x00, 0xff, 0x00},
  {50, 'c', 0x00, 0x00, 0xff},
  {50, 'c', 0x00, 0x00, 0x00},
};
const uint8_t SCRIPT0_LEN = sizeof(script0) / sizeof(script0[0]);

BlinkM blinkm;

void setup() {
  Serial.begin(BAUD);
  while (!Serial && millis() < 3000) {
  }
  Serial.println(F("BlinkMFactoryReset"));

#ifdef BLINKM_POWER_PINS
  blinkm.powerPins(A3, A2);
#endif
  blinkm.begin();

  Serial.println(F("Setting address to 9"));
  blinkm.setAddress(BLINKM_DEFAULT_ADDR);

  if (blinkm.getAddress() != BLINKM_DEFAULT_ADDR) {
    Serial.println(F("No BlinkM responding at 9, check wiring"));
    return;
  }

  blinkm.stopScript();

  Serial.println(F("Writing default script"));
  blinkm.writeScript(0, script0, SCRIPT0_LEN, 0);

  Serial.println(F("Setting startup params"));
  blinkm.setStartupParamsDefault();
  delay(20);  // EEPROM write

  Serial.println(F("Done!"));
  blinkm.playScript(0);
}

void loop() {
}
