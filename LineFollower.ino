#include "irsensor.h"
#include "setmotor.h"

#define lground 58
#define lline 780
#define cground 96
#define cline 500
#define rground 85
#define rline 650



#define Kp 10
#define Ki 1
#define Kd 1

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

#define basespeed 70


irsensor irleft;
irsensor ircenter;
irsensor irright;
kuroma car;


float correction;


int isLost = 1;
int lastSide = 1;

void setup(){
	Serial.begin(9600);
	car.init(9,10,6,5,8,7);
	irleft.init(A0);
	ircenter.init(A1);
	irright.init(A2);
	 Serial.println("Booted up");
	previousTime = micros();
}



void loop(){

	curentTime = micros();
	dt = (curentTime - previousTime) * 1e-6f;
	previousTime = curentTime;

	L = irleft.valuea(lground, lline);
	C = ircenter.valuea(cground, cline);
	R = irright.valuea(rground, rline);
	sum = L + R + C;
	error = (R - L) / sum;
 	
	/*Serial.print("L=");
 	Serial.print(L);
	Serial.print(";C=");
	Serial.print(C);
	Serial.print(";R=");
	Serial.println(R);
	
	Serial.print("Error=");
 	Serial.println(error);

	delay(500);*/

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
