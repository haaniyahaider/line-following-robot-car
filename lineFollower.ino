// Simple white-line follower: 3 IR sensors + L298N with speed control on ENA/ENB.

// ---------- IR sensors (viewed from behind the robot) ----------
const int IR_LEFT   = 2;
const int IR_MIDDLE = 3;
const int IR_RIGHT  = 4;

// What a sensor reads over white. Most IR modules give LOW on white.
// If the robot behaves as if it's following black, change this to HIGH.
const int WHITE = LOW;

// ---------- L298N (remove the ENA and ENB jumper caps) ----------
const int ENA = 10;   // right motor speed (PWM)
const int IN1 = 9;    // right motor direction
const int IN2 = 8;
const int ENB = 5;    // left motor speed (PWM)
const int IN3 = 11;   // left motor direction
const int IN4 = 12;

// ---------- Speeds (0-255) ----------
const int SPEED      = 150;   // about 60%
const int SLOW_SPEED = 60;    // the slowed-down wheel when turning

void setSpeed(int leftSpeed, int rightSpeed) {
  analogWrite(ENB, leftSpeed);
  analogWrite(ENA, rightSpeed);
}

void setup() {
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_MIDDLE, INPUT);
  pinMode(IR_RIGHT, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Both motors always turn forward; only their speed changes
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  setSpeed(0, 0);
}

void loop() {
  bool left   = digitalRead(IR_LEFT) == WHITE;
  bool middle = digitalRead(IR_MIDDLE) == WHITE;
  bool right  = digitalRead(IR_RIGHT) == WHITE;

  if (left && middle && right) {
    setSpeed(0, 0);                   // all white: stop until something changes
  } else if (middle) {
    setSpeed(SPEED, SPEED);           // middle sees white: forward
  } else if (left && !right) {
    setSpeed(SLOW_SPEED, SPEED);      // only left sees white: slow the left motor
  } else if (right && !left) {
    setSpeed(SPEED, SLOW_SPEED);      // only right sees white: slow the right motor
  } else {
    setSpeed(0, 0);                   // no white (or left + right only): stop
  }
}
