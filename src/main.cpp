#include <Arduino.h>

#define ENCA 3
#define ENCB 2

#define IN1 6
#define IN2 5

#define switch 4

volatile int pos = 0;
long target = 0;

int goalPos = 5;
double radius = 1;

long prevT = 0;
float eprev = 0;
float eintegral = 0;

bool run = false;

// Function declarations
void readEncoder();
void drive(bool dir, float pwr);
int calcGoal(double dist);

void setup() {
  Serial.begin(9600);
  pinMode(ENCA, INPUT_PULLUP);
  pinMode(ENCB, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENCA), readEncoder, RISING); //(define pin, function call, why)
  pinMode(switch, INPUT_PULLUP);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // target = calcGoal(goalPos);
  target = 12000;

}

void loop() {

  //PID Constants
  float kp = 1;
  float ki = 0.25;
  float kd = 0.3;

  if (digitalRead(switch) == LOW){
    run = true;
  }

  // Delta T
  long currentT = micros();
  float deltaT = ((float)(currentT-prevT)) / 1.0e6;
  if (deltaT <= 0) return;
  prevT = currentT;

  //error
  int e = pos - target; // check switch sign
  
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

  if (run && abs(target - pos) >= 300){drive(dir, pwr);}
  else{
    drive(true, 0);
    eintegral = 0;
  }
  eprev = e;

  Serial.print(target);
  Serial.print(" | ");
  Serial.print(pos);
  Serial.println();

  


}

void readEncoder(){
  int b = digitalRead(ENCB);
  if (b > 0){
    pos--;
  }
  else{
    pos++;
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

int calcGoal(double dist){
  double revs = dist / radius;
  int goal = revs * 1200;
  return goal;
}


