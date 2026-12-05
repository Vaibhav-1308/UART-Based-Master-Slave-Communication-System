#include<SoftwareSerial.h>

SoftwareSerial uartLink(10,11); // syntax = SoftwareSerial variableName(RX, TX)
const int ledPin = 13;

void setup(){
  Serial.begin(9600);
  uartLink.begin(9600);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
}

void loop(){
  if(uartLink.available()>=5)
  {
    
  }
}