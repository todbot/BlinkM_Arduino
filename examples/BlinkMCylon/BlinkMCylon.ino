// SPDX-FileCopyrightText: Copyright (c) 2008-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkMCylon -- Cylon-eye light show across a row of BlinkMs.
// Shows how to talk to many BlinkMs on one I2C bus.
//
// Each BlinkM needs its own address, START_ADDR, START_ADDR+1, ...
// Set them one at a time w/ the BlinkMTester example ('A' command).
// Press the button on BUTTON_PIN (to GND) to make them all flash.
//
// BlinkM wiring: '-' to GND, '+' to 5V or 3.3V, 'd' to SDA, 'c' to SCL

#include <BlinkM.h>

const long BAUD = 115200;
const uint8_t NUM_BLINKMS = 13;
const uint8_t START_ADDR = 10;
const int BUTTON_PIN = 8;
const uint32_t STEP_MILLIS = 100;           // time between eye moves
const uint32_t COLOR_CHANGE_MILLIS = 6000;  // time between eye colors

BlinkM blinkm(START_ADDR);
BlinkM all(BLINKM_BROADCAST_ADDR);

uint8_t curr = 0;  // which BlinkM is lit, 0..NUM_BLINKMS-1
int8_t dir = 1;
uint8_t r = 255, g = 10, b = 10;
uint32_t lastStepMillis = 0;
uint32_t lastColorMillis = 0;

void setup() {
  Serial.begin(BAUD);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
#ifdef LED_BUILTIN
  pinMode(LED_BUILTIN, OUTPUT);
#endif

  blinkm.begin();
  delay(500);
  all.stopScript();
  all.setFadeSpeed(10);
  all.fadeToRGB(0, 0, 0);

  Serial.println("BlinkMCylon ready");
}

void loop() {
  uint32_t now = millis();

  if (now - lastColorMillis > COLOR_CHANGE_MILLIS) {
    lastColorMillis = now;
    r = random(200);
    g = random(200);
    b = random(200);
  }

  if (digitalRead(BUTTON_PIN) == LOW) {
    Serial.println("angry!");
    all.setFadeSpeed(30);
    for (uint8_t i = 0; i < 3; i++) {
      all.setRGB(255, 255, 255);
      all.fadeToRGB(0, 0, 0);
      delay(250);
    }
    all.setFadeSpeed(10);
    r = 255;
    g = 10;
    b = 10;
    lastColorMillis = millis();
  }

  if (now - lastStepMillis > STEP_MILLIS) {
    lastStepMillis = now;
    toggleLED();

    // light the eye, then let it fade out on its own
    blinkm.talkTo(START_ADDR + curr);
    blinkm.setRGB(r, g, b);
    blinkm.fadeToRGB(0, 0, 0);

    Serial.print("eye:");
    Serial.print(curr);
    Serial.print(" addr:");
    Serial.println(blinkm.address());

    if (NUM_BLINKMS > 1) {
      if ((dir > 0 && curr == NUM_BLINKMS - 1) || (dir < 0 && curr == 0)) {
        dir = -dir;
      }
      curr += dir;
    }
  }
}

void toggleLED() {
#ifdef LED_BUILTIN
  static bool on = false;
  on = !on;
  digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
#endif
}
