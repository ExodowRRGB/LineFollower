#ifndef STUDENT_H
#define STUDENT_H

class motor {
private:
        int EN;
        int IN1;
        int IN2;
public:
        void init(int EN, int IN1, int IN2);
        void forward();
        void backward();
        void setspeed(int speed);
        void brake();
        void disconnect();
};

#endif
