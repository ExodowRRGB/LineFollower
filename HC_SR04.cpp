#include <Arduino.h>
#include "HC_SR04.h"
#include <util/atomic.h>

HC_SR04* HC_SR04::instance = nullptr;

void HC_SR04::init(int a, int b) {
	instance = this;
	trigPin = a;
	echoPin = b;
	pinMode(trigPin, OUTPUT);
	pinMode(echoPin, INPUT);
	digitalWrite(trigPin, LOW);
	attachInterrupt(digitalPinToInterrupt(echoPin),Interwrapper, CHANGE);
}

void HC_SR04::Interwrapper() {
    instance->interrupt();
}

float HC_SR04::distance() {
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		return d;
	}
}


void HC_SR04::tick() {
	 if (millis() - lastTrigger >= 20) {
    lastTrigger = millis();
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
  	}
}

void HC_SR04::interrupt(){
if (digitalRead(echoPin) == HIGH) {
    startTime = micros();            
  } else {
    duration = micros() - startTime; 
    d = duration * 0.01715f;
}
}