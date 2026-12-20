#include <SPI.h> //Comunicação com o RFID.
#include <MFRC522.h> //Biblioteca do tipo de sensor utilizado no pote.
#include <VarSpeedServo.h> //Servo Motor.
#include <DHT.h> //Sensor de humidade e temperatura.
#include <HX711.h> //Conversor analógico-digital do sensor de carga.
 
#define SS_PIN 10 //Define o pino SDA - Seria Data - DO RFID
#define RST_PIN 9 //Define o pino RST - Reset - Do RFID
#define SERVO 8 //Define o pino de data do servo motor.
#define DHTPIN A1 //Define o pino de data do DHT11
#define DHTTYPE DHT11 //Define o tipo de DHT utilizado.

VarSpeedServo s; //Declara um servo chamado 's'.
int pos; //Declara um inteiro utilizado para a posição do servo.
 
MFRC522 rfid(SS_PIN, RST_PIN); //Inicializa o sensor RFID.

DHT dht(DHTPIN, DHTTYPE); //Inicializa o DHT11.

const int PINO_DT = 3; //Declara o pino DT - Data - do conversor HX711.
const int PINO_SCK = 2; //Declara o pino SCK - Serial Clock - do converson HX711.
const int TEMPO_ESPERA = 1000; //Utilizado para dar um tempo de espera no final da leitura dos sensores.
HX711 escala; //Inicializa o conversor analógico-digital HX711
const int FATOR_CALIBRACAO = -2400; //Valor utilizado para calibrar a balança.

String condicao; //String utilizada para comparar os valores lidos na serial afim de controlar os sensores por bluetooth.
 
void setup(){
 
  Serial.begin(9600); //Inicializa a serial na velocidade requerida.
  
  SPI.begin(); //Inicializa a biblioteca.
  rfid.PCD_Init(); //Inicializa o RFID.
  
  s.attach(SERVO); //Inicializa o servo motor.
  s.write(0); //Coloca o motor na posição 0.
  
  dht.begin(); //Inicializa o DHT11.

  escala.begin (PINO_DT, PINO_SCK); //Inicializa o conversor HX711.
  escala.tare(); //Zera a escala

  
}
 
void loop(){
  
  leituraRfid(); //Chama a funcão responsável pela abertura da tampa do pote

  UTP(); //Chama a função responsável pela leitura dos sensores.
  
}
void leituraRfid(){
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) //Verifica se há uma nova leitura no sensor.
    return;
 
  String strID = ""; //String para receber a UID do cartão/chaveiro lido no sensor.
  for (byte i = 0; i < 4; i++){ //Nesse For está sendo lida a UID e armazenando-a na string.
    strID +=
    (rfid.uid.uidByte[i] < 0x10 ? "0" : "") + //Se (rfid.uid.uidByte[i] < 0x10), então strID recebe 0, senão não recebe nada.
    String(rfid.uid.uidByte[i], HEX) + //Converte o valor lido em uma string hexadecimal.
    (i!=3 ? ":" : "");
  }
  strID.toUpperCase(); //Coloca todos os caracteres em caixa alta.
 
  if (strID.indexOf("4C:94:06:49") >= 0){ //Caso a UID lida seja 4C:94:06:49 (UID do chaveiro desejado).   
    for(pos = 0; pos < 120; pos++){ //Mover o motor da posição 0 graus até 120 graus (Abrindo).
      s.slowmove(pos, 20);
      delay(5);
    }
    delay(5000); //Deley de 5 segundos. É aqui que definimos quanto tempo a tampa ficará aberta.
    for(pos = 120; pos >= 0; pos--){ //Mover o motor da posição 120 graus até 0 graus (Fechando).
      s.slowmove(pos, 20);
      delay(5);
    }
  }
  rfid.PICC_HaltA(); //Encerra a leitura do chaveiro.
  rfid.PCD_StopCrypto1(); //Encerra a criptografia no PCD.
}

void UTP(){
  float h = dht.readHumidity(); //Variável que armazena o valor lido da humidade.
  float t = dht.readTemperature(); //Variável que armazena o valor lido da temperatura.
  escala.set_scale(FATOR_CALIBRACAO); //Escala do sensor de carga (declarado lá em cima).
  
  if (isnan(t) || isnan(h)){ //Verifica se algum dos sensores do DHt11 não está funcionando.
    Serial.println("Falha!");
  }else{
      if(Serial.available() > 0){ //Verifica se algum comando foi enviado ao arduíno.
        char palavra = Serial.read(); //A ariável recebe o que for lido do teclado.
        condicao += char(palavra); //A string 'condição' recebe o que foi lido para poder comparar. 
        switch(palavra){ //Switch que verifica os comandos possíveis.
          case 'u': //Imprime o valor de humidade lido. 
            Serial.print("Umidade: ");
            Serial.print(h);
            Serial.print("%");
            Serial.println("");
            break;
          case 't': //Imprime o valor de temperatura lido.
            Serial.print("Temperatura: ");
            Serial.print(t);
            Serial.print("ºC");
            Serial.println("");
            break;
          case 'm': //Imprime o valor de massa lido
            Serial.print("Massa: ");
            Serial.print(escala.get_units(), 3);
            Serial.print("kg");
            Serial.println("");
            break;
        }   
      }
      condicao = ""; //Zera a string de condição para o próximo comando inserido.
  }
  delay(TEMPO_ESPERA); //Tempo de espera.
}
