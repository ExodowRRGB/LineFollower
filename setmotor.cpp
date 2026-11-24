#include "L298N.h"
#include "setmotor.h"


/*class kuroma {
private:
        motor left;
        motor right;
public:
        void init(int ENA, int ENB ,int IN1 ,int IN2 ,int IN3 ,int IN4);
        void setmotor(int lspeed, int rspeed);
};*/


void kuroma::init(int ENA, int ENB ,int IN1 ,int IN2 ,int IN3 ,int IN4){
	left.init(ENA, IN1, IN2);
	right.init(ENB, IN3, IN4);
}

void kuroma::setmotor(int lspeed, int rspeed){
	if (lspeed < 0){
		left.backward();
		left.setspeed(-lspeed);
	} else  {
		left.forward();
		left.setspeed(lspeed);
	}

	if (rspeed < 0){
		right.backward();
		right.setspeed(-rspeed);
	} else  {
		right.forward();
		right.setspeed(rspeed);
	}
}
