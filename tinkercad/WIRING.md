# Tinkercad wiring - drone-car mode brain (Arduino Uno)

Parts: Arduino Uno R3, L293D, 4x Micro Servo, 4x DC Motor (Hobby gearmotor),
2x Slide switch, 2x Potentiometer, 9V battery, breadboard.

Power rails
- Uno 5V -> breadboard + rail, Uno GND -> breadboard - rail
- 9V battery + -> L293D pin 8 (motor power), 9V battery - -> GND rail

L293D (notch at top; pins 1-8 down left side, 9-16 up right side)
- 1 (EN1,2)  <- Uno D9          16 (VCC1) <- 5V rail
- 2 (IN1)    <- Uno D12         15 (IN4)  <- Uno D11
- 3 (OUT1)   -> both LEFT motors, terminal 1    14 (OUT4) -> both RIGHT motors, terminal 2
- 4, 5 (GND) -> GND rail        13, 12 (GND) -> GND rail
- 6 (OUT2)   -> both LEFT motors, terminal 2    11 (OUT3) -> both RIGHT motors, terminal 1
- 7 (IN2)    <- Uno D13         10 (IN3)  <- Uno D10
- 8 (VCC2)   <- 9V battery +     9 (EN3,4) <- Uno D6
(The two motors on each side are wired in parallel.)

Servos (brown = GND rail, red = 5V rail, orange = signal)
- Front-right -> D2, Rear-right -> D4, Front-left -> D7, Rear-left -> D8

Slide switches (one end -> 5V, other end -> GND, middle -> Uno)
- Mode switch middle  -> A0   (5V side = FLY)
- Armed switch middle -> A1   (5V side = ARMED)

Potentiometers (ends -> 5V and GND, wiper -> Uno)
- Throttle -> A4, Steering -> A3  (middle position = stop / straight)
