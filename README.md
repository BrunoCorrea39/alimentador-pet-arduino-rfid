# 🐶 Pote de ração inteligente: Arduino, RFID, balança e Bluetooth

> 🇬🇧 [English summary below](#english-summary)

Projeto final da disciplina **Eletrônica Aplicada (EL08C)** do **Técnico Integrado em Eletrônica da UTFPR** (Curitiba, 2021), feito em dupla. Depois o mesmo projeto foi reaproveitado na disciplina de Microcontroladores 1.

O pote abre a tampa sozinho quando o animal chega perto, pesa a ração que sobrou e mede a umidade e a temperatura dentro do pote, para saber se a comida continua crocante. As leituras são pedidas pelo celular via Bluetooth.

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-firmware-00599C?logo=cplusplus&logoColor=white)
![RFID](https://img.shields.io/badge/RFID-13,56_MHz-lightgrey)
![Bluetooth](https://img.shields.io/badge/Bluetooth-HC--05-0082FC?logo=bluetooth&logoColor=white)

<p align="center">
  <img src="docs/fotos/pote-fechado.jpg" width="45%" alt="Pote de ração montado, com a tampa fechada">
  <img src="docs/fotos/pote-aberto.jpg" width="45%" alt="Pote com a tampa aberta pelo servo">
</p>

## Como funciona

| Função | Como foi feita |
| --- | --- |
| **Tampa automática** | A antena do leitor **RFID MFRC522** fica dentro do pote e a tag vai na coleira. Quando o leitor reconhece a tag cadastrada, um **micro servo SG90** gira de 0° a 120° e puxa a tampa por um fio. A tampa fica aberta 5 s e fecha devagar. |
| **Balança** | Duas **células de carga de 50 kg** sob uma bandeja, ligadas ao conversor **HX711**. A bandeja tem furos embaixo para as células poderem deformar e medir o peso. A balança é zerada (tara) ao ligar. |
| **Qualidade da ração** | Um sensor **DHT11** dentro do pote mede umidade e temperatura. |
| **Leitura pelo celular** | Um módulo **Bluetooth HC-05** na serial recebe comandos de uma letra: `u` devolve a umidade, `t` a temperatura e `m` a massa em kg. |

O firmware (`firmware/Projeto_completo/Projeto_completo.ino`) roda um laço simples com duas funções: `leituraRfid()`, que abre a tampa quando lê a tag certa, e `UTP()`, que lê os sensores e responde aos comandos recebidos pela serial.

## Hardware

| Componente | Uso |
| --- | --- |
| Arduino UNO (ATmega328P) | controlador |
| Leitor RFID MFRC522 (13,56 MHz) + tag | identificação do animal |
| Micro servo SG90 | abertura da tampa |
| 2× célula de carga 50 kg + módulo HX711 | balança |
| DHT11 | umidade e temperatura |
| Bluetooth HC-05 (com divisor resistivo no RX) | comunicação com o celular |

Ligações principais: RFID nos pinos 10 (SDA), 13 (SCK), 11 (MOSI), 12 (MISO) e 9 (RST); servo no pino 8; DHT11 no A1; HX711 com DT no pino 3 e SCK no pino 2; HC-05 na serial (pinos 0 e 1). Os esquemáticos de cada módulo estão em [`docs/esquematicos/`](docs/esquematicos).

<p align="center">
  <img src="docs/esquematicos/rfid-mfrc522.png" height="220" alt="Ligação do RFID">
  <img src="docs/esquematicos/celulas-de-carga-hx711.png" height="220" alt="Ligação das células de carga com o HX711">
  <img src="docs/esquematicos/bluetooth-hc05.png" height="220" alt="Ligação do HC-05">
</p>

## Montagem

<p align="center">
  <img src="docs/fotos/montagem-protoboard.jpg" width="31%" alt="Montagem na protoboard">
  <img src="docs/fotos/celulas-de-carga.jpg" width="31%" alt="Células de carga fixadas">
  <img src="docs/fotos/rfid-e-dht11-no-pote.jpg" width="31%" alt="RFID e DHT11 dentro do pote">
</p>

Mais fotos em [`docs/fotos/`](docs/fotos).

## Como compilar

Abra `firmware/Projeto_completo` na Arduino IDE e instale as bibliotecas `MFRC522`, `VarSpeedServo`, `DHT sensor library` e `HX711`. O UID da tag aceita está fixo no código (`leituraRfid()`); troque pelo da sua tag. O fator de calibração da balança (`FATOR_CALIBRACAO`) depende das células usadas.

O código é a versão entregue em 2021. A única mudança foi corrigir um caractere digitado por engano que impedia a compilação.

## O que aprendi

Foi o primeiro projeto em que integrei vários sensores e atuadores num mesmo sistema: pesquisar e escolher componentes pelo custo, entender o protocolo SPI do RFID, calibrar uma balança com células de carga e montar a parte mecânica da tampa. Tudo isso durante as aulas remotas da pandemia, com prazo curto.

---

## English summary

Final project of the Applied Electronics course at the UTFPR electronics technical high school (2021, done in pairs): a smart pet food bowl on an Arduino UNO. An RFID tag on the pet's collar makes an SG90 servo open the lid; two 50 kg load cells with an HX711 weigh the remaining food; a DHT11 monitors humidity and temperature inside the bowl; and an HC-05 Bluetooth module answers one-letter commands (`u`, `t`, `m`) from a phone. Includes the original firmware, per-module wiring diagrams and photos of the build.
