#include <Arduino.h>
#include <TurtleReceiver.h>
#include <ESP32Servo.h>

// put function declarations here:
NetController controller;
// motors
int enA = 23; // pwm
int in1 = 18;
int in2 = 19;

int enB = 22; //pwm
int in3 = 14;
int in4 = 15;
// servos
const int servo_pin1 = 4;
const int servo_pin2 = 5;

Servo servo1;
Servo servo2;
void setup() {
  // put your setup code here, to run once:
  controller.controllerSetup();
  // Set all motor control pins to outputs
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // turn off motors - Initial state
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (controller.getJoy1Y() > 0){
    digitalWrite(enA, HIGH); // set to max speed
    digitalWrite(enB, HIGH);
    // turn on both motors
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  }
  else if (controller.getJoy1Y() < 0){ // reverse
    digitalWrite(enA, HIGH); // set to max speed
    digitalWrite(enB, HIGH);

    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);    
  }
  else if (controller.getJoy1X() < 0){ // turn left
    digitalWrite(enA, HIGH);
    digitalWrite(enB, LOW);

    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  }
  else if (controller.getJoy1X() > 0){ // turn right
    digitalWrite(enA, LOW);
    digitalWrite(enB, HIGH);

    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  } else { // stop
    digitalWrite(enA, LOW);
    digitalWrite(enB, LOW);

    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);  
  }

  // servo control
  if (controller.getA()){
    servo1.write(0); // sets servo to 0 degrees
  }
  if (controller.getB()){
    servo1.write(90); // grab block
  }
  // lift
  int angle = map(controller.getJoy2Y(), -100, 100, 0, 180); // convert joystick range to servo range
  angle = constrain(angle, 0, 180); // restrict the servo between 0 to 180
  servo2.write(angle);
  delay(20); // delay for smoothness
}

// put function definitions here:
