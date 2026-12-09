// SPDX-FileCopyrightText: Copyright (c) 2007-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkM -- Arduino library for BlinkM, BlinkM MinM, BlinkM MaxM Smart LEDs
// Works w/ any TwoWire bus (Wire, Wire1, ...).

#ifndef BLINKM_H
#define BLINKM_H

#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t BLINKM_DEFAULT_ADDR = 0x09;
constexpr uint8_t BLINKM_BROADCAST_ADDR = 0x00;  // all BlinkMs on the bus
constexpr uint8_t BLINKM_MAX_SCRIPT_LEN = 49;    // EEPROM script 0 only

// One line of a light script: duration (ticks), then a command + 3 args
struct BlinkMScriptLine {
  uint8_t dur;
  uint8_t cmd;
  uint8_t arg1;
  uint8_t arg2;
  uint8_t arg3;
};

class BlinkM {
 public:
  explicit BlinkM(uint8_t addr = BLINKM_DEFAULT_ADDR, TwoWire& wire = Wire);

  // Starts the I2C bus. Skip it if you've already started the bus
  // yourself, e.g. w/ custom pins.
  void begin();

  // Power a BlinkM plugged right into GPIO pins (e.g. Uno A3 pwr, A2 gnd)
  void powerPins(uint8_t pwrPin, uint8_t gndPin);

  void talkTo(uint8_t addr) { _addr = addr; }
  uint8_t address() const { return _addr; }

  // Writes return Wire.endTransmission() status, 0 == ok
  uint8_t setRGB(uint8_t r, uint8_t g, uint8_t b);
  uint8_t fadeToRGB(uint8_t r, uint8_t g, uint8_t b);
  uint8_t fadeToHSB(uint8_t h, uint8_t s, uint8_t b);
  uint8_t fadeToRandomRGB(uint8_t r, uint8_t g, uint8_t b);
  uint8_t fadeToRandomHSB(uint8_t h, uint8_t s, uint8_t b);
  uint8_t setFadeSpeed(uint8_t speed);  // 1 = slowest, 255 = instant
  uint8_t setTimeAdj(int8_t adj);       // added to all script durations
  uint8_t playScript(uint8_t id, uint8_t reps = 0, uint8_t pos = 0);
  uint8_t stopScript();
  uint8_t off();  // stop script and go dark

  uint8_t writeScriptLine(uint8_t id, uint8_t pos,
                          const BlinkMScriptLine& line);
  uint8_t setScriptLengthReps(uint8_t id, uint8_t len, uint8_t reps);
  uint8_t writeScript(uint8_t id, const BlinkMScriptLine* lines,
                      uint8_t len, uint8_t reps = 0);

  uint8_t setStartupParams(uint8_t mode, uint8_t id, uint8_t reps,
                           uint8_t fadeSpeed, int8_t timeAdj);
  uint8_t setStartupParamsDefault();

  // Changes the address of EVERY BlinkM on the bus, then talks to newAddr
  uint8_t setAddress(uint8_t newAddr);

  uint8_t sendCmd(const uint8_t* buf, uint8_t len);

  // Reads return false or -1 on failure
  bool getRGBColor(uint8_t& r, uint8_t& g, uint8_t& b);
  int getAddress();
  int getVersion();  // (major << 8) | minor, both ASCII chars
  bool readScriptLine(uint8_t id, uint8_t pos, BlinkMScriptLine& line);
  bool getInputs(uint8_t inputs[4]);
  bool receiveBytes(uint8_t* buf, uint8_t len);

  // true if anything ACKs at addr
  static bool isPresent(uint8_t addr, TwoWire& wire = Wire);
  // Address of first BlinkM found, or -1. Sends 'a' to each device that
  // ACKs, so non-BlinkM parts on the bus will see that byte.
  static int findFirst(TwoWire& wire = Wire, uint8_t from = 1,
                       uint8_t to = 119);

 private:
  bool query(const uint8_t* cmd, uint8_t cmdLen, uint8_t* resp,
             uint8_t respLen);

  TwoWire* _wire;
  uint8_t _addr;
};

#endif
