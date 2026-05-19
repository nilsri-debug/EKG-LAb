#include <Arduino.h>


volatile bool flag_20ms ;
int ms_counter = 0;
hw_timer_t * timer = NULL;
int GPIO_1ms_INT = 2; // GPIO pin for 1ms interrupt
int GPIO_1sec_INT = 2; // GPIO pin for 1sec interrupt
int value = 0;

// Konstante für 1 Hz bei einem 20ms-Takt (50 Schritte für 2*PI)
const float schrittweite = (2.0 * PI) / 50.0; 
float winkel = 0.0;

void IRAM_ATTR onTimer()
{
  digitalWrite(GPIO_1ms_INT, HIGH);   // Set the GPIO pin High to see that the interrupt is working
  ms_counter++;

  if(ms_counter%20 ==0)
  {
    flag_20ms = true;
  }

  digitalWrite(GPIO_1ms_INT, LOW);
}
void setup() 
{
  Serial.begin(115200);
  timer= timerBegin(0, 80, true);
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 1000, true);
  delay(100);
  timerAlarmEnable(timer);
 
}

void loop() 
{
  if(flag_20ms)
  {
    winkel += schrittweite; // Increment the angle for the sine wave
    digitalWrite(GPIO_1sec_INT, HIGH);
    flag_20ms = false;
    value = (int)(127.5 * (1 + sin(winkel)));
    dacWrite(25, value);
    Serial.println("DAC ");

  }

}