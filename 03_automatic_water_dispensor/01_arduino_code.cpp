// #include <Arduino.h>

#define trigPin 12
#define echoPin 13
#define pumpPin 3

long duration;
float distance;

// -------- Distance Function --------
float getDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
  delay(100);
}

// -------- Setup --------
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(pumpPin, OUTPUT);
  pinMode(4, OUTPUT);

  Serial.begin(9600);
}

// -------- Loop --------
void loop() {

  distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  // ---- If Object Near ----
  if (distance < 5) {
    digitalWrite(pumpPin, HIGH);
    delay(100);
  }
  else if (distance >= 8) {
    digitalWrite(pumpPin, LOW);
    delay(100);
  }

  delay(100);
}
