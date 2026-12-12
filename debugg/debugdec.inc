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
