#include<SoftwareSerial.h>
#include<Servo.h>
int trig = 13;
int echo = 12;
int Buzz = 4;
int ledr = A2;
int servoPin = A1;
int ENA = 5;
int ENB = 6;
int IN1 = 7;
int IN2 = 8;
int IN3 = 9;
int IN4 = 10;
int vitesse = 100;
float time,distance;
Servo myservo;
float angle = 0;
int sens = 1;
unsigned long previousmillis = 0;
SoftwareSerial bluetooth(2,3);
void forward(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void backward(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void left(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void right(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void StopCar(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
void OnLight(){
  digitalWrite(ledr,HIGH);
}
void OffLight(){
  digitalWrite(ledr,LOW);
}
void reglerVitesse(){
  analogWrite(ENA, vitesse);
  analogWrite(ENB, vitesse);
}
void ForwardRight(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
void ForwardLeft(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void BackwardLeft(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void BackwardRight(){
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
float MeasureDistance(){
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  time = pulseIn(echo,HIGH,25000);
  if (time == 0){
    return 0;
  }
  distance = (0.0343*time)/2;
  return distance;
}
void RecieveCommande(){
  if (bluetooth.available()){
    char commande = bluetooth.read();
      switch(commande){
      case 'F':
      forward();
      break;
      case 'B':
      backward();
      break;
      case 'L':
      left();
      break;
      case 'R':
      right();
      break;
      case 'S':
      StopCar();
      break;
      case 'X':
      OnLight();
      break;
      case 'x':
      OffLight();
      break;
      case 'G':
      ForwardLeft();
      break;
      case 'I':
      ForwardRight();
      break;
      case 'H':
      BackwardLeft();
      break;
      case 'J':
      BackwardRight();
      break;
      case '0':
      vitesse = 25;
      reglerVitesse();
      break;
      case '1':
      vitesse = 50;
      reglerVitesse();
      break;
      case '2':
      vitesse = 75;
      reglerVitesse();
      break;
      case '3':
      vitesse = 100;
      reglerVitesse();
      break;
      case '4':
      vitesse = 125;
      reglerVitesse();
      break;
      case '5':
      vitesse = 150;
      reglerVitesse();
      break;
      case '6':
      vitesse = 175;
      reglerVitesse();
      break;
      case '7':
      vitesse = 200;
      reglerVitesse();
      break;
      case '8':
      vitesse = 225;
      reglerVitesse();
      break;
      case '9':
      vitesse = 250;
      reglerVitesse();
      break;          
    }
  }
}
void Rotation(){
  if (millis() - previousmillis >= 15){
    previousmillis = millis();
    angle+=sens;
    myservo.write(angle);
    if (angle>=90){
      sens = -1;
    }
    if (angle<=0){
      sens = 1;
    }
  }
}
void setup(){
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  pinMode(ledr,OUTPUT);
  for (int i = 4; i<=10; i++){
    pinMode(i, OUTPUT);
  }
  Serial.begin(9600);
  myservo.attach(servoPin);
  myservo.write(0);
  bluetooth.begin(9600);
  reglerVitesse();
}
void loop(){
  RecieveCommande();
  float d = MeasureDistance();
  if (d>0 && d<7){
    StopCar();
  }
  Rotation();
}
