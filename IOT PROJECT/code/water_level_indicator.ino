// Water Level Indicator using Ultrasonic Sensor (HC-SR04)
// Works with Arduino Uno, Nano, or Mega

#define TRIG_PIN 9
#define ECHO_PIN 8

#define LED_LOW 2      // LED for low water level
#define LED_MED 3      // LED for medium water level
#define LED_HIGH 4     // LED for high water level
#define BUZZER 5       // Optional buzzer pin

// Tank height in centimeters
const int tankHeight = 30;  // Change this to match your tank height (in cm)

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_LOW, OUTPUT);
  pinMode(LED_MED, OUTPUT);
  pinMode(LED_HIGH, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.begin(9600);
  Serial.println("Water Level Indicator Started...");
}

void loop() {
  long duration;
  float distance;

  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = (duration * 0.0343) / 2;  // Convert to cm

  // Calculate water level (from bottom)
  float waterLevel = tankHeight - distance;
  if (waterLevel < 0) waterLevel = 0;
  if (waterLevel > tankHeight) waterLevel = tankHeight;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Water Level: ");
  Serial.print(waterLevel);
  Serial.println(" cm");

  // LED/Buzzer logic
  if (waterLevel < tankHeight * 0.3) {
    digitalWrite(LED_LOW, HIGH);
    digitalWrite(LED_MED, LOW);
    digitalWrite(LED_HIGH, LOW);
    digitalWrite(BUZZER, HIGH);  // Low level warning
  }
  else if (waterLevel < tankHeight * 0.7) {
    digitalWrite(LED_LOW, LOW);
    digitalWrite(LED_MED, HIGH);
    digitalWrite(LED_HIGH, LOW);
    digitalWrite(BUZZER, LOW);
  }
  else {
    digitalWrite(LED_LOW, LOW);
    digitalWrite(LED_MED, LOW);
    digitalWrite(LED_HIGH, HIGH);
    digitalWrite(BUZZER, LOW);  // Tank almost full
  }

  delay(1000);  // Wait 1 second before next measurement
}
