/*
 * Leitura de distância com sensor ultrassônico HC-SR04 + ESP32
 * -------------------------------------------------------------
 * IMPORTANTE (segurança elétrica):
 * O pino ECHO do HC-SR04 sai em 5V, mas o ESP32 só aceita 3.3V nos
 * pinos GPIO. É OBRIGATÓRIO usar um divisor de tensão (ou level
 * shifter) entre o ECHO do sensor e o GPIO do ESP32.
 *
 * Divisor de tensão recomendado para o ECHO:
 *   ECHO (5V) --[R1 = 1kΩ]--+--[R2 = 2kΩ]-- GND
 *                           |
 *                       GPIO do ESP32 (lê ~3.3V)
 *
 * Cálculo: Vout = Vin * R2 / (R1 + R2)
 *          Vout = 5V * 2000 / (1000 + 2000) = 3.33V  (seguro)
 *
 * TRIG pode ser ligado direto do ESP32 ao sensor (ESP32 manda 3.3V,
 * e o HC-SR04 já reconhece 3.3V como nível lógico alto).
 */

const int PINO_TRIG = 5;   // GPIO ligado direto ao TRIG do sensor
const int PINO_ECHO = 18;  // GPIO ligado ao ECHO ATRAVÉS do divisor de tensão

const unsigned long TIMEOUT_US = 25000; // ~25ms = ~4m de alcance máximo, evita travar

void setup() {
  Serial.begin(115200);
  pinMode(PINO_TRIG, OUTPUT);
  pinMode(PINO_ECHO, INPUT);
  digitalWrite(PINO_TRIG, LOW);
}

float lerDistanciaCm() {
  // Garante pulso limpo no TRIG
  digitalWrite(PINO_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PINO_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);

  // pulseIn com timeout: se não houver eco, retorna 0 em vez de travar
  long duracao = pulseIn(PINO_ECHO, HIGH, TIMEOUT_US);

  if (duracao == 0) {
    // Timeout: nenhum objeto detectado no alcance ou erro de leitura
    return -1.0;
  }

  // Velocidade do som ~343 m/s -> 0.0343 cm/us; divide por 2 (ida e volta)
  float distanciaCm = (duracao * 0.0343) / 2.0;
  return distanciaCm;
}

void loop() {
  float distancia = lerDistanciaCm();

  if (distancia < 0) {
    Serial.println("Sem leitura (timeout ou fora de alcance)");
  } else {
    Serial.print("Distância: ");
    Serial.print(distancia);
    Serial.println(" cm");
  }

  delay(200); // intervalo entre leituras, evita ruído de medições muito rápidas
}

