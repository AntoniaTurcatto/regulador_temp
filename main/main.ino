#include "NtcSensor.h"
#include "Botao.h"
#include "7seg.h"

NtcSensor ntc(A0, 10000.0, 10000.0, 298.15, 3950.0, 1023);

Botao btnMais(A1);
Botao btnMenos(A2);
Botao btnOk(A3);

const uint8_t portas_display7seg[] = {3,4,5,6,7,8,9};
Display7seg display(portas_display7seg);

const uint8_t LED_VERDE = 10;
const uint8_t LED_AMARELO = 11;
const uint8_t LED_VERMELHO = 12;
const uint8_t LED_TEMP_CONFIGURADA = 13;


const int PASSO = 10;
const int TEMP_MIN = 10;
const int TEMP_MAX = 90;
const float MARGEM_PERIGO = 5.0; 

const uint8_t NORMAL = 0;
const uint8_t PERIGO = 1;
const uint8_t ALERTA = 2;

int tempConfigurada = 30;
int tempAjuste = 30;

unsigned long ultimaLeitura = 0;

void setup() {    
    Serial.begin(9600);
    ntc.begin();

    btnMais.begin();
    btnMenos.begin();
    btnOk.begin();

    pinMode(LED_VERDE, OUTPUT);
    pinMode(LED_AMARELO, OUTPUT);
    pinMode(LED_VERMELHO, OUTPUT);
    pinMode(LED_TEMP_CONFIGURADA, OUTPUT);

    display.setValue(tempAjuste / 10);
}

void lerBotoes() {
    if (btnMais.foiPressionado() && tempAjuste + PASSO <= TEMP_MAX) {
        ajustaTemp(tempAjuste + PASSO);
    }

    if (btnMenos.foiPressionado() && tempAjuste - PASSO >= TEMP_MIN) {
        ajustaTemp(tempAjuste - PASSO);        
    }

    if (btnOk.foiPressionado()) {
        tempConfigurada = tempAjuste; 
        Serial.println("ok");

    }
    digitalWrite(LED_TEMP_CONFIGURADA, tempConfigurada == tempAjuste ? HIGH : LOW);
}

uint8_t verificarCondicao(float temp) {
    if (temp > tempConfigurada) return ALERTA;
    if (temp >= tempConfigurada - MARGEM_PERIGO) return PERIGO;
    return NORMAL;
}

void atualizarLeds(uint8_t condicao) {
    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_AMARELO, condicao >= PERIGO ? HIGH : LOW);
    digitalWrite(LED_VERMELHO, condicao == ALERTA ? HIGH : LOW);
}

void ajustaTemp(int t)
{
    Serial.println(t);
    tempAjuste = t;
    display.setValue(tempAjuste / 10);
}

void loop() {
    lerBotoes();

    if (millis() - ultimaLeitura >= 1000) {
        ultimaLeitura = millis();
        float celsius = ntc.getCelsius();
        Serial.println(celsius);
        atualizarLeds(verificarCondicao(celsius));
    }
}
