#include <Servo.h>

// Circuito (Tinkercad):
// - Sensor ultrassônico de 3 pinos: sinal em A0
// - Servo motor: sinal no pino 3
// - LEDs do dado: 2, 4, 7, 8, 10, 12 e 13
const int servoPin = 3;

// Layout do dado:
//   topEsq (7)              topDir (8)
//   meiEsq (10)  centro (2) meiDir (12)
//   basEsq (4)              basDir (13)
const int LED_CENTRO  = 2;
const int LED_BAS_ESQ = 4;
const int LED_TOP_ESQ = 7;
const int LED_TOP_DIR = 8;
const int LED_MEI_ESQ = 10;
const int LED_MEI_DIR = 12;
const int LED_BAS_DIR = 13;

const int leds[] = {
  LED_TOP_ESQ, LED_TOP_DIR,
  LED_MEI_ESQ, LED_CENTRO, LED_MEI_DIR,
  LED_BAS_ESQ, LED_BAS_DIR
};

Servo servo1;

int num = -1;
int cm = 0;
bool pronto = true;

long readUltrassonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);   // Declara a porta de saída do sinal
  digitalWrite(triggerPin, LOW); // Saída em nível baixo
  delayMicroseconds(2);          // Aguarda 2 microssegundos

  digitalWrite(triggerPin, HIGH); // Saída em nível alto
  delayMicroseconds(10);          // Aguarda 10 microssegundos
  digitalWrite(triggerPin, LOW);  // Saída em nível baixo

  pinMode(echoPin, INPUT); // Declara a porta de entrada do sinal

  return pulseIn(echoPin, HIGH); // Retorna o tempo do sinal de entrada
}

void apagarLeds()
{
  for (int i = 0; i < 7; i++)
  {
    digitalWrite(leds[i], LOW);
  }
}

void mostrarDado(int valor)
{
  apagarLeds();

  switch (valor)
  {
    case 1:
      digitalWrite(LED_CENTRO, HIGH);
      break;

    case 2:
      digitalWrite(LED_TOP_ESQ, HIGH);
      digitalWrite(LED_BAS_DIR, HIGH);
      break;

    case 3:
      digitalWrite(LED_TOP_ESQ, HIGH);
      digitalWrite(LED_CENTRO, HIGH);
      digitalWrite(LED_BAS_DIR, HIGH);
      break;

    case 4:
      digitalWrite(LED_TOP_ESQ, HIGH);
      digitalWrite(LED_TOP_DIR, HIGH);
      digitalWrite(LED_BAS_ESQ, HIGH);
      digitalWrite(LED_BAS_DIR, HIGH);
      break;

    case 5:
      digitalWrite(LED_TOP_ESQ, HIGH);
      digitalWrite(LED_TOP_DIR, HIGH);
      digitalWrite(LED_CENTRO, HIGH);
      digitalWrite(LED_BAS_ESQ, HIGH);
      digitalWrite(LED_BAS_DIR, HIGH);
      break;

    case 6:
      digitalWrite(LED_TOP_ESQ, HIGH);
      digitalWrite(LED_TOP_DIR, HIGH);
      digitalWrite(LED_MEI_ESQ, HIGH);
      digitalWrite(LED_MEI_DIR, HIGH);
      digitalWrite(LED_BAS_ESQ, HIGH);
      digitalWrite(LED_BAS_DIR, HIGH);
      break;
  }
}

void setup()
{
  randomSeed(analogRead(A5));

  servo1.attach(servoPin);
  servo1.write(0);

  for (int i = 0; i < 7; i++)
  {
    pinMode(leds[i], OUTPUT);
  }

  apagarLeds();
}

void loop()
{
  // Sensor de 3 pinos: a mesma porta A0 serve de OUTPUT e INPUT
  cm = 0.01723 * readUltrassonicDistance(A0, A0);

  // Pessoa chegou perto: sorteia o dado
  if (cm < 40 && pronto)
  {
    pronto = false;

    num = random(1, 7); // 1 a 6
    mostrarDado(num);

    // Número par = libera o prêmio
    if (num % 2 == 0)
    {
      servo1.write(90);
    }
    else
    {
      servo1.write(0);
    }
  }

  // Pessoa se afastou: pronto para um novo sorteio
  if (cm >= 40)
  {
    pronto = true;
    servo1.write(0);
  }
}
