#pragma once
#include <Arduino.h>

class Botao {
public:
    Botao(uint8_t pino);
    void begin();
    bool foiPressionado();

private:
    uint8_t _pino;
    bool _estado;
    bool _ultimaLeitura;
    unsigned long _tempoMudanca;
};
