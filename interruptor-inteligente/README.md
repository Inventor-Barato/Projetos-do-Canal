# Interruptor inteligente

Interruptor com ESP32 e módulo relé, 2 canais: um liga a lâmpada e o outro o mini ventilador, com comando de voz via Alexa ou Google Assistente (SinricPro).

## Como funciona

O ESP32 conecta no Wi-Fi de casa e fala com o SinricPro, que liga o interruptor à Alexa ou ao Google Assistente. Também dá para ligar/desligar pelos botões físicos. Não há página Wi-Fi no ESP32 — o controle é por voz, pelo app da Alexa/Google, ou pelos botões.

## Ligação

- Relé canal 1: IN no GPIO 23 — ativo em nível baixo (LOW liga)
- Relé canal 2: IN no GPIO 21 — ativo em nível baixo (LOW liga)
- Botão canal 1: GPIO 22 (INPUT_PULLUP — aperta e vai para LOW)
- Botão canal 2: GPIO 19 (INPUT_PULLUP)
- LED de status: GPIO 2 (LED interno da placa — aceso quando algum canal está ligado)
- Relé: VCC no 5 V, GND no GND
- Alimentação: fonte 5 V no VIN do ESP32 e GND no GND

## Esquema

![Esquema da ligação](esquema-ligacao-rele.png)

## Segurança

- Monte tudo desligado.
- Isole os bornes de 110/220 V.
- Teste primeiro o clique do relé sem carga; só depois ligue a lâmpada na tomada.

## Para usar

1. Instale a biblioteca SinricPro na Arduino IDE (Gerenciador de Bibliotecas → SinricPro).
2. Crie uma conta grátis no SinricPro e adicione 2 dispositivos do tipo Switch (um para cada canal).
3. Anote o APP_KEY, o APP_SECRET e o DEVICE_ID de cada canal.
4. No código, preencha: nome e senha do seu Wi-Fi, APP_KEY, APP_SECRET e os dois DEVICE_IDs.
5. Suba o código `interruptor-inteligente.ino` no ESP32.

## Atenção — não publique suas senhas

O código aqui está com os campos em branco (`NOME_DO_SEU_WIFI`, `SUA_APP_KEY` etc.) de propósito. Nunca suba no GitHub a versão com a senha do seu Wi-Fi ou as chaves do SinricPro.
