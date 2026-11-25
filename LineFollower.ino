#include "irsensor.h"
#include "setmotor.h"

#define ground 50
#define line 500

#define Kp 125
#define Ki 8
#define Kd 10

#define recoveryspeed 100

#define tau 0.045
float dt;
float derivitate = 0;
float integral = 0;
float error;
float previousError = 0;
float rawDerivative = 0;
unsigned long curentTime;
unsigned long previousTime;

float L,R,C;
float sum;

#define basespeed 200


irsensor irleft;
irsensor ircenter;
irsensor irright;
kuroma car;


float correction;


int isLost = 1;
int lastSide = 1;

void setup(){
	Serial.begin(9600);
	car.init(9,10,5,6,7,8);
	irleft.init(A0);
	ircenter.init(A1);
	irright.init(A2);
	
	previousTime = micros();
}



void loop(){

	curentTime = micros();
	dt = (curentTime - previousTime) * 1e-6f;
	previousTime = curentTime;

	L = irleft.valuea(ground, line);
	R = ircenter.valuea(ground, line);
	C = irright.valuea(ground, line);
	sum = L + R + C;
	error = (R - L) / sum;

	if (sum <  0.07){
		integral = 0;
		derivitate = 0;
		isLost = 1;
		correction = recoveryspeed * lastSide;
		car.setmotor((int)constrain(basespeed * 0.5 + correction, -255, 255) ,(int)constrain(basespeed * 0.5 - correction, -255, 255));
		return;
	}
	if (abs(error) > 0.04) {
    lastSide = (error > 0) ? 1 : -1;
	}
	rawDerivative = 0;
    if(!isLost){
        rawDerivative = (error - previousError) / dt;
    }
	derivitate = derivitate + ( dt / (tau + dt) )* (rawDerivative - derivitate);




	integral = constrain(integral + error * dt, -4.0, 4.0);
	
	correction = Kp * error + Ki * integral + Kd * derivitate;

	car.setmotor((int)constrain(basespeed + correction, -255, 255) ,(int)constrain(basespeed - correction, -255, 255));
	


	isLost = 0;
	previousError = error;
	/*if(irleft + ircenter + irright == 0){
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
	}*/
//Serial.println(irleft.valuea(ground ,line));
//delay(200);

}
