#include <AFMotor.h>

// Adafruit Motor Shield 1.0.1
// PinChangeInterrupt 1.2.9

AF_DCMotor motor1(1, MOTOR12_1KHZ);
//AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR12_1KHZ);
//AF_DCMotor motor4(4,  MOTOR12_1KHZ);

#include "ultrasonic.h"
#include "speed_measure.h"
#include "ghoomar.h"

//const  int LeftMotorForward = 2;
//const int LeftMotorBackward = 3;
//const int RightMotorForward  = 4;
//const int RightMotorBackward = 5;

const int g_servo_ctrl = 10;  // digital pin index
TypeDist g_dist;

void setup() {
  // servo init
  servo.attach(g_servo_ctrl);
  servo.write(angle);

  setup_ultrasonic();
  Serial.begin(115200);

  //  pinMode(RightMotorForward, OUTPUT);
  //  pinMode(LeftMotorForward,  OUTPUT);
  //  pinMode(LeftMotorBackward, OUTPUT);
  //  pinMode(RightMotorBackward,  OUTPUT);

  motor1.setSpeed(SPEED_LIMIT_MAX);
  motor3.setSpeed(SPEED_LIMIT_MAX);
  //motor1.run(FORWARD);
  //motor3.run(FORWARD);
  motor1.run(RELEASE);
  motor3.run(RELEASE);

  SpeedMeasureInit();
}

void loop() {
  int l_dir = 1;
  while(1)
  {
    // demo 1 Ghoomar_test();
    //loop_ultrasonic(&g_dist);
    //while(!SpeedMeasureStop());
    //Ghoomar_left_right();
    //SpeedMeasurePrint();
    
    Ghoomar_Stright(SPEED_LIMIT_HIGH, SPEED_LIMIT_LOW, 100, l_dir);
    delay(10000);
    SpeedMeasurePrintParam();
    l_dir = l_dir * (-1);
  }
}
