#include "Botao.h"

#define TEMPO_DEBOUNCE 50

Botao::Botao(uint8_t pino)
    : _pino(pino), _estado(false), _ultimaLeitura(false), _tempoMudanca(0) {}


void Botao::begin()
{
    pinMode(_pino, INPUT_PULLUP);
}

bool Botao::foiPressionado()
{
    bool leitura = digitalRead(_pino) == LOW;   // true = pressionado

    if (leitura != _ultimaLeitura)
    {
        _tempoMudanca = millis();
        _ultimaLeitura = leitura;
    }

    if ((millis() - _tempoMudanca) > TEMPO_DEBOUNCE && leitura != _estado)
    {
        _estado = leitura;
        if (_estado) return true;   // só na borda de descida (apertou)
    }
    return false;
}
