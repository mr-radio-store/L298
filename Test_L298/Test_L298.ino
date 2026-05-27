int EN1 = 5;   // PWM speed (Enable pin)
int IN1 = 6;   // direction
int IN2 = 7;   // direction

void setup() {
  pinMode(EN1, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  Serial.begin(9600);
  delay(500);

  Serial.println("Motor START command");
}

void loop() {
  // 🔄 MOTOR ON (forward)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(EN1, 255);

  Serial.println("Motor running");
  delay(2000);  // run for 2 seconds

  // ⛔ MOTOR STOP
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(EN1, 0);

  Serial.println("Motor stopped");
  delay(2000);  // stop for 2 seconds
}