#include <Arduino.h>
#include "irsensor.h"



void irsensor::init(int a) {
	PIN = a;
	pinMode(PIN, INPUT);
}

int irsensor::valued() {
	return digitalRead(PIN);
}
int irsensor::valued() {
	return analogRead(PIN);
}

