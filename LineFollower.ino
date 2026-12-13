#include "irsensor.h"
#include "setmotor.h"
#include "HC_SR04.h"

#define lground 61
#define cground 400
#define rground 56

#define lline 640
#define cline 630
#define rline 610

#ifdef DEBUG
	float Kp = 30;
	float Kd = 7;
	float Ki = 0;
	float recoveryspeed = 100;
	float basespeed = 100;
	float tau = 0.02;
	int halt = 0;
#else
	#define Kp 70
	#define Kd 15
	#define Ki 0
	#define basespeed 100
	#define recoveryspeed 100
	#define tau 0.02
#endif

int blockaheadreturbphase = 0;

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

irsensor irleft;
irsensor ircenter;
irsensor irright;
kuroma car;

float correction;

int isLost = 1;
int lastSide = 1;

#ifdef DEBUG
#include "/home/exodow_rgb/Projects/LineFollower/debugg/debugdec.inc"
#endif

HC_SR04 ultras;

void setup(){
#ifdef DEBUG
	Serial.begin(115200);
	Serial.println("Booted up");
#endif
	car.init(9,10,6,5,7,8);
	irleft.init(A0);
	ircenter.init(A1);
	irright.init(A2);
	ultras.init(2,3);
	previousTime = micros();
}
#ifdef DEBUG
	int i = 0;
	char cmd[64];
	char c;
#endif

void loop(){
#ifdef DEBUG
	 #include "/home/exodow_rgb/Projects/LineFollower/debugg/debloop.inc"
#endif
	ultras.tick();


	curentTime = micros();
	dt = (curentTime - previousTime) * 1e-6f;
	previousTime = curentTime;

	L = irleft.valuea(lground, lline);
	C = ircenter.valuea(cground, cline);
	R = irright.valuea(rground, rline);
	sum = L + R + C;
	error = (R - L) / (float)sum;
 	
#ifdef DEBUG
	#include "/home/exodow_rgb/Projects/LineFollower/debugg/debloop2.inc"
#endif

	if(ultras.distance() <= 30.0f  && blockaheadreturbphase == 0){
		integral = 0;
		blockaheadreturbphase = 1;
		derivitate = 0;
		isLost = 1;
	}
	if(blockaheadreturbphase == 1){
#ifdef DEBUG
		if (halt) {
#endif
		car.setmotor((int)constrain(recoveryspeed, -255, 255) ,(int)constrain(-recoveryspeed, -255, 255));
#ifdef DEBUG
		}
#endif
		
		if (sum < 0.07){
			blockaheadreturbphase = 2;
		}
	return;
	}
	if(blockaheadreturbphase == 2){
		#ifdef DEBUG
		if (halt) {
#endif
		car.setmotor((int)constrain(recoveryspeed, -255, 255) ,(int)constrain(-recoveryspeed, -255, 255));
#ifdef DEBUG
		}
#endif
		if(sum >= 0.07){
			blockaheadreturbphase = 0;
		}
		return;
	}


	if (sum <  0.07){
		integral = 0;
		derivitate = 0;
		isLost = 1;
		correction = recoveryspeed * lastSide;
#ifdef DEBUG
		if (halt) {
#endif
		car.setmotor((int)constrain(correction, -255, 255) ,(int)constrain(-correction, -255, 255));
#ifdef DEBUG
		}
#endif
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

	integral = constrain(integral + error * dt, -16.0, 16.0);

	correction = Kp * error  + Kd * derivitate;

#ifdef DEBUG
	if (halt) {
#endif
		car.setmotor((int)constrain(basespeed + correction, -255, 255) ,(int)constrain(basespeed - correction, -255, 255));
#ifdef DEBUG
	}
#endif
	isLost = 0;
	previousError = error;

}
