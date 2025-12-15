#include <Servo.h>

/* ---------- PIN DEFINITIONS ---------- */
#define TRIG_PIN 5
#define ECHO_PIN 18
#define SERVO_PIN 13

#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

/* ---------- OBJECTS ---------- */
Servo scanServo;

/* ---------- CONSTANTS ---------- */
int obstacleDistance = 25; // cm

/* ---------- FUNCTION: MOTOR CONTROL ---------- */
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

/* ---------- FUNCTION: ULTRASONIC ---------- */
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  long distance = duration * 0.034 / 2;
  return distance;
}

/* ---------- SETUP ---------- */
void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  scanServo.attach(SERVO_PIN);
  scanServo.write(90); // forward

  stopMotors();
  delay(2000);
}

/* ---------- LOOP ---------- */
void loop() {
  long frontDistance = getDistance();

  if (frontDistance > obstacleDistance || frontDistance == 0) {
    moveForward();
  } else {
    stopMotors();
    delay(300);

    // Scan Left
    scanServo.write(150);
    delay(500);
    long leftDistance = getDistance();

    // Scan Right
    scanServo.write(30);
    delay(500);
    long rightDistance = getDistance();

    // Reset Servo
    scanServo.write(90);
    delay(300);

    // Decision
    moveBackward();
    delay(500);
    stopMotors();

    if (leftDistance > rightDistance) {
      turnLeft();
      delay(500);
    } else {
      turnRight();
      delay(500);
    }
    stopMotors();
  }
}
