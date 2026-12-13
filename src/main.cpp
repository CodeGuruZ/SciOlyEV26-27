#include <Arduino.h>

#define ENCA 3
#define ENCB 2

#define IN1 5
#define IN2 6

int pos = 0;

int goalPos = 6000;

void setup() {
  Serial.begin(9600);
  pinMode(ENCA, INPUT);
  pinMode(ENCB, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCA), readEncoder, RISING); //(define pin, function call, why)
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);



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

void drive(bool dir, int pwm_percent){
  int percent = constrain(pwm_percent, 0, 100);
  int pwm = (percent / 100) * 255;
  if (dir){
    analogWrite(IN1, pwm);
    analogWrite(IN2, LOW);

  }else{
    analogWrite(IN1, LOW);
    analogWrite(IN2, pwm);
  }
}