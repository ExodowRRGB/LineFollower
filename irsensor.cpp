#include <Arduino.h>
#include "irsensor.h"



void irsensor::init(int a) {
	PIN = a;
	pinMode(PIN, INPUT);
}

int irsensor::valued() {
	return digitalRead(PIN);
}
float irsensor::valuea(int ground, int line) {
	float value = (float)(analogRead(PIN) - ground)/(line - ground);
	return constrain(value,0.0f,1.0f);
}

