
#include <WiFi.h>
#include <HTTPClient.h>

// ======================================
// BINSENSE - SMART WASTE BIN MONITORING
// ======================================

// WiFi details
const char* WIFI_SSID = "WIFI_NAME";
const char* WIFI_PASSWORD = "WIFI_PASSWORD";

// ThingSpeak Write API Key
const char* THINGSPEAK_API_KEY = "WRITE_API_KEY";

// ESP32 pins
#define TRIG_PIN 5
#define ECHO_PIN 18
#define GREEN_LED 25
#define RED_LED 27

// Bin calibration (centimetres)
// Initial values: adjust after testing.
const float EMPTY_CM = 9.0;
const float FULL_CM = 2.5;

// Fill thresholds
const int WARNING_LEVEL = 70;
const int FULL_LEVEL = 90;

// Timing
unsigned long lastUpload = 0;
unsigned long lastWiFiAttempt = 0;

const unsigned long UPLOAD_INTERVAL = 16000;
const unsigned long WIFI_RETRY_INTERVAL = 10000;

// Status:
// 0 = Normal
// 1 = Warning
// 2 = Full
int binStatus = 0;


// ======================================
// MEASURE DISTANCE
// ======================================

float getDistance() {

  float readings[5];
  int count = 0;

  for (int i = 0; i < 5; i++) {

    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration > 0) {

      float distance = duration * 0.0343 / 2.0;

      if (distance >= 2.0 && distance <= 400.0) {
        readings[count] = distance;
        count++;
      }
    }

    delay(60);
  }

  if (count == 0) {
    return -1;
  }

  // Sort readings to find median
  for (int i = 0; i < count - 1; i++) {
    for (int j = i + 1; j < count; j++) {

      if (readings[i] > readings[j]) {

        float temp = readings[i];
        readings[i] = readings[j];
        readings[j] = temp;
      }
    }
  }

  if (count % 2 == 1) {
    return readings[count / 2];
  }

  return (readings[count / 2 - 1] +
          readings[count / 2]) / 2.0;
}


// ======================================
// CALCULATE FILL PERCENTAGE
// ======================================

int calculateFill(float distance) {

  float fill =
    ((EMPTY_CM - distance) /
    (EMPTY_CM - FULL_CM)) * 100.0;

  fill = constrain(fill, 0, 100);

  return round(fill);
}


// ======================================
// UPDATE BIN STATUS
// ======================================

void updateBinStatus(int fill) {

  if (binStatus == 0) {

    if (fill >= FULL_LEVEL) {
      binStatus = 2;
    }
    else if (fill >= WARNING_LEVEL) {
      binStatus = 1;
    }
  }

  else if (binStatus == 1) {

    if (fill >= FULL_LEVEL) {
      binStatus = 2;
    }
    else if (fill < 65) {
      binStatus = 0;
    }
  }

  else if (binStatus == 2) {

    if (fill < 85) {

      if (fill >= WARNING_LEVEL) {
        binStatus = 1;
      }
      else {
        binStatus = 0;
      }
    }
  }
}


// ======================================
// CONTROL LEDS
// ======================================

void controlLEDs() {

  if (binStatus == 0) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  }

  else {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  }
}


// ======================================
// WIFI CONNECTION
// ======================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  if (millis() - lastWiFiAttempt < WIFI_RETRY_INTERVAL) {
    return;
  }

  lastWiFiAttempt = millis();

  Serial.println("Connecting to WiFi...");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}


// ======================================
// SEND DATA TO THINGSPEAK
// ======================================

void sendToThingSpeak(int fill, float distance) {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi not connected. Upload skipped.");
    return;
  }

  HTTPClient http;

  String url =
    "http://api.thingspeak.com/update?api_key=" +
    String(THINGSPEAK_API_KEY) +
    "&field1=" + String(fill) +
    "&field2=" + String(distance, 1) +
    "&field3=" + String(binStatus);

  http.begin(url);
  http.setTimeout(5000);

  int responseCode = http.GET();

  if (responseCode > 0) {

    Serial.print("ThingSpeak response: ");
    Serial.println(responseCode);

    Serial.println("Data upload attempted successfully.");
  }

  else {

    Serial.print("Upload error: ");
    Serial.println(responseCode);
  }

  http.end();
}


// ======================================
// SETUP
// ======================================

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  Serial.println();
  Serial.println("==============================");
  Serial.println("      BINSENSE STARTED");
  Serial.println("==============================");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  lastWiFiAttempt = millis();

  Serial.println("Starting WiFi connection...");
}


// ======================================
// MAIN LOOP
// ======================================

void loop() {

  connectWiFi();

  float distance = getDistance();

  if (distance < 0) {

    Serial.println("Sensor reading failed!");

    delay(2000);
    return;
  }

  int fill = calculateFill(distance);

  updateBinStatus(fill);

  controlLEDs();

  // Serial Monitor output

  Serial.println();
  Serial.println("----- BINSENSE READINGS -----");

  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.println(" cm");

  Serial.print("Fill Level: ");
  Serial.print(fill);
  Serial.println("%");

  Serial.print("Bin Status: ");

  if (binStatus == 0) {
    Serial.println("NORMAL");
  }
  else if (binStatus == 1) {
    Serial.println("WARNING");
  }
  else {
    Serial.println("FULL");
  }

  Serial.println("-----------------------------");

  // Upload every 16 seconds

  if (millis() - lastUpload >= UPLOAD_INTERVAL) {

    sendToThingSpeak(fill, distance);

    lastUpload = millis();
  }

  delay(2000);
}
