#include "L298N.h"
#include "irsensor.h"

irsensor irleft;
irsensor ircenter;
irsensor irright;
motor left;
motor right;



void setup(){
	Serial.begin(9600);
	left.init(9,5,6);
  right.init(10,7,8);
  

  irleft.init(2);
  ircenter.init(3);
  irright.init(4);
  left.forward();
  right.forward();
}



void loop(){
  left.setspeed(255);
  right.setspeed(255);
if(irleft.value()){
  left.setspeed(255);
  right.setspeed(120);
while(ircenter.value());
  }

  left.setspeed(255);
  right.setspeed(120);
if(irright.value()){
while(ircenter.value()){
  left.setspeed(120);
  right.setspeed(255);
  }
}
}
