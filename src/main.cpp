#include <Arduino.h>

#define ENCA 3
#define ENCB 2

#define IN1 5
#define IN2 6

#define switch 4

volatile int pos = 0;
int target = 0;

int goalPos = 5;
double radius = 1;

long prevT = 0;
float eprev = 0;
float eintegral = 0;

bool run = false;

void setup() {
  Serial.begin(9600);
  pinMode(ENCA, INPUT);
  pinMode(ENCB, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENCA), readEncoder, RISING); //(define pin, function call, why)
  pinMode(switch, INPUT_PULLUP);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  target = calcGoal(radius, goalPos);

}

void loop() {

  //PID Constants
  float kp = 1;
  float ki = 0;
  float kd = 0;

  if (digitalRead(switch) == LOW){
    run = true;
  }

  // Delta T
  long currentT = micros();
  float deltaT = ((float)(currentT-prevT)) / 1.0e6;
  if (deltaT <= 0) return;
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

  if (run){drive(dir, pwr);}

  eprev = e;

  Serial.print(target);
  Serial.print(" | ");
  Serial.print(pos);
  Serial.println();

  if (abs(target - pos) < 3){
    drive(true, 0);
    eintegral = 0;
  }


}

void readEncoder(){
  int b = digitalRead(ENCB);
  if (b > 0){
    pos++;
  }
  else{
    pos--;
  }

}

void drive(bool dir, float pwr){
  int pwm = constrain(pwr, 0, 255);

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