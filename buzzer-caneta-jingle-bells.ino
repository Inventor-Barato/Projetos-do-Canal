// Buzzer retirado de caneta detectora de tensao sem contato + ESP32
// Toca "Jingle Bells" (dominio publico).
//
// TESTADO em 14/12: so um cliquizinho no 3V3 = PASSIVO. Toca melodia.
//
// Ligacao testada na noite de 14/12 (fios enrolados, sem solda):
// 120 ohms no buzzer e 510 ohms nos LEDs.
// Com 470 ohms o volume do buzzer ficou baixo; com 120 ohms ficou
// mais alto. Nos LEDs, 510 ohms ja brilha forte na camera sem
// estourar (120 ohms neles estoura mais).
//   GPIO 25 -> resistor de 120 ohms -> terminal + do buzzer
//   GND     -> terminal - do buzzer
//   GPIO 26 -> resistor de 510 ohms -> LED 1 (perna longa) -> GND
//   GPIO 27 -> resistor de 510 ohms -> LED 2 (perna longa) -> GND
// Os LEDs alternam a cada nota, os dois em brilho maximo e iguais
// (resistores iguais, sem compensacao no codigo).
// Sem transistor e sem diodo nesta versao: o 1N4733A (zener 5,1V)
// que o Joao achou fica guardado pra outro projeto, fora da placa.

#define BUZZER_ATIVO 0
const int PINO_BUZZER = 25;
const int PINO_LED1 = 26;
const int PINO_LED2 = 27;
const int BRILHO_LED2 = 255;  // resistores iguais (510 ohms nos dois LEDs)

// Notas (Hz)
const int DO4 = 262, RE4 = 294, MI4 = 330, FA4 = 349, SOL4 = 392, PAUSA = 0;

// Jingle Bells (refrao) - nota, duracao em tempos (1 = seminima)
const int notas[] = {
  MI4, MI4, MI4,
  MI4, MI4, MI4,
  MI4, SOL4, DO4, RE4, MI4,
  FA4, FA4, FA4, FA4, FA4, MI4, MI4, MI4, MI4, RE4, RE4, MI4, RE4, SOL4,
  MI4, MI4, MI4,
  MI4, MI4, MI4,
  MI4, SOL4, DO4, RE4, MI4,
  FA4, FA4, FA4, FA4, FA4, MI4, MI4, MI4, SOL4, SOL4, FA4, RE4, DO4
};
const float duracoes[] = {
  1, 1, 2,
  1, 1, 2,
  1, 1, 1.5, 0.5, 4,
  1, 1, 1.5, 0.5, 1, 1, 1, 0.5, 0.5, 1, 1, 1, 2, 2,
  1, 1, 2,
  1, 1, 2,
  1, 1, 1.5, 0.5, 4,
  1, 1, 1.5, 0.5, 1, 1, 1, 1, 1, 1, 1, 1, 4
};
const int TOTAL_NOTAS = sizeof(notas) / sizeof(notas[0]);
const int TEMPO_MS = 300;  // duracao de 1 tempo; menor = mais rapido

bool vezDoLed1 = true;

void apagarLeds() {
  digitalWrite(PINO_LED1, LOW);
  analogWrite(PINO_LED2, 0);
}

void tocarNota(int frequencia, float tempos, bool ultimaNota) {
  int duracao = (int)(TEMPO_MS * tempos);
  int tocando = (int)(duracao * 0.9);
  if (frequencia == PAUSA) {
    apagarLeds();
    delay(duracao);
    return;
  }
  // LEDs alternam a cada nota; na ultima, os dois acendem juntos.
  if (ultimaNota) {
    digitalWrite(PINO_LED1, HIGH);
    analogWrite(PINO_LED2, BRILHO_LED2);
  } else if (vezDoLed1) {
    digitalWrite(PINO_LED1, HIGH);
    analogWrite(PINO_LED2, 0);
  } else {
    digitalWrite(PINO_LED1, LOW);
    analogWrite(PINO_LED2, BRILHO_LED2);
  }
  vezDoLed1 = !vezDoLed1;
#if BUZZER_ATIVO
  digitalWrite(PINO_BUZZER, HIGH);
  delay(tocando);
  digitalWrite(PINO_BUZZER, LOW);
#else
  tone(PINO_BUZZER, frequencia, tocando);
  delay(tocando);
  noTone(PINO_BUZZER);
#endif
  apagarLeds();
  delay(duracao - tocando);
}

void setup() {
  pinMode(PINO_BUZZER, OUTPUT);
  pinMode(PINO_LED1, OUTPUT);
  pinMode(PINO_LED2, OUTPUT);
  apagarLeds();
  delay(800);  // tempo de ligar a camera
  for (int i = 0; i < TOTAL_NOTAS; i++) {
    tocarNota(notas[i], duracoes[i], i == TOTAL_NOTAS - 1);
  }
}

void loop() {
  // Toca uma vez ao ligar/resetar. Aperta o RESET do ESP32 pra repetir
  // na gravacao, sem precisar subir o codigo de novo.
}
