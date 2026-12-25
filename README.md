# Drone-car

A small drone that can also drive. Four hoops sit around the propellers: flat, they guard the props and it flies. Tilted upright, they become wheels and it rolls.

**Where it is now:** design and simulation. It hasn't been built or flown yet.

| File | What it is |
|---|---|
| `drone-car.step` | The 3D model. Opens in Onshape and most CAD programs |
| `drone-car-wiring.dxf` | Wiring drawing |
| `parts-guide.html` | Every part, what it does and what it costs. Download it and open it in a browser |
| `tinkercad/` | Arduino Uno version of the mode switch, with wiring |
| `wokwi/` | ESP32 version, to run in the Wokwi simulator |

The simulated "mode brain" reads a fly or drive switch, tilts the hoops with four servos, and runs the wheels in drive mode.

Be careful if you build one: LiPo batteries and spinning propellers can hurt you.

<sub>Started in December 2026 by Chanjo Rakhaine.</sub>
