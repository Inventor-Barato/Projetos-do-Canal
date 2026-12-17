# Buzzer da caneta tocando Jingle Bells

Buzzer retirado de uma caneta detectora de tensão sem contato, tocando
"Jingle Bells" com um ESP32 e dois LEDs que alternam a cada nota.
Projeto do Inventor Barato, gastando quase nada: a caneta ia pro lixo.

## Como saber se o buzzer serve

Ligue o buzzer direto no 3V3 e no GND do ESP32 por um instante:

- **Só um cliquizinho** = buzzer **passivo** — toca melodia, é esse que
  o código espera.
- **Apito contínuo** = buzzer **ativo** — só faz um tom fixo, não toca
  música com esse código.

## Ligação (testada)

- **GPIO 25 → resistor de 120 Ω → buzzer** (terminal + no lado do
  resistor, terminal − no GND)
- **GPIO 26 → resistor de 510 Ω → LED 1** (perna longa; perna curta no GND)
- **GPIO 27 → resistor de 510 Ω → LED 2** (perna longa; perna curta no GND)
- Cada componente com seu próprio fio até o GND

Com 510 Ω no buzzer o volume ficou baixo no teste; com 120 Ω ficou bem
mais alto. Nos LEDs, 510 Ω já brilha forte sem estourar na câmera.

## Esquema

![Esquema da ligação](esquema-buzzer-caneta.png)

## Para usar

1. Monte a ligação do esquema, com tudo desligado.
2. Abra `buzzer-caneta-jingle-bells.ino` na Arduino IDE.
3. Suba o código no ESP32 — sem biblioteca nenhuma, só o básico.
4. A música toca em loop, com os LEDs alternando a cada nota.

## Para trocar a música

No código, as notas e durações ficam em duas listas (`notas` e
`duracoes`). Troque pelas notas da sua música mantendo a mesma ordem
nas duas listas.
