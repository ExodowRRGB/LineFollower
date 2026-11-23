#include "L298N.h"


void setup(){
	motor left;
	left.init(9, 2, 3);
	left.setspeed(120);
	left.forward();
}



void loop(){

}
