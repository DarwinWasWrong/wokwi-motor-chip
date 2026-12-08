## DC motor display for Wokwi

A custom chip that shows what a DC motor is doing from the voltages on its two
terminals: a direction arrow and a speed bar. Made to go with the
[L298N module chip](https://github.com/DarwinWasWrong/wokwi-LN298module-chip),
but any analog (DAC) output works.

**The diagram.json must include the chip as a part and the GitHub dependency:**

> { "type": "chip-motor", "id": "motor1", "top": XX, "left": YY, "attrs": {} }

> "dependencies": { "chip-motor": "github:DarwinWasWrong/wokwi-motor-chip@X.X.X" }

where X.X.X is the release version, e.g. `2.1.0`.

### Pins

| Pin | Use |
|---|---|
| M1 | Motor terminal 1 (e.g. L298N M1 / OUT1) |
| M2 | Motor terminal 2 (e.g. L298N M2 / OUT2) |

### Display

| Terminals | Shows |
|---|---|
| M1 driven, M2 at 0 V | right arrow (forward), white speed bar |
| M2 driven, M1 at 0 V | left arrow (reverse), white speed bar |
| both driven | brake: no arrow, full red bar |
| both 0 V | stopped: no arrow, empty bar |

The terminals are sampled every 200 µs and averaged over 20 ms, so a PWM
output shows a steady speed. The bar is the average voltage as a percentage
of the supply voltage.

### Control

Click the motor while the simulation runs to change it, or set a starting
value in `"attrs"`, e.g. `"attrs": { "supplyVoltage": "9" }`:

| Id | Default | Meaning |
|---|---|---|
| `supplyVoltage` | 12 | max supply voltage, shown as 100 % (1 - 35 V) |

Set it to the same value as the L298N chip's `supplyVoltage`. The L298N loses
`voltageDrop` (2 V by default) in the bridge, so full speed shows a little
under 100 %: 10 V of 12 V = 83 %.

### Example

```
{
  "version": 1,
  "author": "Darwin WasWrong",
  "editor": "wokwi",
  "parts": [
    { "type": "wokwi-arduino-uno", "id": "uno", "top": 125.4, "left": -0.6, "attrs": {} },
    { "type": "chip-moduleLN298", "id": "chip1", "top": 29.82, "left": 340.8, "attrs": {} },
    { "type": "chip-motor", "id": "motor1", "top": 30, "left": 520, "attrs": {} }
  ],
  "connections": [
    [ "chip1:ENA", "uno:3", "green", [ "h0" ] ],
    [ "chip1:IN1", "uno:2", "green", [ "h0" ] ],
    [ "chip1:IN2", "uno:4", "green", [ "h0" ] ],
    [ "chip1:M1", "motor1:M1", "green", [ "h0" ] ],
    [ "chip1:M2", "motor1:M2", "green", [ "h0" ] ]
  ],
  "dependencies": {
    "chip-motor": "github:DarwinWasWrong/wokwi-motor-chip@2.1.0",
    "chip-moduleLN298": "github:DarwinWasWrong/wokwi-LN298module-chip@3.0.0"
  }
}
```

### Changes in 2.2.0

- New `supplyVoltage` control (slider, default 12 V): the speed bar is the
  percentage of the supply voltage. Replaces the fixed `fullScaleVoltage`
  attribute (10 V) from 2.1.0.

### Changes in 2.1.0

- Averages M1/M2 over 20 ms, so PWM gives a steady speed instead of flicker.
- The display no longer freezes after the first stop (the sample timer used
  to be stopped and never restarted).
- Brake (both terminals driven) shows a full red bar.
- New `fullScaleVoltage` attribute; the speed bar stays inside its box and
  clears when stopped.
