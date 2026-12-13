#include <Arduino.h>

#define ENCA 3
#define ENCB 2

#define IN1 5
#define IN2 6

int pos = 0;
int target = 0;

int goalPos = 5;
double radius = 1;

long prevT = 0;
float eprev = 0;
float eintegral = 0;



void setup() {
  Serial.begin(9600);
  pinMode(ENCA, INPUT);
  pinMode(ENCB, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCA), readEncoder, RISING); //(define pin, function call, why)
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  target = calcGoal(radius, goalPos);

}

void loop() {
  Serial.println(pos);

  //PID Constants
  float kp = 1;
  float ki = 0;
  float kd = 0;

  // Delta T
  long currentT = micros();
  float deltaT = ((float)(currentT-prevT)) / 1.0e6;
  prevT = currentT;

  //error
  int e = target - pos; // check switch sign
  
  //derivative
  float dedt = (e-eprev) / deltaT;

  //integral
  eintegral = eintegral + e*deltaT;

  //control signal
  float u = kp*e + kd*dedt + ki*eintegral;


  //motor control

  float pwr = fabs(u);
  if (pwr>255){
    pwr = 255;
  }
  
  bool dir = true;
  if (u<0){
    dir = false;
  }

  drive(dir, pwr);

  eprev = e;

  Serial.print(target);
  Serial.print(" | ");
  Serial.print(pos);
  Serial.println();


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

void drive(bool dir, int pwm){
  // int percent = constrain(pwm_percent, 0, 100);
  // int pwm = (percent / 100) * 255;
  if (dir){
    analogWrite(IN1, pwm);
    analogWrite(IN2, LOW);

  }else{
    analogWrite(IN1, LOW);
    analogWrite(IN2, pwm);
  }
}

int calcGoal(double radius, double dist){
  double revs = dist / radius;
  int goal = revs * 600;
  return goal;
}