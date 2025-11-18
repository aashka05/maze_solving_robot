
#include "PinChangeInterrupt.h"

#define M1_ENCODER_PIN 16   // Connect the encoder's signal pin to Arduino A2 (Interrupt 0)
#define M3_ENCODER_PIN 17   // Connect the encoder's signal pin to Arduino A3 (Interrupt 0)
#define SLOTS_PER_REV 20 // Number of slots on your encoder wheel

//#define SPEED_LIMIT_MAX (200)
//#define SPEED_LIMIT_LOW (((long)(SPEED_LIMIT_MAX)*170/250))
#define SPEED_LIMIT_MAX (200)
#define SPEED_LIMIT_LOW (((long)(SPEED_LIMIT_MAX)*160/250))
#define SPEED_LIMIT_HIGH (SPEED_LIMIT_MAX)
#define SPEED_LIMIT_MID ((long)((SPEED_LIMIT_MAX+SPEED_LIMIT_LOW)/2))

unsigned int m1_pulseCount = 0;
unsigned int m3_pulseCount = 0;
unsigned int m_endCount = -1;
unsigned int m_update_speed = 1;

unsigned int m1_speed = SPEED_LIMIT_LOW;
unsigned int m3_speed = SPEED_LIMIT_MID;
#define HISTORY_LEN 512
int diff_history[HISTORY_LEN];
int diff_history_idx = 0;

void updatespeed(unsigned int* a_speed, int a_diff)
{
  //a_diff = (a_diff  & (-1));
  if(diff_history_idx < HISTORY_LEN)
  {
    diff_history[diff_history_idx] = a_diff;
    diff_history_idx++;
  }
    
  unsigned int l_speed = *a_speed;
  l_speed = l_speed - a_diff;
  if(l_speed < SPEED_LIMIT_LOW) l_speed = SPEED_LIMIT_LOW;
  if(l_speed > SPEED_LIMIT_HIGH) l_speed = SPEED_LIMIT_HIGH;

  *a_speed = l_speed;
}

void m1_countPulse() {
  m1_pulseCount++;

  if(m1_speed > SPEED_LIMIT_MAX) m1_speed = SPEED_LIMIT_MAX;

  // update speed
  int l_diff = (m1_pulseCount - m3_pulseCount);
  updatespeed(&m1_speed, l_diff);
  updatespeed(&m3_speed, -l_diff);

  if( m_update_speed ) {
    motor1.setSpeed(m1_speed);
    motor3.setSpeed(m3_speed);
  } else {
    motor1.setSpeed(135);
  }
    
  if(m1_pulseCount > m_endCount)
    motor1.run(RELEASE);
}

void m3_countPulse() {
  m3_pulseCount++;

  if(m3_speed > SPEED_LIMIT_MAX) m3_speed = SPEED_LIMIT_LOW;

  // update speed
  int l_diff = m3_pulseCount - m1_pulseCount;
  updatespeed(&m3_speed, l_diff);
  updatespeed(&m1_speed, -l_diff);
  
  if( m_update_speed ) {
    motor1.setSpeed(m1_speed);
    motor3.setSpeed(m3_speed);
  } else {
    motor3.setSpeed(175);
  }
  
  
  if(m3_pulseCount > m_endCount)
    motor3.run(RELEASE);
}

int SpeedMeasureStop(void)
{
  if(m1_pulseCount < m_endCount)
    return 0;
  if(m3_pulseCount < m_endCount)
    return 0;

  return 1;
}

void SpeedMeasureInit(void)
{
  pinMode(M1_ENCODER_PIN, INPUT_PULLUP);
  pinMode(M3_ENCODER_PIN, INPUT_PULLUP);

  {
    int l_p = digitalPinToPinChangeInterrupt(M1_ENCODER_PIN);
    if(l_p != -1) {
      attachPinChangeInterrupt(l_p, m1_countPulse, RISING); // Trigger interrupt on rising edge
      Serial.print(M1_ENCODER_PIN);
      Serial.println(" set as interrupt pin");
    } else {
      Serial.print(M1_ENCODER_PIN);
      Serial.println(" can not be set as interrupt pin");
    }
  }
  {
    int l_p = digitalPinToPinChangeInterrupt(M3_ENCODER_PIN);
    if(l_p != -1) {
      attachPinChangeInterrupt(l_p, m3_countPulse, RISING); // Trigger interrupt on rising edge
      Serial.print(M3_ENCODER_PIN);
      Serial.println(" set as interrupt pin");
    } else {
      Serial.print(M3_ENCODER_PIN);
      Serial.println(" can not be set as interrupt pin");
    }
  }

  interrupts();
}

void SpeedMeasureSetCount(int a_c)
{
  m1_pulseCount = 0;
  m3_pulseCount = 0;
  m_endCount = a_c;
  diff_history_idx = 0;
}

void SpeedMeasurePrint(void)
{
  Serial.print("Pulse: ");
  Serial.print(m1_pulseCount);
  Serial.print(" : ");
  Serial.println(m3_pulseCount);  

  Serial.print("History: ");
  for(int i = 0; i < HISTORY_LEN; i++)
  {
    Serial.print(diff_history[i]);
    Serial.print(" ");
  }
  Serial.println("History End");
  m1_pulseCount = 0;
  m3_pulseCount = 0;
  diff_history_idx = 0;
}

void SpeedMeasurePrintParam(void)
{
  Serial.print("Pulse: ");
  Serial.print(m1_pulseCount);
  Serial.print(" ");
  Serial.print(m3_pulseCount);
  Serial.print(" ");
  Serial.println(m_endCount);
  
  Serial.print("Speed: ");
  Serial.print(m1_speed);
  Serial.print(" ");
  Serial.print(m3_speed);  
  Serial.print(" ");
  Serial.print(SPEED_LIMIT_LOW);  
  Serial.print(" ");
  Serial.println(SPEED_LIMIT_HIGH);  
}
