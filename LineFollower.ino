#include "L298N.h"


void setup(){
	motor left;
	left.EN  =  9;
	left.IN1 = 2;
	left.IN2 = 3;
	left.init();
	left.setspeed(120);
	left.forward();
}



void loop(){


}
