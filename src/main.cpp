#include <Arduino.h>

// put function declarations here:
//int myFunction(int, int);

uint16_t counter = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Helloworld");
}

void loop() {
  // put your main code here, to run repeatedly:
  counter++;
  Serial.print("Loop:");
  Serial.println(counter);
  delay(1000);
}