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

  //motor1.setSpeed(SPEED_LIMIT_HIGH);
  //motor3.setSpeed(SPEED_LIMIT_LOW);
  //motor1.run(FORWARD);
  //motor3.run(FORWARD);
  //motor1.run(RELEASE);
  //motor3.run(RELEASE);

  SpeedMeasureInit();
}

void loop0() {
  static int l_dir = 1;
  Ghoomar_Stright(200, 200, 50, l_dir);
  delay(5000);
  SpeedMeasurePrintParam();
  l_dir = l_dir * (-1);
  SpeedMeasurePrint();    
}

void loop1() {
  Ghoomar_test();  
  int i;  
  static int l_dir = -1;
  for(i = 0; i < 4; i++) {
    Ghoomar_Stright(250, 250, 50, l_dir);
    delay(5000);
    SpeedMeasurePrintParam();
    l_dir = l_dir * (-1);
    SpeedMeasurePrint();    
  }
}

void loop() {
  int l_dist;
  m_update_speed = 0;
  motor1.setSpeed(200);
  motor3.setSpeed(200);

  while((l_dist = MeasureDistance()) > STOP_DIST)
    Ghoomar_Go();
  Ghoomar_Stop();  
  {
    loop_ultrasonic(&g_dist);
    Ghoomer_turn(&g_dist);
    delay(1000);
  }
  //while(1);
}
