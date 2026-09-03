/*
  Nome do Projeto: SensorCane (Adaptado para ESP32)
  Autores: Erick Breno, Gabriel Faria, Enzo Donadon, Davi Luna e Ivan Frederici
*/

const int TRIG = 5;
const int ECHO = 18;
const int MOTOR = 19;
const int LED = 4;
const int INT = 23;

const int DISTANCIA_MAX = 70;
const int DISTANCIA_MIN = 5;

void setup() {
  pinMode(INT, INPUT_PULLUP);
  pinMode(TRIG, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(MOTOR, OUTPUT);
}

void loop() {
  int ESTADO = digitalRead(INT);

  // O circuito ativa quando o interruptor conecta o pino 23 ao GND (LOW)
  if (ESTADO == LOW) {
    digitalWrite(LED, HIGH); // Liga o LED indicador de estado

    // Disparo do pulso ultrassônico
    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);

    long duracao = pulseIn(ECHO, HIGH);
    int distancia = duracao * 0.034 / 2;
    int intensidade = 0;

    if (distancia <= DISTANCIA_MAX && distancia >= DISTANCIA_MIN) {
      intensidade = map(distancia, DISTANCIA_MAX, DISTANCIA_MIN, 50, 255);
    } else if (distancia > 0 && distancia < DISTANCIA_MIN) {
      intensidade = 255;
    } else {
      intensidade = 0;
    }

    // Altera o brilho do LED Vermelho no Wokwi (simulando a força do motor)
    analogWrite(MOTOR, intensidade);
  } else {
    digitalWrite(LED, LOW);
    analogWrite(MOTOR, 0);
  }

  delay(50);
}