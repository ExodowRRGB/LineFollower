#include "irsensor.h"
#include "setmotor.h"
#ifdef DEBUG
#include <string.h>
#endif


#define lground 40
#define lline 500
#define cground 100
#define cline 550
#define rground 60
#define rline 700




#ifdef DEBUG

	float Kp = 75;
	float Ki = 20;
	float Kd = 30;

	float recoveryspeed = 80;
	float basespeed = 100;

	float tau = 0.045;

	int halt = 0;
#else
	#define Kp 75
	#define Ki 20
	#define Kd 30

	#define basespeed 80
	#define recoveryspeed 100

	#define tau 0.045


#endif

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



#define SET 0
#define GET 1
#define START 2
#define STOP 3
#define DEBUGMODE 4
#define IDK -1

#define VKp 4
#define VKi 5
#define VKd 6
#define Vbasespeed 7
#define Vrecoveryspeed 8
#define Vtau 9

#define rootMENU 10
#define GETMENU 11
#define SETMENU 12
#define SETVALUEMENU 13

int debugon = 0;

int menu = rootMENU;
int vtoset = -1;

void flushSerialBuff(){
	menu = rootMENU;
	while(Serial.available() > 0){
		Serial.read();
	}
}

int parseCommand(const char* cmd) {
    if (!strcmp(cmd, "set")) return SET;
	if (!strcmp(cmd, "get")) return GET;
	if (!strcmp(cmd, "start")) return START;
    if (!strcmp(cmd, "stop")) return STOP;
    if (!strcmp(cmd, "debug")) return DEBUGMODE;
    if (!strcmp(cmd, "Kp")) return VKp;
	if (!strcmp(cmd, "Ki")) return VKi;
	if (!strcmp(cmd, "Kd")) return VKd;
	if (!strcmp(cmd, "basespeed")) return Vbasespeed;
	if (!strcmp(cmd, "recoveryspeed")) return Vrecoveryspeed;
	if (!strcmp(cmd, "tau")) return Vtau;

    return IDK;
}

#endif








void setup(){
#ifdef DEBUG
	Serial.begin(115200);
#endif
	car.init(9,10,6,5,8,7);
	irleft.init(A0);
	ircenter.init(A1);
	irright.init(A2);
#ifdef DEBUG
	Serial.println("Booted up");
#endif
	previousTime = micros();
}
#ifdef DEBUG
int i = 0;
char cmd[64];
char c;
#endif

void loop(){

#ifdef DEBUG
	 while (Serial.available() > 0) {
        c = Serial.read();
		if (c == '\r') continue;
		if (c == ' ' or c == '\n') {
			cmd[i]='\0';
			Serial.println(cmd);
			switch(menu){ 
				case rootMENU:
					switch(parseCommand(cmd)){
						case STOP:
							Serial.println("Stopped the engine");
							car.setmotor(0 ,0);
							halt = 0;
							flushSerialBuff();
							break;
						case START:
							Serial.println("Started the engine");
							halt = 1;
							flushSerialBuff();
							break;
            case DEBUGMODE:
              if(debugon){
                Serial.println("Stopped debug log");
                debugon = 0;
              } else {
                Serial.println("Started debug log");
                debugon = 1;
                car.setmotor(0,0);
                halt = 0;
              }
              flushSerialBuff();
              break;
						case GET:
							menu = GETMENU;
							break;
						case SET:
							menu = SETMENU;
							break;
						case IDK:
							flushSerialBuff();
							break;
					}
					break;
				case GETMENU:
					switch(parseCommand(cmd)){
						case VKp:
							Serial.print("kp= ");
							Serial.println(Kp);
							break;
						case VKi:
							Serial.print("Ki= ");
							Serial.println(Ki);
							break;
						case VKd:
							Serial.print("Kd= ");
							Serial.println(Kd);
							break;
						case Vbasespeed:
							Serial.print("basespeed= ");
							Serial.println(basespeed);
							break;
						case Vrecoveryspeed:
							Serial.print("Vk= recoveryspeed");
							Serial.println(recoveryspeed);
							break;
						case Vtau:
							Serial.print("tau= ");
							Serial.println(tau);
							break;
						case IDK:
							flushSerialBuff();
							break;
						
					}
					flushSerialBuff();
					break;
				case SETMENU:
					menu = SETVALUEMENU;
					vtoset = parseCommand(cmd);
					break;
				case SETVALUEMENU:
					switch(vtoset){
						case VKp:
							Kp = atoi(cmd);
							Serial.print("Set Kp= ");
							Serial.println(Kp);
							break;
						case VKi:
							Ki = atoi(cmd);
							Serial.print("Set Ki= ");
							Serial.println(Ki);
							break;
						case VKd:
							Kd = atoi(cmd);
							Serial.print("Set Kd= ");
							Serial.println(Kd);
							break;
						case Vbasespeed:
							basespeed = atoi(cmd);
							Serial.print("Set basespeed= ");
							Serial.println(basespeed);
							break;
						case Vrecoveryspeed:
							recoveryspeed = atoi(cmd);
							Serial.print("Set recoveryspeed= ");
							Serial.println(recoveryspeed);
							break;
						case Vtau:
							tau = atoi(cmd);
							Serial.print("Set tau= ");
							Serial.println(tau);
							break;
						case IDK:
							flushSerialBuff();
							break;
						
					}
					flushSerialBuff();
					break;
					}
			i = 0;
			continue;
			}
			
		if (i < sizeof(cmd) - 1) {
            cmd[i++] = c;
    	}
		}
	

		
    
#endif

	curentTime = micros();
	dt = (curentTime - previousTime) * 1e-6f;
	previousTime = curentTime;

	L = irleft.valuea(lground, lline);
	C = ircenter.valuea(cground, cline);
	R = irright.valuea(rground, rline);
	sum = L + R + C;
	error = (R - L) / (float)sum;
 	
#ifdef DEBUG
if(debugon){
  int A0L = analogRead(A0);
  int A1C = analogRead(A1);
  int A2R = analogRead(A2);

  Serial.print(" A0L: ");
  Serial.print(A0L);
  Serial.print(" | A1C: ");
  Serial.print(A1C);
  Serial.print(" | A2R: ");
  Serial.print(A2R);

  Serial.print("|-----| L: ");
  Serial.print(L);

  Serial.print(" | C: ");
  Serial.print(C);

  Serial.print(" | R: ");
  Serial.print(R);

  Serial.print("|-----| Sum =");
  Serial.print(sum);

  Serial.print("| error=");
  Serial.println(error);
  delay(200);
  return;
}
#endif



	if (sum <  0.07){
		integral = 0;
		derivitate = 0;
		isLost = 1;
		correction = recoveryspeed * lastSide;
#ifdef DEBUG
		if (halt) {
#endif
		car.setmotor((int)constrain(basespeed * 0.5 + correction, -255, 255) ,(int)constrain(basespeed * 0.5 - correction, -255, 255));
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




	integral = constrain(integral + error * dt, -4.0, 4.0);
	
	correction = Kp * error + Ki * integral + Kd * derivitate;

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
