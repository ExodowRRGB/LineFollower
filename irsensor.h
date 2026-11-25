#ifndef IRSENSOR_H
#define IRSENSOR_H

class irsensor {
private:
        int PIN;
public:
        void init(int PIN);
        int valued();
	float valuea(int ground, int line);

};

#endif
