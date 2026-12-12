
#include <Servo.h>
#include <Arduino.h>
//Encoders
#define ENCODER_LEFT 2 
#define ENCODER_RIGHT 3 
// Volatile variables for Interrupts
volatile long pulseCountL = 0;
volatile long pulseCountR = 0;
// Tuning Constants 
const int Pulse1 = 45;  
const int Pulse2 = 72; 
// Motor Pins
#define ENA 5
#define IN1 8
#define IN2 13 
#define IN3 9 
#define IN4 7
#define ENB 6
int speed = 105; // default movement speed
// Vertical Motor Pins
#define V_IN1 A2 
#define V_IN2 A3 
#define V_EN 11
// IR Sensors
#define IR_LEFT 12 
#define IR_RIGHT 4
// Gripper
Servo gripper;
// Ultrasonic
#define TRIG A1
#define ECHO A0
// State Flags
bool hasObject = false;  // True if robot is holding object
bool isBusy = false;  // true when picking, releasing, rotating, bypassing
// Setup
void setup() {
  //Encoders
  pinMode(ENCODER_LEFT, INPUT_PULLUP);
  pinMode(ENCODER_RIGHT, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENCODER_LEFT), countLeft, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_RIGHT), countRight, RISING);

  // Motors
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // IR sensors
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  // Vertical motor
  pinMode(V_IN1, OUTPUT);
  pinMode(V_IN2, OUTPUT);
  pinMode(V_EN, OUTPUT);

  // Ultrasonic
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Gripper
  gripper.attach(10); 
  gripper.write(0); 
}
// Loop
void loop() {
  if (!isBusy) {
    followLine();
  }
}
// Line Following
void followLine() {
  if (isBusy) return;

  int left = digitalRead(IR_LEFT);
  int right = digitalRead(IR_RIGHT);
  long distance = readDistance();

  // Check for obstacle when on line 
  if (left == LOW && right == LOW && distance > 0 && distance <= 29) {
    bypassObject();
    return; 
  }

  // Normal line-following logic
  if (left == LOW && right == LOW) {
    forward();
  }
  else if (left == HIGH && right == LOW) {
    leftTurn();
  }
  else if (left == LOW && right == HIGH) {
    rightTurn();
  }
  else if (left == HIGH && right == HIGH) {
    stopMotors();
    isBusy = true;

    if (!hasObject) {
      pickObject();
      hasObject = true;
    } else {
      releaseObject();
      hasObject = false;
    }

    isBusy = false;
    stopMotors();
  }
}
// Pick Object Function
void pickObject() {
  gripper.write(90); // open gripper
  delay(900);

  // Move vertical motor DOWN
  digitalWrite(V_IN1, LOW);
  digitalWrite(V_IN2, HIGH);
  analogWrite(V_EN, 50);
  delay(1000);
  analogWrite(V_EN, 0);

  gripper.write(0); // close gripper
  delay(900);

  // Move vertical motor UP
  digitalWrite(V_IN1, HIGH);
  digitalWrite(V_IN2, LOW);
  analogWrite(V_EN, 88);
  delay(1000);
  analogWrite(V_EN, 0);

  backward();
  delay(600);
  stopMotors();
  delay(300);

  rotate180();
}

// Release Object Function
void releaseObject() {
  // Move vertical motor DOWN
  digitalWrite(V_IN1, LOW);
  digitalWrite(V_IN2, HIGH);
  analogWrite(V_EN, 50);
  delay(1000);
  analogWrite(V_EN, 0);

  gripper.write(90); // open gripper
  delay(900);

  // Move vertical motor UP
  digitalWrite(V_IN1, HIGH);
  digitalWrite(V_IN2, LOW);
  analogWrite(V_EN, 88);
  delay(1000);
  analogWrite(V_EN, 0);

  gripper.write(0); // close gripper
  delay(900);

  backward();
  delay(600);
  stopMotors();
  delay(300);

  rotate180();
}

// Movement Functions
void forward() {  // moves forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void leftTurn() { // moves left on the spot
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void rightTurn() { // moves right on the spot
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void backward() {
 digitalWrite(IN1, LOW);
 digitalWrite(IN2, HIGH);
 digitalWrite(IN3, LOW);
 digitalWrite(IN4, HIGH);
 analogWrite(ENA, speed);
 analogWrite(ENB, speed);
}
// Rotation Function
void rotate180() {
  int oldSpeed = speed;
  speed = 140;

  rightTurn();
  delay(300);

  while (!(digitalRead(IR_LEFT) == LOW && digitalRead(IR_RIGHT) == HIGH)) {
    delay(20); 
  }
  stopMotors();  
  forward();
  delay(300);     
  stopMotors();

  speed = oldSpeed;
}
// Ultrasonic Function
long readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000); // timeout 30ms
  return duration * 0.034 / 2; // cm
}
  // ISR functions for bypass function
void countLeft() {
   pulseCountL++;
 }
void countRight() {
   pulseCountR++; 
}
// Helper function to move by encoder count
void moveByPulse(int targetPulses, void (*moveFunc)()) {
  pulseCountL = 0;
  pulseCountR = 0;
  moveFunc(); 
  while ((pulseCountL + pulseCountR) / 2 < targetPulses) {
  }
  stopMotors();
}
// Obstacle Bypass
void bypassObject() {
  isBusy = true;
  stopMotors();
  delay(200);
  //Turn 50 degrees Right
  moveByPulse(Pulse1, rightTurn);
  // Move forward
  forward();
  delay(2700); 
  stopMotors();
  //Turn Left 
  moveByPulse(Pulse2, leftTurn);
  //Move forward until sensors find the line again
  forward();
  while (digitalRead(IR_LEFT) == LOW && digitalRead(IR_RIGHT) == LOW) {
    // Keep moving until a sensor hits the line (HIGH)
  }
  stopMotors();
  isBusy = false;
}


