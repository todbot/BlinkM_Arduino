// SPDX-FileCopyrightText: Copyright (c) 2008-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkMColorList -- fade through a list of colors, the "hello world"
//
// BlinkM wiring: '-' to GND, '+' to 5V or 3.3V, 'd' to SDA, 'c' to SCL
// Talks to the broadcast address, so every BlinkM on the bus responds.

#include <BlinkM.h>

// Uncomment if BlinkM is plugged directly into Uno pins A2-A5
//#define BLINKM_POWER_PINS

const uint32_t DELAY_MILLIS = 1000;  // time between colors

const uint8_t colors[][3] = {
  {0xff, 0xff, 0xff},  // white
  {0xff, 0x00, 0xff},  // purple
  {0xff, 0xff, 0x00},  // orange
  {0x00, 0xff, 0xff},  // cyan
  {0xff, 0x00, 0x00},  // red
  {0x00, 0x00, 0x00},  // black
};
const uint8_t NUM_COLORS = sizeof(colors) / sizeof(colors[0]);

BlinkM blinkm(BLINKM_BROADCAST_ADDR);

uint8_t i = 0;

void setup() {
#ifdef BLINKM_POWER_PINS
  blinkm.powerPins(A3, A2);
#endif
  blinkm.begin();
  blinkm.stopScript();  // turn off startup script
}

void loop() {
  blinkm.fadeToRGB(colors[i][0], colors[i][1], colors[i][2]);
  i = (i + 1) % NUM_COLORS;
  delay(DELAY_MILLIS);
}
