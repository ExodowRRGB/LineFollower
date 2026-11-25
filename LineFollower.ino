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
	if(irleft + ircenter + irright == 0){
		car.setmotor(-255,255);
	}
	car.setmotor(255,255);
	if(irleft.value()){
		car.setmotor(70,255);
		while(!ircenter.value());
	}

	if(irright.value()){
		car.setmotor(255,70);
		while(!ircenter.value());
	}
}
