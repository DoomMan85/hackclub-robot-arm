#include <Stepper.h>

#include <Servo.h>

int servopin1 = 3;
int servopin2 = 5;
int servopin3 = 6;
int potpin1 = A1;
int potpin2 = A2;
int potpin3 = A3;
int potpin4 = A0;
#define STEPS 32
#define IN1 9
#define IN2 10
#define IN3 11
#define IN4 12
#define joystick A0
Stepper stepper(STEPS,IN1,IN2,IN3,IN4);
Servo servo1;
Servo servo2;
Servo servo3;

void setup() {
  // put your setup code here, to run once:
servo1.attach(servopin1);
servo2.attach(servopin2);
servo3.attach(servopin3);
}

void loop() {
  // put your main code here, to run repeatedly:
int reading1 = analogRead(potpin1);
int reading2 = analogRead(potpin2);
int reading3 = analogRead(potpin3);
int angle1 = map(reading1,0,1023,0,180);
int angle2 = map(reading2,0,1023,0,180);
int angle3 = map(reading3,0,1023,0,180);
servo1.write(angle1);
servo2.write(angle2);
servo3.write(angle3);
int val = analogRead(joystick);
if((val > 500) && (val < 523))
{
 digitalWrite(IN1,LOW);
 digitalWrite(IN2,LOW);
 digitalWrite(IN3,LOW);
 digitalWrite(IN4,LOW);
}
else {
  while (val>= 523){
  int speed_=map(val,523,1023,5,500);
  stepper.setSpeed(speed_);
  stepper.step(1);
  val = analogRead(joystick);
}
 while (val<= 500){
   int speed_=map(val,500,0,5,500);
  stepper.setSpeed(speed_);
  stepper.step(-1);
  val = analogRead(joystick);
  }
 }
}