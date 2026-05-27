const int ENA = 44; // PWM Speed
const int IN1 = 22;
const int IN2 = 23;

int maxPWM = 50;
int rampDelay = 8;      
int travelTime = 3000;  
int stopDelay = 5000;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  stopMotor();

  Serial.println("Stable Stop Motor Control Ready");
}

void loop() {

  // ===== FORWARD =====
  Serial.println("FORWARD");
  moveMotor(HIGH, LOW);
  preciseStop();
  delay(stopDelay);

  // ===== BACKWARD =====
  Serial.println("BACKWARD");
  moveMotor(LOW, HIGH);
  preciseStop();
  delay(stopDelay);
}

// ===============================
// MOVE MOTOR (SOFT START)
// ===============================
void moveMotor(bool dir1, bool dir2) {

  digitalWrite(IN1, dir1);
  digitalWrite(IN2, dir2);

  // Soft start
  for (int pwm = 0; pwm <= maxPWM; pwm += 3) {
    analogWrite(ENA, pwm);
    delay(rampDelay);
  }

  analogWrite(ENA, maxPWM);
  delay(travelTime);
}

// ===============================
// PRECISE STOP (NO OVERSHOOT)
// ===============================
void preciseStop() {

  // Step 1: Slow down gradually (reduce inertia)
  for (int pwm = maxPWM; pwm >= 15; pwm -= 3) {
    analogWrite(ENA, pwm);
    delay(rampDelay);
  }

  // Step 2: Apply short light brake
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, 80);   // small braking force
  delay(120);             // short duration

  // Step 3: Full release (no heat, no current)
  stopMotor();

  // Small settle time
  delay(200);
}

// ===============================
// FULL STOP (ZERO CURRENT)
// ===============================
void stopMotor() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}