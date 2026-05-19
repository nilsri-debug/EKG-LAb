#include <Arduino.h>
#include <Arduino.h>
#include <Wire.h>
#include "SSD1306Wire.h" // Bibliothek von Daniel Eichhorn (ThingPulse)
SSD1306Wire display(0x3c, 21, 22);
//Timer variables
volatile bool flag_20ms ;
int ms_counter = 0;
hw_timer_t * timer = NULL;

int GPIO_1ms_INT = 2; // GPIO pin for 1ms interrupt
int adcPin =33;

int value = 0;
float winkel = 0.0;
int xPos = 0;

// Konstante für 1 Hz bei einem 20ms-Takt (50 Schritte für 2*PI)
const float schrittweite = (2.0 * PI) / 50.0; 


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
  //pins configuration
  pinMode(GPIO_1ms_INT, OUTPUT);
  pinMode(adcPin, INPUT);

  // start oled
  display.init();
  display.flipScreenVertically();;
  display.clear();
  display.display();

  //timer setup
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
    flag_20ms = false;

    winkel += schrittweite; // Increment the angle for the sine wave
    if (winkel >= 2.0 * PI) 
    {
      winkel -= 2.0 * PI; // Überlaufschutz für Endlosschleife
    }
    value = (int)(127.5 * (1 + sin(winkel)));
    dacWrite(25, value);
    
    
    int adcWert = analogRead(adcPin);

    float Vin = (adcWert / 4095.0) * 3.3;
    Serial.printf("DAC: %d ADC: %6.3f\n", value, Vin);

    int yDisplay = 55 - (int)((adcWert / 4095.0) * 45.0);

    display.setPixel(xPos, yDisplay);
    display.display();
    xPos++;
    if(xPos >= 128)
    {
      xPos = 0;
      display.clear();
    }
    

  }

}