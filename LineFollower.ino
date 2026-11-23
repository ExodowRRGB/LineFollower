#include "L298N.h"
#include "irsensor.h"

motor left;
irsensor ir1;

void setup(){
	Serial.begin(9600);
	ir1.init(7);
	left.init(9, 2, 3);
	left.setspeed(120);
	left.forward();
}



void loop(){
Serial.println(ir1.value());
delay(1000);
}
