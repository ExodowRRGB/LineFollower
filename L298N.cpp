#include <Arduino.h>
#include "L298N.h"



void motor::init(int a, int b,int c) {
	EN = a;
	IN1 = b;
	IN2 = c;
	pinMode(IN1, OUTPUT);
	pinMode(IN2, OUTPUT);
	pinMode(EN, OUTPUT);
	brake();
}

void motor::forward() {
	digitalWrite(IN1, HIGH);
	digitalWrite(IN2, LOW);
}

void motor::backward() {
	digitalWrite(IN1, LOW);
	digitalWrite(IN2, HIGH);
}
void motor::setspeed(int speed) {
	analogWrite(EN, speed);
}
void motor::brake() {
	analogWrite(EN, 255);
	digitalWrite(IN1, LOW);
	digitalWrite(IN1, LOW);
}

void motor::disconnect() {
	analogWrite(EN, 0);
	digitalWrite(IN1, LOW);
	digitalWrite(IN1, LOW);
}
