# BlinkM Arduino Library

Arduino library for [BlinkM](https://blinkm.thingm.com/) I2C
Smart LEDs: BlinkM, BlinkM MinM, and BlinkM MaxM.

- Fade to RGB or HSB colors, or random colors
- Play the 18 built-in light scripts, or write your own to EEPROM
- Set what a BlinkM does at power up
- Find, scan for, and re-address BlinkMs
- Works w/ any `TwoWire` bus (`Wire`, `Wire1`, Qwiic / STEMMA QT ports)
- Only needs `Wire`, so it builds on any Arduino core

## Install

In the Arduino IDE, open the Library Manager and search for "BlinkM".
Or with `arduino-cli lib install BlinkM`.

## Wiring

| BlinkM | Arduino    |
|--------|------------|
| `-`    | GND        |
| `+`    | 5V or 3.3V |
| `d`    | SDA        |
| `c`    | SCL        |

A BlinkM can also plug directly into an Arduino Uno's A2-A5 pins, w/
A2/A3 as power. Call `blinkm.powerPins(A3, A2)` before `begin()` for
that. The examples have a `BLINKM_POWER_PINS` define to turn this on.

## Use

```cpp
#include <BlinkM.h>

BlinkM blinkm;  // address 9 on Wire, the factory default

void setup() {
  blinkm.begin();
  blinkm.stopScript();  // BlinkMs play a script at power up
  blinkm.setFadeSpeed(20);
}

void loop() {
  blinkm.fadeToHSB(random(255), 255, 255);
  delay(1000);
}
```

Other ways to make one:

```cpp
BlinkM all(BLINKM_BROADCAST_ADDR);  // address 0, every BlinkM on the bus
BlinkM b2(0x0A, Wire1);             // address 10 on the 2nd I2C bus
```

`begin()` calls `Wire.begin()`. If you need custom I2C pins, start the
bus yourself (e.g. `Wire.begin(sda, scl)` on ESP32) and skip `begin()`.

### Colors and scripts

| Method                                | Cmd | Notes                       |
|---------------------------------------|-----|-----------------------------|
| `setRGB(r, g, b)`                     | `n` | set color now               |
| `fadeToRGB(r, g, b)`                  | `c` |                             |
| `fadeToHSB(h, s, b)`                  | `h` |                             |
| `fadeToRandomRGB(r, g, b)`            | `C` | args are random ranges      |
| `fadeToRandomHSB(h, s, b)`            | `H` | args are random ranges      |
| `setFadeSpeed(speed)`                 | `f` | 1 = slowest, 255 = instant  |
| `setTimeAdj(adj)`                     | `t` | -128 to 127, + is slower    |
| `playScript(id, reps, pos)`           | `p` | reps 0 = forever            |
| `stopScript()`                        | `o` |                             |
| `off()`                               |     | stop script, go dark        |
| `getRGBColor(r, g, b)`                | `g` | returns false on failure    |

### Light scripts and startup

| Method                                | Cmd | Notes                       |
|---------------------------------------|-----|-----------------------------|
| `writeScript(id, lines, len, reps)`   |     | id 0 only, max 49 lines     |
| `writeScriptLine(id, pos, line)`      | `W` |                             |
| `setScriptLengthReps(id, len, reps)`  | `L` |                             |
| `readScriptLine(id, pos, line)`       | `R` | returns false on failure    |
| `setStartupParams(mode, id, reps,`    | `B` | mode 1 = play script at     |
| `    fadeSpeed, timeAdj)`             |     | power up, 0 = do nothing    |
| `setStartupParamsDefault()`           | `B` | play script 0 forever       |

A script line is `{dur, cmd, arg1, arg2, arg3}`, where `dur` is in ticks
of about 1/30 sec and `cmd` is one of the color commands above:

```cpp
const BlinkMScriptLine script[] = {
  {1,  'f', 10, 0, 0},          // fade speed 10
  {50, 'c', 0xff, 0x00, 0x00},  // red
  {50, 'c', 0x00, 0x00, 0xff},  // blue
};
blinkm.writeScript(0, script, 3);
```

### Addresses and info

| Method                                | Cmd | Notes                       |
|---------------------------------------|-----|-----------------------------|
| `talkTo(addr)` / `address()`          |     | which BlinkM this talks to  |
| `setAddress(newAddr)`                 | `A` | changes EVERY BlinkM on bus |
| `getAddress()`                        | `a` | -1 on failure               |
| `getVersion()`                        | `Z` | -1 on failure               |
| `getInputs(inputs[4])`                | `i` | MaxM inputs                 |
| `BlinkM::findFirst(wire, from, to)`   |     | first BlinkM addr, or -1    |
| `BlinkM::isPresent(addr, wire)`       |     | anything ACKs at addr       |
| `sendCmd(buf, len)`                   |     | raw command                 |
| `receiveBytes(buf, len)`              |     | raw read                    |

Write methods return the `Wire.endTransmission()` status, 0 means OK.

## Examples

- **BlinkMColorList** -- fade through a list of colors
- **BlinkMKnobHue** -- set hue (and brightness) w/ pots
- **BlinkMCylon** -- Cylon eye across many BlinkMs
- **BlinkMTester** -- command-line tool for every BlinkM command
- **BlinkMScriptWriter** -- write, read back, and play a light script
- **BlinkMSetStartupScript** -- pick the script played at power up
- **BlinkMFactoryReset** -- back to address 9 and the factory script
- **SerialLinkM** -- USB serial to I2C bridge for BlinkM Sequencer

Examples that use Serial run at 115200 baud, set by `BAUD` at the top.

## License

MIT, see [LICENSE](LICENSE).
