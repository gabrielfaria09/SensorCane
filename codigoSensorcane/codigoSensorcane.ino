const int trigPin = 26; //pino trigger do ultrassônico
const int echoPin = 25; //pino echo do ultrassônico
const int motorPin = 32; // pino de controle do motor (PWM)
const int distMin = 30; //distância mínima / vibração máxima
const int distMax = 100; //distância máxima/ vibração mínima

//Dispara a onda ultrassônica e retorna a distância através da função pulseIn().

float medirDistancia(){
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  return pulseIn(echoPin, HIGH, 30000) * 0.017;
}

//Calcula a potência da vibração com base no retorno da função medirDistancia(), se a distância for 0 ou maior que
//a distância máxima, retorna 0. Caso contrário, usa a função constrain() para tornar inversamente proporcional a
//potencia em relação a distância.

int potenciaVibracao(float cm){
  if( cm == 0 || cm > distMax) return 0;
  return map(constrain(cm, distMin, distMax), distMin, distMax, 255, 100);
}

//Imprime no monitor serial a força e a distância (os dois retornos das funções anteriores), para feedback e debug.

void logSerial(float cm, int forca){
  if( cm < 0 || cm > distMax){
    Serial.println("Distância fora de alcance !!");
  }

  Serial.print(cm);
  Serial.print(" cm -> ");
  Serial.println(forca);
}

void setup() {
  Serial.begin(115200);  //Inicialização do monitor serial
  pinMode(trigPin, OUTPUT); // pino trigger como saída
  pinMode(echoPin, INPUT); // pino echo como entrada 
  pinMode(motorPin, OUTPUT); // pino do motor como saída
}

void loop() {
  float cm = medirDistancia(); //Mede a distância
  int forca = potenciaVibracao(cm); //Mede a potência

  //Aciona o motor de vibração e imprime no monitor os dados.

  analogWrite(motorPin, forca);

  logSerial(cm, forca);

  delay(100);
}