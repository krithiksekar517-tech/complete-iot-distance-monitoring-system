
/*
  Project: Wi-Fi Based Distance Monitoring System
  Board: ESP32 DevKit V1
  Sensor: HC-SR04
  Cloud: ThingSpeak

  Features:
  1. Distance Measurement
  2. Cloud Data Upload
  3. Automatic Wi-Fi Reconnection
  4. Offline Data Buffering
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include "secrets.h"

// Sensor pin configuration
#define TRIG_PIN 5
#define ECHO_PIN 18

// Wi-Fi credentials

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// ThingSpeak configuration
// Add your new Write API key privately before running.
const char* apiKey = THINGSPEAK_API_KEY;
const char* server = "http://api.thingspeak.com/update";

// Timing configuration
unsigned long previousUpload = 0;
unsigned long previousReconnect = 0;

const unsigned long uploadInterval = 16000;
const unsigned long reconnectInterval = 5000;

// Offline buffer configuration
const int bufferSize = 10;

float distanceBuffer[bufferSize];

int bufferHead = 0;
int bufferTail = 0;
int bufferCount = 0;

// Wi-Fi connection status
bool wasConnected = false;

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Distance Monitoring System");
  Serial.println("Connecting to Wi-Fi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
}

// Automatic Wi-Fi reconnection
void maintainWiFi() {

  if (WiFi.status() == WL_CONNECTED) {

    if (!wasConnected) {

      Serial.println("Wi-Fi Connected!");

      Serial.print("IP Address: ");
      Serial.println(WiFi.localIP());

      wasConnected = true;
    }

    return;
  }

  if (wasConnected) {

    Serial.println("Wi-Fi disconnected!");
    wasConnected = false;
  }

  if (millis() - previousReconnect >= reconnectInterval) {

    previousReconnect = millis();

    Serial.println("Attempting to reconnect...");

    WiFi.disconnect();
    WiFi.begin(ssid, password);
  }
}

// Measure distance
float measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

// Store offline readings
void storeReading(float distance) {

  if (bufferCount < bufferSize) {

    distanceBuffer[bufferTail] = distance;

    bufferTail = (bufferTail + 1) % bufferSize;
    bufferCount++;

    Serial.print("Reading stored. Buffer count: ");
    Serial.println(bufferCount);

  } else {

    Serial.println("Offline buffer full! Reading not stored.");
  }
}

// Upload data to ThingSpeak
bool uploadData(float distance) {

  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  HTTPClient http;

  String url = String(server) +
               "?api_key=" + apiKey +
               "&field1=" + String(distance, 2);

  http.begin(url);

  int responseCode = http.GET();

  String response = http.getString();

  Serial.print("HTTP Response Code: ");
  Serial.println(responseCode);

  Serial.print("ThingSpeak Response: ");
  Serial.println(response);

  bool success = responseCode == 200 && response.toInt() > 0;

  if (success) {
    Serial.println("Data uploaded successfully!");
  } else {
    Serial.println("Data upload unsuccessful.");
  }

  http.end();

  return success;
}

// Upload buffered readings
void uploadBufferedData() {

  if (bufferCount > 0) {

    Serial.println("Uploading stored reading...");

    float oldDistance = distanceBuffer[bufferHead];

    if (uploadData(oldDistance)) {

      bufferHead = (bufferHead + 1) % bufferSize;
      bufferCount--;

      Serial.print("Remaining buffered readings: ");
      Serial.println(bufferCount);

    } else {

      Serial.println("Reading kept in buffer.");
    }
  }
}

// Main loop
void loop() {

  maintainWiFi();

  float distance = measureDistance();

  if (distance > 0) {

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (millis() - previousUpload >= uploadInterval) {

      previousUpload = millis();

      if (WiFi.status() == WL_CONNECTED) {

        if (bufferCount > 0) {

          uploadBufferedData();

        } else {

          if (!uploadData(distance)) {
            storeReading(distance);
          }
        }

      } else {

        storeReading(distance);
      }
    }

  } else {

    Serial.println("No object detected");
  }

  delay(500);
}
