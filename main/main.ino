#include "NtcSensor.h"
#include "Botao.h"

NtcSensor ntc(A0, 10000.0, 10000.0, 298.15, 3950.0, 1023);

const uint8_t PINO_RELE = 11;

Botao btnMais(2);
Botao btnMenos(3);
Botao btnOk(4);


const uint8_t LED_VERDE = 5;
const uint8_t LED_AMARELO = 6;
const uint8_t LED_VERMELHO = 7;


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
    configurarRele();

    btnMais.begin();
    btnMenos.begin();
    btnOk.begin();

    pinMode(LED_VERDE, OUTPUT);
    pinMode(LED_AMARELO, OUTPUT);
    pinMode(LED_VERMELHO, OUTPUT);
}

void configurarRele() {
    digitalWrite(PINO_RELE, HIGH); // Relé começa desligado
    pinMode(PINO_RELE, OUTPUT);
}

void ativarRele(bool ligar) {
    digitalWrite(PINO_RELE, ligar ? LOW : HIGH); 
}

void lerBotoes() {
    if (btnMais.foiPressionado() && tempAjuste + PASSO <= TEMP_MAX) {
        tempAjuste += PASSO;
    }

    if (btnMenos.foiPressionado() && tempAjuste - PASSO >= TEMP_MIN) {
        tempAjuste -= PASSO;
    }

    if (btnOk.foiPressionado()) {
        tempConfigurada = tempAjuste;
    }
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

void loop() {
    lerBotoes();

    if (millis() - ultimaLeitura >= 1000) {
        ultimaLeitura = millis();

        float celsius = ntc.getCelsius();
        Serial.println(celsius);

        atualizarLeds(verificarCondicao(celsius));
    }
}
