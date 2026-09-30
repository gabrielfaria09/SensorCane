const int trigPin = 26;
const int echoPin = 25;
const int motorPin = 32;
const int distMin = 30;
const int distMax = 100; 

float medirDistancia(){
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  return pulseIn(echoPin, HIGH, 30000) * 0.017;
}

int potenciaVibracao(float cm){
  if( cm == 0 || cm > distMax) return 0;
  return map(constrain(cm, distMin, distMax), distMin, distMax, 255, 100);
}

void logSerial(float cm, int forca){
  if( cm < 0 || cm > distMax){
    Serial.println("Distância fora de alcance !!");
  }

  Serial.print(cm);
  Serial.print(" cm -> ");
  Serial.println(forca);
}

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(motorPin, OUTPUT);
}

void loop() {
  float cm = medirDistancia();
  int forca = potenciaVibracao(cm);

  analogWrite(motorPin, forca);

  logSerial(cm, forca);

  delay(100);
}