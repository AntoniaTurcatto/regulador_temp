#include "7seg.h"

const byte tabelaDecod[10] = {
  0b11000000, // 0
  0b11111001, // 1
  0b10100100, // 2
  0b10110000, // 3
  0b10011001, // 4
  0b10010010, // 5
  0b10000010, // 6
  0b11111000, // 7
  0b10000000, // 8
  0b10010000  // 9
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
