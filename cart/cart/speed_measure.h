
#include "PinChangeInterrupt.h"

#define M1_ENCODER_PIN 16   // Connect the encoder's signal pin to Arduino A2 (Interrupt 0)
#define M3_ENCODER_PIN 17   // Connect the encoder's signal pin to Arduino A3 (Interrupt 0)
#define SLOTS_PER_REV 20 // Number of slots on your encoder wheel

#define SPEED_LIMIT_LOW (170)
#define SPEED_LIMIT_HIGH (250)

unsigned int m1_pulseCount = 0;
unsigned int m3_pulseCount = 0;
unsigned int m_endCount = -1;

unsigned int m1_speed = 250;
unsigned int m3_speed = 250;

void m1_countPulse() {
  m1_pulseCount++;

  //if(m1_pulseCount & 0x40) m1_pulseCount++;

  // update speed
  int l_diff = m1_pulseCount - m3_pulseCount;
  m1_speed = m1_speed - 2*l_diff;
  if(m1_speed < SPEED_LIMIT_LOW) m1_speed = SPEED_LIMIT_LOW;
  if(m1_speed > SPEED_LIMIT_HIGH) m1_speed = SPEED_LIMIT_HIGH;
  
  motor1.setSpeed(m1_speed);
  
  if(m1_pulseCount > m_endCount)
    motor1.run(RELEASE);
}

void m3_countPulse() {
  m3_pulseCount++;

  // update speed
  int l_diff = m3_pulseCount - m1_pulseCount;
  m3_speed = m3_speed - 2*l_diff;
  if(m3_speed < SPEED_LIMIT_LOW) m3_speed = SPEED_LIMIT_LOW;
  if(m3_speed > SPEED_LIMIT_HIGH) m3_speed = SPEED_LIMIT_HIGH;
  
  motor3.setSpeed(m3_speed);
  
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
}

void SpeedMeasurePrint(void)
{
  Serial.print("Pulse: ");
  Serial.print(m1_pulseCount);
  Serial.print(" : ");
  Serial.println(m3_pulseCount);  

  m1_pulseCount = 0;
  m3_pulseCount = 0;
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
}
