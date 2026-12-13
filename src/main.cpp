#include <Arduino.h>

#define ENCA 2
#define ENCB 3

int pos = 0;



void setup() {
  Serial.begin(9600);
  pinMode(ENCA, INPUT);
  pinMode(ENCB, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCA), readEncoder, RISING); //(define pin, function call, why)


}

void loop() {
  Serial.println(pos);

}

void readEncoder(){
  int b = 0;
  if (b > 0){
    pos++;
  }
  else{
    pos--;
  }

}

