#include "irsensor.h"
#include "setmotor.h"
#include "HC_SR04.h"

#define lground 61
#define cground 400
#define rground 56

#define lline 640
#define cline 630
#define rline 610

#define stopdist 10

#ifdef DEBUG
	float Kp = 30;
	float Kd = 7;
  float Ki = 0;
  float recoveryspeed = 100;
	float basespeed = 100;
	float tau = 0.02;
	int halt = 0;
#else
	#define Kp 50
	#define Kd 10
	#define basespeed 140
	#define recoveryspeed 110
	#define tau 0.02
#endif


float dt;
float derivitate = 0;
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
  #include "debugg/debugdec.inc"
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
	 #include "debugg/debloop.inc"
#endif
	ultras.tick();


  if(ultras.distance() <= stopdist){

		derivitate = 0;
#ifdef DEBUG
		if (halt) {
#endif
		  car.setmotor(0 ,0);
#ifdef DEBUG
	  }
#endif
    return;
  }

	curentTime = micros();
	dt = (curentTime - previousTime) * 1e-6f;
	previousTime = curentTime;

	L = irleft.valuea(lground, lline);
	C = ircenter.valuea(cground, cline);
	R = irright.valuea(rground, rline);
	sum = L + R + C;
	error = (R - L) / (float)sum;
 	
#ifdef DEBUG
	#include "debugg/debloop2.inc"
#endif



	if (sum <  0.07){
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
