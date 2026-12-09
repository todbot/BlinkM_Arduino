// SPDX-FileCopyrightText: Copyright (c) 2007-2026 Tod Kurt / ThingM
// SPDX-License-Identifier: MIT
//
// BlinkMTester -- command-line tool to play w/ BlinkMs
//
// Open the Serial Monitor (115200, newline on) and type '?' for help.
// Numbers can be decimal or 0x hex, separated by spaces or commas.
// A 6-digit hex arg is split into 3, so "c ff8000" == "c 255 128 0".
//
// BlinkM wiring: '-' to GND, '+' to 5V or 3.3V, 'd' to SDA, 'c' to SCL
// This sketch does not change BlinkM addresses unless you use 'A'.

#include <BlinkM.h>

// Uncomment if BlinkM is plugged directly into Uno pins A2-A5
//#define BLINKM_POWER_PINS

const long BAUD = 115200;
const uint8_t LINE_LEN = 40;
const uint8_t MAX_ARGS = 4;

BlinkM blinkm;

char line[LINE_LEN];
uint8_t lineLen = 0;

void help() {
  Serial.println(F(
      "\nBlinkMTester commands:\n"
      " c r g b   fade to RGB color\n"
      " h h s b   fade to HSB color\n"
      " C r g b   fade to random RGB color, args are ranges\n"
      " H h s b   fade to random HSB color, args are ranges\n"
      " n r g b   set RGB color now\n"
      " p n [r]   play script n [r times, 0 = forever]\n"
      " o         stop script\n"
      " O         stop script and turn off\n"
      " f n       set fade speed (1-255)\n"
      " t n       set time adjust (-128 to 127)\n"
      " g         get current color\n"
      " Z         get firmware version\n"
      " i         get input values\n"
      " R n       read EEPROM script line n\n"
      " B         set startup params to default (play script 0)\n"
      " a         get address of current BlinkM\n"
      " A n       set address to n, CHANGES EVERY BLINKM ON THE BUS\n"
      " @ n       talk to BlinkM at address n (0 = all)\n"
      " s         find first BlinkM and talk to it\n"
      " S         scan I2C bus for devices\n"
      " ?         this help"));
}

void prompt() {
  Serial.print(F("addr "));
  Serial.print(blinkm.address());
  Serial.print(F(" cmd> "));
}

void lookForBlinkM() {
  Serial.print(F("Looking for a BlinkM: "));
  int a = BlinkM::findFirst();
  if (a < 0) {
    Serial.println(F("none found"));
  } else {
    Serial.print(F("found at addr "));
    Serial.println(a);
    blinkm.talkTo(a);
  }
}

void scan() {
  Serial.println(F("Scanning I2C bus 1-119:"));
  for (uint8_t a = 1; a < 120; a++) {
    if (BlinkM::isPresent(a)) {
      Serial.print(F(" device at "));
      Serial.println(a);
    }
  }
}

void printHex3(uint8_t a, uint8_t b, uint8_t c) {
  Serial.print(a, HEX);
  Serial.print(',');
  Serial.print(b, HEX);
  Serial.print(',');
  Serial.println(c, HEX);
}

void printStatus(uint8_t rc) {
  if (rc != 0) {
    Serial.print(F("I2C error "));
    Serial.println(rc);
  }
}

bool isHex6(const char* s) {
  if (strlen(s) != 6) {
    return false;
  }
  for (uint8_t i = 0; i < 6; i++) {
    if (!isxdigit(s[i])) {
      return false;
    }
  }
  return true;
}

uint8_t parseArgs(char* s, long* args) {
  uint8_t n = 0;
  for (char* t = strtok(s, " ,"); t && n < MAX_ARGS; t = strtok(nullptr, " ,")) {
    if (isHex6(t) && n + 3 <= MAX_ARGS) {
      long v = strtol(t, nullptr, 16);
      args[n++] = (v >> 16) & 0xff;
      args[n++] = (v >> 8) & 0xff;
      args[n++] = v & 0xff;
    } else {
      args[n++] = strtol(t, nullptr, 0);
    }
  }
  return n;
}

// true when a full line is in 'line'
bool readLine() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (lineLen == 0) {
        continue;
      }
      line[lineLen] = '\0';
      lineLen = 0;
      return true;
    }
    if (lineLen < LINE_LEN - 1) {
      line[lineLen++] = c;
    }
  }
  return false;
}

void setup() {
  Serial.begin(BAUD);
  while (!Serial && millis() < 3000) {
  }  // native USB boards
#ifdef BLINKM_POWER_PINS
  blinkm.powerPins(A3, A2);
#endif
  blinkm.begin();
  Serial.println(F("\nBlinkMTester!"));
  lookForBlinkM();
  blinkm.off();
  help();
  prompt();
}

void loop() {
  if (!readLine()) {
    return;
  }
  Serial.println(line);

  char cmd = line[0];
  long args[MAX_ARGS] = {0};
  uint8_t nargs = parseArgs(line + 1, args);
  uint8_t a = args[0], b = args[1], c = args[2];

  switch (cmd) {
    case '?':
      help();
      break;
    case 'c':
    case 'h':
    case 'C':
    case 'H':
    case 'n':
      if (nargs < 3) {
        Serial.println(F("need 3 args"));
        break;
      }
      if (cmd == 'c') {
        Serial.print(F("fade to r,g,b: "));
        printStatus(blinkm.fadeToRGB(a, b, c));
      } else if (cmd == 'h') {
        Serial.print(F("fade to h,s,b: "));
        printStatus(blinkm.fadeToHSB(a, b, c));
      } else if (cmd == 'C') {
        Serial.print(F("random by r,g,b: "));
        printStatus(blinkm.fadeToRandomRGB(a, b, c));
      } else if (cmd == 'H') {
        Serial.print(F("random by h,s,b: "));
        printStatus(blinkm.fadeToRandomHSB(a, b, c));
      } else {
        Serial.print(F("set r,g,b: "));
        printStatus(blinkm.setRGB(a, b, c));
      }
      printHex3(a, b, c);
      break;
    case 'p':
      Serial.print(F("play script "));
      Serial.println(a);
      printStatus(blinkm.playScript(a, b));
      break;
    case 'o':
      Serial.println(F("stop script"));
      printStatus(blinkm.stopScript());
      break;
    case 'O':
      Serial.println(F("off"));
      printStatus(blinkm.off());
      break;
    case 'f':
      Serial.print(F("fade speed "));
      Serial.println(a);
      printStatus(blinkm.setFadeSpeed(a));
      break;
    case 't':
      Serial.print(F("time adj "));
      Serial.println((int8_t)args[0]);
      printStatus(blinkm.setTimeAdj(args[0]));
      break;
    case 'g': {
      uint8_t r, g, bl;
      if (blinkm.getRGBColor(r, g, bl)) {
        Serial.print(F("color r,g,b: "));
        printHex3(r, g, bl);
      } else {
        Serial.println(F("no response"));
      }
      break;
    }
    case 'Z': {
      int v = blinkm.getVersion();
      Serial.print(F("version: "));
      if (v < 0) {
        Serial.println(F("no response"));
      } else {
        Serial.print((char)(v >> 8));
        Serial.println((char)(v & 0xff));
      }
      break;
    }
    case 'i': {
      uint8_t in[4];
      if (blinkm.getInputs(in)) {
        Serial.print(F("inputs: "));
        for (uint8_t i = 0; i < 4; i++) {
          Serial.print(in[i], HEX);
          Serial.print(i < 3 ? ',' : '\n');
        }
      } else {
        Serial.println(F("no response"));
      }
      break;
    }
    case 'R': {
      BlinkMScriptLine l;
      if (blinkm.readScriptLine(0, a, l)) {
        Serial.print(F("line "));
        Serial.print(a);
        Serial.print(F(": dur:"));
        Serial.print(l.dur);
        Serial.print(F(" cmd:"));
        Serial.print((char)l.cmd);
        Serial.print(' ');
        printHex3(l.arg1, l.arg2, l.arg3);
      } else {
        Serial.println(F("no response"));
      }
      break;
    }
    case 'B':
      Serial.println(F("startup params to default"));
      printStatus(blinkm.setStartupParamsDefault());
      break;
    case 'a': {
      int ad = blinkm.getAddress();
      Serial.print(F("address: "));
      if (ad < 0) {
        Serial.println(F("no response"));
      } else {
        Serial.println(ad);
      }
      break;
    }
    case 'A':
      if (args[0] < 1 || args[0] > 127) {
        Serial.println(F("address must be 1-127"));
        break;
      }
      Serial.print(F("set address of all BlinkMs to "));
      Serial.println(a);
      printStatus(blinkm.setAddress(a));
      break;
    case '@':
      blinkm.talkTo(a);
      break;
    case 's':
      lookForBlinkM();
      break;
    case 'S':
      scan();
      break;
    default:
      Serial.println(F("unknown cmd, '?' for help"));
  }
  prompt();
}
