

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
  SpeedMeasureSetCount(9);
  delay(200);
  motor3.run(BACKWARD);
  motor1.run(FORWARD);
  delay(200);
  motor1.setSpeed(SPEED_LIMIT_MAX);
  motor3.setSpeed(SPEED_LIMIT_MAX);
}

void Ghoomar_right90(void)
{
  Serial.print("Right");
  SpeedMeasureSetCount(9);
  delay(200);
  motor3.run(FORWARD);
  motor1.run(BACKWARD);
  delay(200);
  motor1.setSpeed(SPEED_LIMIT_MAX);
  motor3.setSpeed(SPEED_LIMIT_MAX);
}

void Ghoomar_left_right()
{
  int i;
  for(i = 0; i < 5; i++)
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
  Serial.print("Right");
  SpeedMeasureSetCount(a_dist);
  delay(200);
  motor1.setSpeed(a_m1_speed);
  motor3.setSpeed(a_m3_speed);  
  if(a_dir > 0)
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
