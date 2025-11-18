
#define Trun90_COUNT  (15)
#define STOP_DIST     (14)

void Ghoomar1(void)
{
  //loop_ultrasonic();
  SpeedMeasureSetCount(-1);
  motor1.setSpeed(SPEED_LIMIT_MAX);
  motor1.run(FORWARD);
  delay(3000);
  motor1.run(BACKWARD);
  delay(3000);
  motor1.run(RELEASE);

  motor3.setSpeed(SPEED_LIMIT_MAX);
  motor3.run(BACKWARD);
  delay(3000);
  motor3.run(FORWARD);
  delay(3000);
  motor3.run(RELEASE);
}

void Ghoomar2(void)
{
  SpeedMeasureSetCount(-1);
  motor1.setSpeed(SPEED_LIMIT_MAX);
  motor3.setSpeed(SPEED_LIMIT_MAX);

  motor1.run(FORWARD);
  motor3.run(BACKWARD);
  delay(3000);
  motor1.run(BACKWARD);
  motor3.run(FORWARD);
  delay(3000);
  motor1.run(RELEASE);
  motor3.run(RELEASE);
  delay(1000);
}

void Ghoomar_left90(void)
{
  Serial.print("Left");
  SpeedMeasureSetCount(Trun90_COUNT);
  delay(200);
  //motor1.run(FORWARD);
  motor3.run(BACKWARD);
  //delay(200);
  //motor1.setSpeed(SPEED_LIMIT_MAX);
  motor3.setSpeed(250); //SPEED_LIMIT_MAX);
}

void Ghoomar_right90(void)
{
  Serial.print("Right");
  SpeedMeasureSetCount(Trun90_COUNT);
  delay(200);
  motor1.run(BACKWARD);
  //motor3.run(FORWARD);
  //delay(200);
  motor1.setSpeed(250); //SPEED_LIMIT_MAX);
  //motor3.setSpeed(SPEED_LIMIT_MAX);
}

void Ghoomar_left_right()
{
  int i;
  for (i = 0; i < 5; i++)
  {
    Ghoomar_left90();
    delay(2000);
    Ghoomar_right90();
    delay(2000);
  }
}

void Ghoomar_test(void)
{
  Ghoomar1();
  delay(2000);
  Ghoomar2();
  delay(2000);
  Ghoomar_left_right();
  delay(2000);
}

void Ghoomar_Stright(int a_m1_speed, int a_m3_speed, int a_dist, int a_dir)
{
  Serial.print("Stright");
  SpeedMeasureSetCount(a_dist);
  delay(200);
  motor1.setSpeed(a_m1_speed);
  motor3.setSpeed(a_m3_speed);
  if (a_dir > 0)
  {
    motor3.run(BACKWARD);
    motor1.run(BACKWARD);
  }
  else
  {
    motor3.run(FORWARD);
    motor1.run(FORWARD);
  }
}

void Ghoomar_Go()
{
  SpeedMeasureSetCount(-1);
  motor3.run(BACKWARD);
  motor1.run(BACKWARD);  
}

void Ghoomar_Stop()
{
  motor1.run(RELEASE);
  motor3.run(RELEASE);  
}

void Ghoomer_turn(const TypeDist* a_dist)
{
  Serial.print("Ghoomer_turn");
  if (a_dist->st <= STOP_DIST)
  {
    Serial.print("Ghoomer_turn start");
    if (a_dist->lf > a_dist->rt)
    {
      Ghoomar_left90();
      delay(500);
      Serial.print("Ghoomer_turn Left");
    }
    else
    {
      Ghoomar_right90();
      delay(500);
      Serial.print("Ghoomer_turn Right");
    }
  }
}
