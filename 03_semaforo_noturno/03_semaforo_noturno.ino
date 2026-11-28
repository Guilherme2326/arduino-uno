// Projeto 03: Semáforo Inteligente com Modo Noturno (Fotoresistor LDR)
// Placa: Arduino Uno
//
// Montagem (mantém os 3 LEDs + Botão do Projeto 02 e adiciona o LDR na linha 28):
//   Pino 8  -> Resistor 220 Ω -> LED Verde (+)    -> GND
//   Pino 9  -> Resistor 220 Ω -> LED Amarelo (+)  -> GND
//   Pino 10 -> Resistor 220 Ω -> LED Vermelho (+) -> GND
//   Pino 2  -> Botão tátil (canto diagonal)       -> GND (INPUT_PULLUP)
//
//   Sensor de luz (linha 28 da protoboard):
//   - Resistor 10 kΩ (Marrom-Preto-Preto-Vermelho-Marrom): linha azul (GND) até b28
//   - Fotoresistor (LDR): de d28 até f28 (atravessando a fenda do meio)
//   - Jumper 1: de e28 até pino A0 do Arduino
//   - Jumper 2: de j28 até pino 5V do Arduino

const int LED_VERDE    = 8;
const int LED_AMARELO  = 9;
const int LED_VERMELHO = 10;
const int BOTAO        = 2;
const int SENSOR_LUZ   = A0;

// Limiares com histerese para evitar troca instável na meia-luz
// Mais luz = valor maior (até 1023) | Mais escuro = valor menor (perto de 0)
const int LIMIAR_NOITE = 300;
const int LIMIAR_DIA   = 400;

bool modoNoturno = false;
unsigned long ultimoLog = 0;

void definirSinal(bool verde, bool amarelo, bool vermelho) {
  digitalWrite(LED_VERDE, verde ? HIGH : LOW);
  digitalWrite(LED_AMARELO, amarelo ? HIGH : LOW);
  digitalWrite(LED_VERMELHO, vermelho ? HIGH : LOW);
}

void cicloPedestre() {
  Serial.println("Botao pressionado! Fechando sinal para pedestre...");
  delay(1000);

  definirSinal(false, true, false);
  Serial.println("AMARELO - Atencao");
  delay(2000);

  definirSinal(false, false, true);
  Serial.println("VERMELHO - Pedestre atravessando!");
  delay(4000);

  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_VERMELHO, LOW);
    delay(350);
    digitalWrite(LED_VERMELHO, HIGH);
    delay(350);
  }

  definirSinal(true, false, false);
  Serial.println("VERDE - Carros passando");
  delay(2000);
}

void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP);

  Serial.begin(9600);
  Serial.println("Projeto 03: Semaforo com Modo Noturno iniciado!");
  definirSinal(true, false, false);
}

void loop() {
  int luz = analogRead(SENSOR_LUZ);

  // Imprime a leitura da luz a cada 1 segundo no Serial Monitor
  if (millis() - ultimoLog >= 1000) {
    ultimoLog = millis();
    Serial.print("Luz (A0): ");
    Serial.print(luz);
    Serial.println(modoNoturno ? " [MODO NOTURNO]" : " [MODO DIA]");
  }

  // Verifica se entrou ou saiu do modo noturno
  if (!modoNoturno && luz < LIMIAR_NOITE) {
    modoNoturno = true;
    Serial.println("Escureceu! Entrando em MODO NOTURNO (amarelo piscante)");
  } else if (modoNoturno && luz > LIMIAR_DIA) {
    modoNoturno = false;
    Serial.println("Clareou! Voltando ao MODO DIA (verde)");
    definirSinal(true, false, false);
  }

  if (modoNoturno) {
    // Pisca o amarelo no modo noturno
    definirSinal(false, true, false);
    delay(500);
    definirSinal(false, false, false);
    delay(500);
  } else {
    // Modo dia normal: verifica se o pedestre apertou o botão
    if (digitalRead(BOTAO) == LOW) {
      delay(50);
      if (digitalRead(BOTAO) == LOW) {
        cicloPedestre();
      }
    }
  }
}
