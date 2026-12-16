
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// WiFi Credentials
const char* ssid = "wifi name";
const char* pass = "wifi password ";

// KiwisIoT Topic ID
const char* topic = "dash_ID";

// KiwisIoT Initialization
KiwisIoT kiwisiot(ssid, pass, topic);

// Sensor Pins
#define TRIG_PIN D5
#define ECHO_PIN D6

// Output Pins
#define GREEN_LED D1
#define RED_LED   D2
#define BUZZER    D7

// Tank Height in CM
#define TANK_HEIGHT 30.0

// Alert Levels
#define WARNING_LEVEL 90
#define FULL_LEVEL 95

float distance = 0;
float waterLevel = 0;
float percentage = 0;

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  kiwisiot.begin();

  Serial.println();
  Serial.println("==============================");
  Serial.println(" WATER TANK OVERFLOW PREVENTION");
  Serial.println("==============================");
}

void loop() {

  // Run KiwisIoT
  kiwisiot.run();

  // Trigger Ultrasonic Sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read Echo
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Sensor Error Check
  if (duration == 0) {

    Serial.println("ERROR: Sensor Not Responding");

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);

    delay(1000);
    return;
  }

  // Calculate Distance
  distance = duration * 0.0343 / 2.0;

  // Check Sensor Reading
  if (distance < 2 || distance > 400) {

    Serial.println("Invalid Sensor Reading");

    delay(1000);
    return;
  }

  // Calculate Water Level
  waterLevel = TANK_HEIGHT - distance;

  if (waterLevel < 0) {
    waterLevel = 0;
  }

  if (waterLevel > TANK_HEIGHT) {
    waterLevel = TANK_HEIGHT;
  }

  // Calculate Water Percentage
  percentage = (waterLevel / TANK_HEIGHT) * 100.0;

  percentage = constrain(percentage, 0, 100);

  // Serial Monitor Output
  Serial.println();
  Serial.println("--------- WATER TANK --------");

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Water Level: ");
  Serial.print(waterLevel);
  Serial.println(" cm");

  Serial.print("Water Percentage: ");
  Serial.print(percentage);
  Serial.println("%");

  // Normal Condition
  if (percentage < WARNING_LEVEL) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);

    Serial.println("STATUS: NORMAL");
  }

  // Warning Condition
  else if (percentage < FULL_LEVEL) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, LOW);

    Serial.println("STATUS: TANK ALMOST FULL");
  }

  // Full Tank Condition
  else {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    Serial.println("ALERT: WATER TANK FULL!");
  }

  // Send Water Percentage to KiwisIoT
  kiwisiot.send("0", percentage);

  // Send Distance to KiwisIoT
  kiwisiot.send("1", distance);

  Serial.println("KiwisIoT Data Sent Successfully");
  Serial.println("------------------------------");

  delay(1000);
}
