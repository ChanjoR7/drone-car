// Drone-car "mode brain" (ESP32) - Wokwi simulation
// Simulates: RC mode switch, flight-controller ARMED signal, drive joystick,
// 4 tilt servos (wheel <-> rotor) and 2x DRV8833 wheel-motor inputs (shown as LEDs).
#include <ESP32Servo.h>

// ---- Pins (match the Build it wiring) ----
const int SERVO_PINS[4] = {4, 5, 13, 23};          // FR, RR, FL, RL tilt servos
const int DRV_A[4] = {25, 26, 27, 14};             // DRV8833 A: FR in1/in2, RR in1/in2
const int DRV_B[4] = {32, 33, 18, 19};             // DRV8833 B: FL in1/in2, RL in1/in2
const int MODE_PIN  = 34;   // RC mode switch: LOW = DRIVE, HIGH = FLY
const int ARMED_PIN = 35;   // flight controller "armed" (from FC over MSP in the real build)
const int JOY_Y = 36;       // throttle (VP)
const int JOY_X = 39;       // steering (VN)

const int TILT_DRIVE = 0;   // hoops upright = wheels
const int TILT_FLY   = 85;  // hoops flat = rotors (end stop at 85 deg)

Servo tilt[4];
float tiltNow = TILT_DRIVE;
enum Mode { DRIVE, FOLDING, FLY };
Mode mode = DRIVE;
unsigned long lastPrint = 0;

void setMotor(const int *pins, int idx, int speed) {   // speed -255..255
  int in1 = pins[idx * 2], in2 = pins[idx * 2 + 1];
  if (speed >= 0) { analogWrite(in1, speed); analogWrite(in2, 0); }
  else            { analogWrite(in1, 0);     analogWrite(in2, -speed); }
}

void stopWheels() {
  for (int i = 0; i < 2; i++) { setMotor(DRV_A, i, 0); setMotor(DRV_B, i, 0); }
}

void setup() {
  Serial.begin(115200);
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  for (int i = 0; i < 4; i++) {
    tilt[i].setPeriodHertz(50);
    tilt[i].attach(SERVO_PINS[i], 500, 2400);
    tilt[i].write(TILT_DRIVE);
  }
  pinMode(MODE_PIN, INPUT);
  pinMode(ARMED_PIN, INPUT);
  Serial.println("Drone-car mode brain ready. Mode: DRIVE");
}

void loop() {
  bool wantFly = digitalRead(MODE_PIN) == HIGH;
  bool armed   = digitalRead(ARMED_PIN) == HIGH;
  int target   = wantFly ? TILT_FLY : TILT_DRIVE;

  // SAFETY RULE 1: never move the hoops while the props are armed.
  if (armed && (int)tiltNow != target) {
    if (millis() - lastPrint > 1000) {
      Serial.println("BLOCKED: disarm before switching mode");
      lastPrint = millis();
    }
  } else if ((int)tiltNow != target) {
    // Fold slowly (about 1.5 s for the full 85 deg)
    mode = FOLDING;
    stopWheels();
    tiltNow += (target > tiltNow) ? 1 : -1;
    for (int i = 0; i < 4; i++) tilt[i].write((int)tiltNow);
    delay(18);
    if ((int)tiltNow == target) {
      mode = wantFly ? FLY : DRIVE;
      Serial.println(mode == FLY ? "Mode: FLY (hoops flat)" : "Mode: DRIVE (hoops upright)");
    }
    return;
  }

  // SAFETY RULE 2: props may only arm in FLY mode. The real FC enforces this;
  // here we just warn so you can see the rule working.
  if (armed && mode != FLY && millis() - lastPrint > 1000) {
    Serial.println("WARNING: armed in DRIVE mode - flight controller must refuse this");
    lastPrint = millis();
  }

  if (mode == DRIVE && !armed) {
    // Tank-style mixing: throttle +/- steering
    int thr   = map(analogRead(JOY_Y), 0, 4095, -255, 255);
    int steer = map(analogRead(JOY_X), 0, 4095, -255, 255);
    if (abs(thr) < 20) thr = 0;
    if (abs(steer) < 20) steer = 0;
    int left  = constrain(thr + steer, -255, 255);
    int right = constrain(thr - steer, -255, 255);
    setMotor(DRV_A, 0, right); setMotor(DRV_A, 1, right);   // FR, RR
    setMotor(DRV_B, 0, left);  setMotor(DRV_B, 1, left);    // FL, RL
    if (millis() - lastPrint > 500) {
      Serial.printf("DRIVE  left=%4d  right=%4d\n", left, right);
      lastPrint = millis();
    }
  } else {
    stopWheels();   // wheels off in FLY mode or when armed
  }
  delay(20);
}
