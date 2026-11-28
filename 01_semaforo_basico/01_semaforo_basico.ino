// Projeto 01: Semáforo Básico
// Placa: Arduino Uno
//
// Esquema de ligação:
//   Pino 8  -> Resistor (220 ou 330 ohms) -> Perna longa (+) do LED Verde    -> Perna curta (-) no GND
//   Pino 9  -> Resistor (220 ou 330 ohms) -> Perna longa (+) do LED Amarelo  -> Perna curta (-) no GND
//   Pino 10 -> Resistor (220 ou 330 ohms) -> Perna longa (+) do LED Vermelho -> Perna curta (-) no GND

const int LED_VERDE    = 8;
const int LED_AMARELO  = 9;
const int LED_VERMELHO = 10;

void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  Serial.begin(9600);
  Serial.println("Projeto 01: Semaforo Basico iniciado!");
}

void loop() {
  // 1. Sinal VERDE (5 segundos)
  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  Serial.println("VERDE - Siga");
  delay(5000);

  // 2. Sinal AMARELO (2 segundos)
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, HIGH);
  digitalWrite(LED_VERMELHO, LOW);
  Serial.println("AMARELO - Atencao");
  delay(2000);

  // 3. Sinal VERMELHO (5 segundos)
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_VERMELHO, HIGH);
  Serial.println("VERMELHO - Pare");
  delay(5000);
}
