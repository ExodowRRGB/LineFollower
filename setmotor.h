#ifndef SETMOTOR_H
#define SETMOTOR_H
#include "L298N.h"
class kuroma {
private:
        motor left;
        motor right;
public:
        void init(int ENA, int ENB ,int IN1 ,int IN2 ,int IN3 ,int IN4);
        void setmotor(int lspeed, int rspeed);
};

#endif
