void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(12, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  digitalWrite(12, HIGH);
  Serial.println("HIGH");
  delay(1000);
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(12, LOW);
  Serial.println("LOW");
  delay(1000);
}
