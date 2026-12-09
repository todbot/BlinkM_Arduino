// SPDX-FileCopyrightText: Copyright (c) 2007-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT

#include "BlinkM.h"

BlinkM::BlinkM(uint8_t addr, TwoWire& wire) : _wire(&wire), _addr(addr) {}

void BlinkM::begin() {
  _wire->begin();
#if defined(WIRE_HAS_TIMEOUT) || defined(ARDUINO_ARCH_AVR)
  // an unconnected bus w/o pullups can otherwise hang forever
  _wire->setWireTimeout(25000, true);
#endif
}

void BlinkM::powerPins(uint8_t pwrPin, uint8_t gndPin) {
  pinMode(gndPin, OUTPUT);
  digitalWrite(gndPin, LOW);
  pinMode(pwrPin, OUTPUT);
  digitalWrite(pwrPin, HIGH);
  delay(100);  // let BlinkM boot
}

uint8_t BlinkM::sendCmd(const uint8_t* buf, uint8_t len) {
  _wire->beginTransmission(_addr);
  _wire->write(buf, len);
  return _wire->endTransmission();
}

bool BlinkM::receiveBytes(uint8_t* buf, uint8_t len) {
  if (_wire->requestFrom(_addr, len) != len) {
    while (_wire->available()) {
      _wire->read();
    }
    return false;
  }
  for (uint8_t i = 0; i < len; i++) {
    buf[i] = _wire->read();
  }
  return true;
}

bool BlinkM::query(const uint8_t* cmd, uint8_t cmdLen, uint8_t* resp,
                   uint8_t respLen) {
  return sendCmd(cmd, cmdLen) == 0 && receiveBytes(resp, respLen);
}

uint8_t BlinkM::setRGB(uint8_t r, uint8_t g, uint8_t b) {
  const uint8_t buf[] = {'n', r, g, b};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::fadeToRGB(uint8_t r, uint8_t g, uint8_t b) {
  const uint8_t buf[] = {'c', r, g, b};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::fadeToHSB(uint8_t h, uint8_t s, uint8_t b) {
  const uint8_t buf[] = {'h', h, s, b};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::fadeToRandomRGB(uint8_t r, uint8_t g, uint8_t b) {
  const uint8_t buf[] = {'C', r, g, b};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::fadeToRandomHSB(uint8_t h, uint8_t s, uint8_t b) {
  const uint8_t buf[] = {'H', h, s, b};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::setFadeSpeed(uint8_t speed) {
  const uint8_t buf[] = {'f', speed};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::setTimeAdj(int8_t adj) {
  const uint8_t buf[] = {'t', (uint8_t)adj};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::playScript(uint8_t id, uint8_t reps, uint8_t pos) {
  const uint8_t buf[] = {'p', id, reps, pos};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::stopScript() {
  const uint8_t buf[] = {'o'};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::off() {
  uint8_t rc = stopScript();
  return rc ? rc : setRGB(0, 0, 0);
}

uint8_t BlinkM::writeScriptLine(uint8_t id, uint8_t pos,
                                const BlinkMScriptLine& line) {
  const uint8_t buf[] = {'W',       id,        pos,       line.dur,
                         line.cmd,  line.arg1, line.arg2, line.arg3};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::setScriptLengthReps(uint8_t id, uint8_t len, uint8_t reps) {
  const uint8_t buf[] = {'L', id, len, reps};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::writeScript(uint8_t id, const BlinkMScriptLine* lines,
                            uint8_t len, uint8_t reps) {
  if (len > BLINKM_MAX_SCRIPT_LEN) {
    len = BLINKM_MAX_SCRIPT_LEN;
  }
  for (uint8_t i = 0; i < len; i++) {
    uint8_t rc = writeScriptLine(id, i, lines[i]);
    if (rc) {
      return rc;
    }
    delay(20);  // BlinkM is busy while its EEPROM writes
  }
  return setScriptLengthReps(id, len, reps);
}

uint8_t BlinkM::setStartupParams(uint8_t mode, uint8_t id, uint8_t reps,
                                 uint8_t fadeSpeed, int8_t timeAdj) {
  const uint8_t buf[] = {'B', mode, id, reps, fadeSpeed, (uint8_t)timeAdj};
  return sendCmd(buf, sizeof(buf));
}

uint8_t BlinkM::setStartupParamsDefault() {
  return setStartupParams(1, 0, 0, 8, 0);  // play script 0 forever
}

uint8_t BlinkM::setAddress(uint8_t newAddr) {
  // 0xD0,0x0D + repeated addr guard against accidental address changes
  const uint8_t buf[] = {'A', newAddr, 0xD0, 0x0D, newAddr};
  _wire->beginTransmission(BLINKM_BROADCAST_ADDR);
  _wire->write(buf, sizeof(buf));
  uint8_t rc = _wire->endTransmission();
  delay(50);  // EEPROM write
  if (rc == 0) {
    _addr = newAddr;
  }
  return rc;
}

bool BlinkM::getRGBColor(uint8_t& r, uint8_t& g, uint8_t& b) {
  const uint8_t cmd[] = {'g'};
  uint8_t resp[3];
  if (!query(cmd, sizeof(cmd), resp, sizeof(resp))) {
    return false;
  }
  r = resp[0];
  g = resp[1];
  b = resp[2];
  return true;
}

int BlinkM::getAddress() {
  const uint8_t cmd[] = {'a'};
  uint8_t resp;
  return query(cmd, sizeof(cmd), &resp, 1) ? resp : -1;
}

int BlinkM::getVersion() {
  const uint8_t cmd[] = {'Z'};
  uint8_t resp[2];
  if (!query(cmd, sizeof(cmd), resp, sizeof(resp))) {
    return -1;
  }
  return (resp[0] << 8) | resp[1];
}

bool BlinkM::readScriptLine(uint8_t id, uint8_t pos,
                            BlinkMScriptLine& line) {
  const uint8_t cmd[] = {'R', id, pos};
  uint8_t resp[5];
  if (!query(cmd, sizeof(cmd), resp, sizeof(resp))) {
    return false;
  }
  line = {resp[0], resp[1], resp[2], resp[3], resp[4]};
  return true;
}

bool BlinkM::getInputs(uint8_t inputs[4]) {
  const uint8_t cmd[] = {'i'};
  return query(cmd, sizeof(cmd), inputs, 4);
}

bool BlinkM::isPresent(uint8_t addr, TwoWire& wire) {
  wire.beginTransmission(addr);
  return wire.endTransmission() == 0;
}

int BlinkM::findFirst(TwoWire& wire, uint8_t from, uint8_t to) {
  for (uint16_t a = from; a <= to; a++) {
    if (isPresent(a, wire) && BlinkM(a, wire).getAddress() == (int)a) {
      return a;
    }
  }
  return -1;
}
