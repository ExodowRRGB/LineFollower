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
