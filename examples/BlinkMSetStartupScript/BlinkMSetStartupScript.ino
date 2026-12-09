// SPDX-FileCopyrightText: Copyright (c) 2010-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkMSetStartupScript -- set which light script a BlinkM plays at power up
//
// 1. Set SCRIPT_ID (and others if you like) below
// 2. Wire up the BlinkM and upload this sketch
// 3. The BlinkM flashes 3 times, then plays the script
// 4. Open the Serial Monitor (115200) to see status
// From then on, the BlinkM plays that script whenever it powers up.
//
// Built-in scripts:
//   0 = EEPROM (programmable)  10 = hue cycle
//   1 = R,G,B,...              11 = random color mood light
//   2 = white blink            12 = virtual candle
//   3 = red blink              13 = virtual water
//   4 = green blink            14 = old neon
//   5 = blue blink             15 = the seasons
//   6 = cyan blink             16 = thunderstorm
//   7 = magenta blink          17 = stop light
//   8 = yellow blink           18 = SOS morse code
//   9 = black (off)
//
// BlinkM wiring: '-' to GND, '+' to 5V or 3.3V, 'd' to SDA, 'c' to SCL

#include <BlinkM.h>

// Uncomment if BlinkM is plugged directly into Uno pins A2-A5
//#define BLINKM_POWER_PINS

const long BAUD = 115200;
const uint8_t SCRIPT_ID = 11;
const uint8_t SCRIPT_REPS = 0;  // 0 = forever
const uint8_t FADE_SPEED = 5;   // 1 = slowest, 255 = instant
const int8_t TIME_ADJ = 0;      // 0 = normal, + slower, - faster

BlinkM blinkm;

void setup() {
  Serial.begin(BAUD);
  while (!Serial && millis() < 3000) {
  }
  Serial.println(F("BlinkMSetStartupScript"));

#ifdef BLINKM_POWER_PINS
  blinkm.powerPins(A3, A2);
#endif
  blinkm.begin();

  int a = BlinkM::findFirst();
  if (a < 0) {
    Serial.println(F("No BlinkM found"));
    return;
  }
  blinkm.talkTo(a);
  Serial.print(F("BlinkM at addr "));
  Serial.println(a);
  blinkm.stopScript();

  Serial.print(F("Setting startup script "));
  Serial.println(SCRIPT_ID);
  // mode 1 = play script at startup, 0 = do nothing
  uint8_t rc = blinkm.setStartupParams(1, SCRIPT_ID, SCRIPT_REPS,
                                       FADE_SPEED, TIME_ADJ);
  if (rc != 0) {
    Serial.println(F("I2C error"));
    return;
  }
  delay(20);  // EEPROM write

  for (uint8_t i = 0; i < 3; i++) {
    blinkm.setRGB(0x44, 0x44, 0x44);
    delay(100);
    blinkm.setRGB(0, 0, 0);
    delay(100);
  }

  Serial.println(F("Playing script"));
  blinkm.setFadeSpeed(FADE_SPEED);
  blinkm.setTimeAdj(TIME_ADJ);
  blinkm.playScript(SCRIPT_ID, SCRIPT_REPS);
}

void loop() {
}
