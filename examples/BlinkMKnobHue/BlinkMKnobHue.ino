// SPDX-FileCopyrightText: Copyright (c) 2008-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkMKnobHue -- set BlinkM hue w/ a pot (or any analog sensor),
// and optionally brightness w/ a second pot
//
// BlinkM wiring: '-' to GND, '+' to 5V or 3.3V, 'd' to SDA, 'c' to SCL
// Pot wiring: outer legs to GND and VCC, wiper to HUE_PIN
// Talks to the broadcast address, so every BlinkM on the bus responds.

#include <BlinkM.h>

// Uncomment if BlinkM is plugged directly into Uno pins A2-A5
//#define BLINKM_POWER_PINS

// Uncomment to use a 2nd pot for brightness
//#define BRI_PIN A1

const long BAUD = 115200;
#ifdef MEGATINYCORE  // has no A0
const int HUE_PIN = PIN_PA1;
#else
const int HUE_PIN = A0;
#endif

#ifdef ARDUINO_ARCH_ESP32
const int ADC_MAX = 4095;
#else
const int ADC_MAX = 1023;  // change if your board's ADC is set to 12-bit
#endif

BlinkM blinkm(BLINKM_BROADCAST_ADDR);

void setup() {
  Serial.begin(BAUD);
#ifdef BLINKM_POWER_PINS
  blinkm.powerPins(A3, A2);
#endif
  blinkm.begin();
  blinkm.stopScript();  // turn off startup script
  Serial.println("BlinkMKnobHue ready");
}

void loop() {
  uint8_t hue = constrain(map(analogRead(HUE_PIN), 0, ADC_MAX, 0, 255), 0, 255);
  uint8_t bri = 255;
#ifdef BRI_PIN
  bri = constrain(map(analogRead(BRI_PIN), 0, ADC_MAX, 0, 255), 0, 255);
#endif
  Serial.print("hue:");
  Serial.print(hue);
  Serial.print(" bri:");
  Serial.println(bri);
  blinkm.fadeToHSB(hue, 255, bri);
  delay(50);
}
