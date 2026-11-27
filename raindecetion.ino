
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// WiFi Details
const char* ssid = "wifi name";
const char* pass = "wifi password";

// KiwisIoT Dashboard Topic
const char* topic = "Dashboard id";

KiwisIoT kiwisiot(ssid, pass, topic);

// Pin Configuration
#define RAIN_PIN D7
#define BUZZER_PIN D2

int rainDetected = 0;

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 2000;

void setup() {

  Serial.begin(115200);

  pinMode(RAIN_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Smart Rainwater Monitoring");

  // Start KiwisIoT
  kiwisiot.begin();
}

void loop() {

  // Maintain KiwisIoT connection
  kiwisiot.run();

  // Read Rain Sensor
  int rainValue = digitalRead(RAIN_PIN);

  // Most modules output LOW when wet
  rainDetected = (rainValue == LOW) ? 1 : 0;

  // Buzzer ON when rain is detected
  if (rainDetected == 1) {
    digitalWrite(BUZZER_PIN, HIGH);
  }
  else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Send data every 2 seconds
  if (millis() - lastSendTime >= sendInterval) {

    lastSendTime = millis();

    // Channel 1: Rain Detection
    kiwisiot.send("1", rainDetected);

    // Channel 2: Buzzer Status
    kiwisiot.send("2", rainDetected);

    Serial.println("------------------------");

    Serial.print("Rain Status: ");

    if (rainDetected == 1) {
      Serial.println("RAIN DETECTED");
    }
    else {
      Serial.println("NO RAIN");
    }

    Serial.print("Buzzer: ");
    Serial.println(rainDetected ? "ON" : "OFF");

    Serial.println("------------------------");
  }

  delay(10);
}
