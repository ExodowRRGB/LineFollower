#include <Arduino.h>
#include "irsensor.h"



void irsensor::init(int a) {
	PIN = a;
	pinMode(PIN, INPUT);
}

int irsensor::value() {
	return digitalRead(PIN);
}


