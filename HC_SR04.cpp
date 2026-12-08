#include <Arduino.h>
#include "HC_SR04.h"



void HC_SR04::init(int a, int b) {
	trigPin = a;
	echoPin = b;
	pinMode(trigPin, INPUT);
	pinMode(echoPin, OUTPUT);
	digitalWrite(trigPin, LOW);
	attachInterrupt(digitalPinToInterrupt(echoPin),interrupt, CHANGE);
}

float HC_SR04::distance() {
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		return d;
	}
}


void HC_SR04::tick() {
	 if (millis() - lastTrigger >= 60) {
    lastTrigger = millis();
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
  	}
}

void interrupt(){
if (digitalRead(echoPin) == HIGH) {
    startTime = micros();            
  } else {
    duration = micros() - startTime; 
    d = duration * 0.01715f;
}
}