# Switching circuit

## BOM
- IRLZ44N (TO-220) — 1 piece 
- Gate resistor: 1 kΩ (between MCU & level shifter)
- Gate resistor: 100 Ω (collector of level shifter & MosFET Gate)
- Gate pulldown: 100 kΩ
- Pullup: 10 kΩ
- Decoupling: 100 µF electrolytic (25 V) + 0.1 µF ceramic (Place 100 µF electrolytic (25 V) and 0.1 µF ceramic right at the PWM controller +12 V input and ground. This damps inrush and switching transients.)
- 2N2222 (or BC337) as level shifter.

## Circuit
We will create a low-side switching circuit, meaning our switch(MosFET) is placed between ground and the ground pin of our PWM controller.

The MosFET is a IRLZ44N. Drain is Connected to the PWM controller, Source to ground. 

Since our MCU outputs 3.3v via the GPIOs, we need additional level shifting to completely open the MosFET.

The gate is connected to our MCUs switching GPIO via a 1kOhm resistor and via a 100k pull-down resistor to ground to keep it in a low state.
Wiring:

ESP32 GPIO → 1 kΩ → 2N2222 base -> 100kOhm GND.

2N2222 emitter → GND. 2N2222 collector → IRLZ44N gate node.

IRLZ44N gate → 100 Ω → (collector/gate node) (series resistor between gate and collector).

10 kΩ pull-up between IRLZ44N gate node and +5 V.

IRLZ44N gate → 100 kΩ → GND (optional pulldown).

IRLZ44N drain → fan negative return; source → GND. +12 V → PWM controller/fans via fuse.

Common GND between ESP32, 2N2222 emitter, and supply grounds.
