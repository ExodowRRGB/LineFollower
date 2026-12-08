#ifndef HC_SR04_H
#define HC_SR04_H

class HC_SR04 {
private:
        int trigPin;
        int echoPin;
        unsigned long lastTrigger = 0;
        unsigned long startTime;
        float dist = 1000.0f;

public:
        void init(int trigPin, int echoPin);
        int distance();
        int dlessthan(int d); 
        void tick();
};

#endif
