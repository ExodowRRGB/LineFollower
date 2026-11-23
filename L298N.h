#ifndef STUDENT_H
#define STUDENT_H

class motor {
public:
        int EN;
        int IN1;
        int IN2;
        void init();
        void forward();
        void backward();
        void setspeed(int speed);
        void brake();
        void disconnect();
};

#endif
