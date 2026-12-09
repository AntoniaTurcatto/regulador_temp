#pragma once
#include <Arduino.h>

class Display7seg {
public:
    Display7seg(const uint8_t pinos[]); 
    void setValue(unsigned int value);
private:
    uint8_t _pinos[7];
    byte decod(unsigned int value);
    void sendToDisplay(byte value);
};
