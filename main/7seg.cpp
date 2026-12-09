#include "7seg.h"

const byte tabelaDecod[10] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

const byte SEG_ERRO = 0b01000000;    

Display7seg::Display7seg(const uint8_t pinos[])
{
  int i = 0;
  for(; i < 7; i++)
  {
    _pinos[i] = pinos[i];
    pinMode(_pinos[i], OUTPUT);
  }
}

void Display7seg::setValue(unsigned int value)
{
  sendToDisplay(decod(value));
}

byte Display7seg::decod(unsigned int value)
{
  if(value > 9)
    return SEG_ERRO;

  return tabelaDecod[value];
}
    
void Display7seg::sendToDisplay(byte value)
{
  for(int i = 0; i < 7; i++)
  {
    digitalWrite(_pinos[i], (value >> i) & 1);
  }
}
