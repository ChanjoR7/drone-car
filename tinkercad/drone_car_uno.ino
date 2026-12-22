// Drone-car "mode brain" - Tinkercad Circuits version (Arduino Uno)
// Real build uses an ESP32; Tinkercad only has the Uno, so pins differ.
//
// Simulates: mode switch, flight-controller ARMED signal, throttle + steering
// pots, 4 tilt servos (wheel <-> rotor), 4 wheel motors via one L293D
// (left pair and right pair share a channel each).
#include <Servo.h>

const int SERVO_PINS[4] = {2, 4, 7, 8};   // FR, RR, FL, RL tilt servos
// L293D: channel 1 = LEFT wheels, channel 2 = RIGHT wheels
const int L_EN = 9,  L_IN1 = 12, L_IN2 = 13;  // L293D pins 1, 2, 7 (D9 = PWM)
const int R_EN = 6,  R_IN1 = 10, R_IN2 = 11;  // L293D pins 9, 10, 15
const int MODE_PIN  = A0;  // slide switch: LOW = DRIVE, HIGH = FLY
const int ARMED_PIN = A1;  // slide switch: HIGH = props armed
const int THR_PIN   = A4;  // throttle pot (middle = stop) - A4 in Tinkercad build
const int STEER_PIN = A3;  // steering pot (middle = straight)

const int TILT_DRIVE = 0;    // hoops upright = wheels
const int TILT_FLY   = 85;   // hoops flat = rotors

Servo tilt[4];
int tiltNow = TILT_DRIVE;
enum Mode { DRIVE, FOLDING, FLY };
Mode mode = DRIVE;
unsigned long lastPrint = 0;

void side(int en, int in1, int in2, int speed) {   // speed -255..255
  digitalWrite(in1, speed > 0);
  digitalWrite(in2, speed < 0);
  analogWrite(en, abs(speed));
}

void stopWheels() { side(L_EN, L_IN1, L_IN2, 0); side(R_EN, R_IN1, R_IN2, 0); }

bool every(int ms) {
  if (millis() - lastPrint > (unsigned long)ms) { lastPrint = millis(); return true; }
  return false;
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) { tilt[i].attach(SERVO_PINS[i]); tilt[i].write(TILT_DRIVE); }
  int outs[] = {L_EN, L_IN1, L_IN2, R_EN, R_IN1, R_IN2};
  for (int i = 0; i < 6; i++) pinMode(outs[i], OUTPUT);
  pinMode(MODE_PIN, INPUT);
  pinMode(ARMED_PIN, INPUT);
  Serial.println("Drone-car ready. Mode: DRIVE");
}

void loop() {
  bool wantFly = digitalRead(MODE_PIN) == HIGH;
  bool armed   = digitalRead(ARMED_PIN) == HIGH;
  int target   = wantFly ? TILT_FLY : TILT_DRIVE;

  // SAFETY RULE 1: never fold or unfold while the props are armed
  if (tiltNow != target) {
    if (armed) {
      stopWheels();
      if (every(1000)) Serial.println("BLOCKED: disarm before switching mode");
      return;
    }
    mode = FOLDING;
    stopWheels();
    tiltNow += (target > tiltNow) ? 1 : -1;
    for (int i = 0; i < 4; i++) tilt[i].write(tiltNow);
    delay(18);   // about 1.5 s for the full fold
    if (tiltNow == target) {
      mode = wantFly ? FLY : DRIVE;
      Serial.println(mode == FLY ? "Mode: FLY (hoops flat)" : "Mode: DRIVE (hoops upright)");
    }
    return;
  }

  // SAFETY RULE 2: props may only be armed in FLY mode
  if (armed && mode != FLY && every(1000))
    Serial.println("WARNING: armed in DRIVE mode - flight controller must refuse this");

  if (mode == DRIVE && !armed) {
    int thr   = map(analogRead(THR_PIN),   0, 1023, -255, 255);
    int steer = map(analogRead(STEER_PIN), 0, 1023, -255, 255);
    if (abs(thr) < 25) thr = 0;
    if (abs(steer) < 25) steer = 0;
    int left  = constrain(thr + steer, -255, 255);
    int right = constrain(thr - steer, -255, 255);
    side(L_EN, L_IN1, L_IN2, left);
    side(R_EN, R_IN1, R_IN2, right);
    if (every(500)) { Serial.print("DRIVE left="); Serial.print(left); Serial.print(" right="); Serial.println(right); }
  } else {
    stopWheels();   // wheels off in FLY mode or when armed
  }
  delay(20);
}
