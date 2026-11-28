// Projeto 02: Semáforo com Botão de Pedestre
// Placa: Arduino Uno
//
// Montagem (mantém os 3 LEDs do Projeto 01 + adiciona 1 botão tátil):
//   Pino 8  -> Resistor 220 Ω -> LED Verde (+)    -> GND
//   Pino 9  -> Resistor 220 Ω -> LED Amarelo (+)  -> GND
//   Pino 10 -> Resistor 220 Ω -> LED Vermelho (+) -> GND
//
//   Chave tátil encaixada atravessando a fenda central (linhas 22 e 24):
//   - Um lado (a22) -> linha azul (GND)
//   - Canto oposto diagonal (j24) -> Pino 2 do Arduino
//   (Usamos INPUT_PULLUP interno: não precisa de resistor externo no botão!)

const int LED_VERDE    = 8;
const int LED_AMARELO  = 9;
const int LED_VERMELHO = 10;
const int BOTAO        = 2;

void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP); // HIGH solto, LOW quando pressionado

  Serial.begin(9600);
  Serial.println("Projeto 02: Semaforo com Botao de Pedestre iniciado!");

  // Começa com o sinal aberto para os carros
  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_VERMELHO, LOW);
  Serial.println("VERDE - Carros passando (aperte o botao para atravessar)");
}

void loop() {
  // Com INPUT_PULLUP, o botão pressionado lê LOW
  if (digitalRead(BOTAO) == LOW) {
    delay(50); // Debounce simples para evitar leitura falsa
    if (digitalRead(BOTAO) == LOW) {
      Serial.println("Botao pressionado! Fechando sinal para pedestre...");

      // 1. Espera 1 segundo ainda no verde
      delay(1000);

      // 2. Muda para AMARELO (2 segundos)
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_AMARELO, HIGH);
      Serial.println("AMARELO - Atencao");
      delay(2000);

      // 3. Muda para VERMELHO (4 segundos fixos para travessia)
      digitalWrite(LED_AMARELO, LOW);
      digitalWrite(LED_VERMELHO, HIGH);
      Serial.println("VERMELHO - Pedestre atravessando!");
      delay(4000);

      // 4. Pisca o VERMELHO 3 vezes avisando que o tempo está acabando
      for (int i = 0; i < 3; i++) {
        digitalWrite(LED_VERMELHO, LOW);
        delay(350);
        digitalWrite(LED_VERMELHO, HIGH);
        delay(350);
      }

      // 5. Volta para o VERDE
      digitalWrite(LED_VERMELHO, LOW);
      digitalWrite(LED_VERDE, HIGH);
      Serial.println("VERDE - Carros passando (aguarde 3s para novo pedido)");

      // Tempo mínimo no verde antes de aceitar outro aperto
      delay(3000);
    }
  }
}
