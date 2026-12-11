#include <WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

// ================= DADOS DO PROJETO =================

#define WIFI_SSID     "NOME_DO_SEU_WIFI"
#define WIFI_PASS     "SENHA_DO_SEU_WIFI"

#define APP_KEY       "SUA_APP_KEY"
#define APP_SECRET    "SEU_APP_SECRET"

#define SWITCH_ID_1   "DEVICE_ID_CANAL_1"
#define SWITCH_ID_2   "DEVICE_ID_CANAL_2"

// ====================================================

// PINOS ESP32 DEVKIT V1

const int relePin1  = 23;
const int relePin2  = 21;

const int botaoPin1 = 22;
const int botaoPin2 = 19;

const int ledStatus = 2;

// ESTADOS DOS CANAIS

bool estadoLuz1 = false;
bool estadoLuz2 = false;

// DEBOUNCE DOS BOTOES

int ultimoEstadoBotao1 = HIGH;
int ultimoEstadoBotao2 = HIGH;

int estadoEstavel1 = HIGH;
int estadoEstavel2 = HIGH;

unsigned long ultimoTempo1 = 0;
unsigned long ultimoTempo2 = 0;

const unsigned long debounceDelay = 50;

// ====================================================
// ATUALIZA AS SAIDAS
// ====================================================

void atualizarSaidas() {

  // Rele com logica invertida: LOW liga

  digitalWrite(relePin1, estadoLuz1 ? LOW : HIGH);
  digitalWrite(relePin2, estadoLuz2 ? LOW : HIGH);

  // LED interno indica se algum canal esta ligado

  digitalWrite(ledStatus,
               (estadoLuz1 || estadoLuz2) ? HIGH : LOW);
}

// ====================================================
// COMANDOS RECEBIDOS PELO SINRIC PRO
// ====================================================

bool onPowerState1(const String &deviceId, bool &state) {

  estadoLuz1 = state;
  atualizarSaidas();

  Serial.println(estadoLuz1 ?
                 "Canal 1: LIGADO" :
                 "Canal 1: DESLIGADO");

  return true;
}

bool onPowerState2(const String &deviceId, bool &state) {

  estadoLuz2 = state;
  atualizarSaidas();

  Serial.println(estadoLuz2 ?
                 "Canal 2: LIGADO" :
                 "Canal 2: DESLIGADO");

  return true;
}

// ====================================================
// LEITURA DO BOTAO 1
// ====================================================

void lerBotao1() {

  int leitura = digitalRead(botaoPin1);

  if (leitura != ultimoEstadoBotao1) {
    ultimoTempo1 = millis();
  }

  if ((millis() - ultimoTempo1) > debounceDelay) {

    if (leitura != estadoEstavel1) {

      estadoEstavel1 = leitura;

      if (estadoEstavel1 == LOW) {

        estadoLuz1 = !estadoLuz1;
        atualizarSaidas();

        Serial.println(estadoLuz1 ?
                       "Botao 1: LIGADO" :
                       "Botao 1: DESLIGADO");

        SinricProSwitch& mySwitch = SinricPro[SWITCH_ID_1];
        mySwitch.sendPowerStateEvent(estadoLuz1);
      }
    }
  }

  ultimoEstadoBotao1 = leitura;
}

// ====================================================
// LEITURA DO BOTAO 2
// ====================================================

void lerBotao2() {

  int leitura = digitalRead(botaoPin2);

  if (leitura != ultimoEstadoBotao2) {
    ultimoTempo2 = millis();
  }

  if ((millis() - ultimoTempo2) > debounceDelay) {

    if (leitura != estadoEstavel2) {

      estadoEstavel2 = leitura;

      if (estadoEstavel2 == LOW) {

        estadoLuz2 = !estadoLuz2;
        atualizarSaidas();

        Serial.println(estadoLuz2 ?
                       "Botao 2: LIGADO" :
                       "Botao 2: DESLIGADO");

        SinricProSwitch& mySwitch = SinricPro[SWITCH_ID_2];
        mySwitch.sendPowerStateEvent(estadoLuz2);
      }
    }
  }

  ultimoEstadoBotao2 = leitura;
}

// ====================================================
// SETUP
// ====================================================

void setup() {

  Serial.begin(115200);

  pinMode(relePin1, OUTPUT);
  pinMode(relePin2, OUTPUT);

  pinMode(ledStatus, OUTPUT);

  pinMode(botaoPin1, INPUT_PULLUP);
  pinMode(botaoPin2, INPUT_PULLUP);

  // Inicia os dois canais desligados

  estadoLuz1 = false;
  estadoLuz2 = false;

  atualizarSaidas();

  // CONEXAO WIFI

  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.print("Conectando ao Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi conectado!");

  // CONFIGURACAO SINRIC PRO

  SinricProSwitch& switch1 = SinricPro[SWITCH_ID_1];
  SinricProSwitch& switch2 = SinricPro[SWITCH_ID_2];

  switch1.onPowerState(onPowerState1);
  switch2.onPowerState(onPowerState2);

  SinricPro.begin(APP_KEY, APP_SECRET);

  Serial.println("Interruptor inteligente iniciado!");
}

// ====================================================
// LOOP
// ====================================================

void loop() {

  SinricPro.handle();

  lerBotao1();
  lerBotao2();
}
