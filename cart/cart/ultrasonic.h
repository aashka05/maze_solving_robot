#include <Servo.h>

typedef struct
{
  int st;
  int lf;
  int rt;
} TypeDist;

Servo servo;

int angle = 90;
const int g_us_echo = 14;
const int g_us_trig = 15;

#define VIEW            (80)
#define OFFSET          (10)
#define START_ANGLE     (90-VIEW+OFFSET)
#define END_ANGLE       (90+VIEW+OFFSET)
#define STRAIGHT_ANGLE  ((START_ANGLE+END_ANGLE)/2)

int MeasureDistance() {
  digitalWrite(g_us_trig, LOW);
  delayMicroseconds(2);
  digitalWrite(g_us_trig, HIGH);
  delayMicroseconds(10);

  // TODO mask interrupts
  noInterrupts();
  digitalWrite(g_us_trig, LOW);

  float duration = pulseIn(g_us_echo, HIGH);
  // TODO unmask interrupts
  interrupts();
  
  float distance = (duration*.0343)/2;
  Serial.print("Distance: ");
  Serial.println(int(distance));
  delay(100);

  return int(distance);
}

void setup_ultrasonic(void)
{
  // ultrasonic init
  pinMode(g_us_trig, OUTPUT);
  pinMode(g_us_echo, INPUT);
  servo.write(angle);               
  delay(15);                   
}
  

void loop_ultrasonic(TypeDist* a_dist)
{
 // scan from 0 to 180 degrees
  Serial.print("Straight: ");
  a_dist->st = MeasureDistance();                 
  for(angle = STRAIGHT_ANGLE; angle <= END_ANGLE; angle++)  
  {                                  
    servo.write(angle);               
    delay(3);                   
  } 
  delay(300);  

  Serial.print("Left: ");
  a_dist->lf = MeasureDistance();
  // now scan back from 180 to 0 degrees
  for(angle = END_ANGLE; angle >= START_ANGLE; angle--)    
  {                                
    servo.write(angle);           
    delay(3);       
  } 
  delay(300);                   

  Serial.print("Right: ");
  a_dist->rt = MeasureDistance();
  // now scan back from 180 to 0 degrees
  for(angle = START_ANGLE; angle <= STRAIGHT_ANGLE; angle++)    
  {                                
    servo.write(angle);           
    delay(3);       
  } 
  delay(3000);                   
}  
