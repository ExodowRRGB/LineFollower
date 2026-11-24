//#include "L298N.h"
#include "irsensor.h"
#include "setmotor.h"

irsensor irleft;
irsensor ircenter;
irsensor irright;
kuroma car;



void setup(){
	Serial.begin(9600);
	car.init(9,10,5,6,7,8);
	irleft.init(2);
	ircenter.init(3);
	irright.init(4);
}



void loop(){
	car.setmotor(255,255);
	if(irleft.value()){
		car.setmotor(120,255);
		while(!ircenter.value());
	}

if(irright.value()){
	car.setmotor(255,120);
	while(!ircenter.value());
}
}
