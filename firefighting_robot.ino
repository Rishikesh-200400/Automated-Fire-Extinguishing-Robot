#include <Servo.h>
Servo myservo;
int pos=0;
#define TRIG_PIN 11
#define ECHO_PIN 13
#define RELAY_PIN 10
void setup() {
pinMode(2,INPUT);//center
pinMode(3,INPUT);//right
pinMode(4,INPUT);//left
Serial.begin(9600);
pinMode(10, OUTPUT);//pump
digitalWrite(RELAY_PIN, HIGH);
pinMode(5,OUTPUT);
pinMode(6,OUTPUT);
pinMode(7,OUTPUT);
pinMode(8,OUTPUT);
pinMode(TRIG_PIN, OUTPUT);
pinMode(ECHO_PIN, INPUT);
myservo.attach(9);
}
int distanceMes()
{
 long duration;
 int distance;
 digitalWrite(TRIG_PIN, LOW);
 delayMicroseconds(2);
 digitalWrite(TRIG_PIN, HIGH);
 delayMicroseconds(10);
 digitalWrite(TRIG_PIN, LOW);
 // Measure the duration of the echo pulse
 duration = pulseIn(ECHO_PIN, HIGH);
// Convert time to distance (Speed of sound = 343 m/s or 0.0343 cm/µs)
 distance = (duration * 0.0343) / 2;
 return distance;
}
void MotorForward()
{
 digitalWrite(5,HIGH);
 digitalWrite(6,LOW);
 digitalWrite(7,HIGH);
 digitalWrite(8,LOW);
}
void MotorBackward()
{
 digitalWrite(5,LOW);
 digitalWrite(6,HIGH);
 digitalWrite(7,LOW);
 digitalWrite(8,HIGH);
}
void MotorLeft()
{
 digitalWrite(5,HIGH);
 digitalWrite(6,LOW);
 digitalWrite(7,LOW);
 digitalWrite(8,HIGH);
}
void MotorRight()
{
 digitalWrite(5,LOW);
 digitalWrite(6,HIGH);
 digitalWrite(7,HIGH);
 digitalWrite(8,LOW);
}
void stop()
{
 digitalWrite(5,LOW);
digitalWrite(6,LOW);
 digitalWrite(7,LOW);
 digitalWrite(8,LOW);
}
void sweep()
{
 if (!digitalRead(2))
 {
 for (pos = 0; pos <= 120; pos += 1)
 {
 digitalWrite(RELAY_PIN, LOW); // Turn ON pump when servo moves
 myservo.write(pos);
 delay(5);
 }
 for (pos = 120; pos >= 0; pos -= 1)
 {
 digitalWrite(RELAY_PIN, LOW); // Turn ON pump when servo moves
 myservo.write(pos);
 delay(5);
 }
 // digitalWrite(RELAY_PIN, HIGH); // Turn ON pump when servo moves
 }
 else
 {
 //digitalWrite(RELAY_PIN, HIGH); // Turn ON pump when servo moves
 }
}
 void loop() {
 int middle=!digitalRead(2);//middle
 int right=!digitalRead(3);//right
 int left=!digitalRead(4);//left
 if(middle==1)
 {
 int dis=distanceMes();
 Serial.println(dis);
 if(dis>10
{
 MotorForward();
 }
 else
 {
 stop();
 sweep();
 digitalWrite(RELAY_PIN, HIGH); // Turn ON pump when servo moves
 // stop();
 }
 }
 else if(left==1)
 {
 stop();
 MotorLeft();
 delay(200);
 stop();
 }
 else if(right==1)
 {
 stop();
 MotorRight();
 delay(200);
 stop();
 }
 //delay(100);
}
