#ifndef HC_SR04_H
#define HC_SR04_H

class HC_SR04 {
private:
        int trigPin;
        int echoPin;
        unsigned long lastTrigger = 0;
        unsigned long startTime;
        float d = 1000.0f;
        volatile unsigned long duration;
        void interrupt();
        static HC_SR04* instance;
        static void Interwrapper();
        

public:
        void init(int trigPin, int echoPin);
        float distance();
        void tick();
};

#endif
