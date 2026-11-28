// Sketch inicial de teste para Arduino Uno (Blink + Serial)

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Arduino Uno pronto!");
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("LED aceso");
  delay(1000);

  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("LED apagado");
  delay(1000);
}
