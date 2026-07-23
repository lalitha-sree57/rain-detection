#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3QsLqqn2I"
#define BLYNK_TEMPLATE_NAME "Rain Detection"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// ---------- Credentials ----------
char auth[] = "YOUR_BLYNK_AUTH_TOKEN"; 
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// ---------- Pins ----------
#define RAIN_SENSOR_PIN 34
#define MOISTURE_SENSOR_PIN 35

// ---------- Rain Thresholds ----------
#define RAIN_WARNING_LEVEL 3000
#define RAIN_DETECTED_LEVEL 2400

// ---------- Cloth Thresholds ----------
#define NO_CLOTH_LEVEL 2700
#define DRY_CLOTH_LEVEL 2400
#define WET_CLOTH_LEVEL 2000

// ---------- Rain Flags ----------
bool rainWarningSent = false;
bool rainDetectedSent = false;
bool rainStoppedSent = true; 

// ---------- Cloth Flags ----------
bool clothPresent = false;
bool clothWasWet = false;
bool dryAlertSent = false;

BlynkTimer timer;

void checkSensors() {
  int rainValue = analogRead(RAIN_SENSOR_PIN);
  int moistureValue = analogRead(MOISTURE_SENSOR_PIN);

  Serial.print("Rain: ");
  Serial.print(rainValue);
  Serial.print(" | Cloth: ");
  Serial.println(moistureValue);

  // ================= RAIN LOGIC =================
  if (rainValue <= RAIN_DETECTED_LEVEL && !rainDetectedSent) {
    Serial.println("RAIN DETECTED");
    Blynk.logEvent("rain_detected", "Rain detected! Protect your clothes.");
    rainDetectedSent = true;
    rainWarningSent = true;
    rainStoppedSent = false;
  }
  else if (rainValue <= RAIN_WARNING_LEVEL && rainValue > RAIN_DETECTED_LEVEL && !rainWarningSent) {
    Serial.println("RAIN WARNING");
    Blynk.logEvent("rain_warning", "Rain may start soon.");
    rainWarningSent = true;
    rainStoppedSent = false;
  }
  else if (rainValue > RAIN_WARNING_LEVEL && !rainStoppedSent) {
    Serial.println("RAIN STOPPED");
    Blynk.logEvent("rain_stopped", "Rain stopped.");
    rainStoppedSent = true;
    rainDetectedSent = false;
    rainWarningSent = false;
  }

  // ================= CLOTH LOGIC =================
  if (moistureValue > NO_CLOTH_LEVEL) {
    clothPresent = false;
    clothWasWet = false;
    dryAlertSent = false;
  } 
  else if (moistureValue < WET_CLOTH_LEVEL) {
    clothPresent = true;
    clothWasWet = true;
    Serial.println("WET CLOTH DETECTED");
  } 
  else if (clothPresent && clothWasWet && moistureValue >= DRY_CLOTH_LEVEL && !dryAlertSent) {
    Serial.println("CLOTH DRY ALERT SENT");
    Blynk.logEvent("clothes_dried_alert", "Clothes are completely DRY. Please collect them.");
    dryAlertSent = true;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(MOISTURE_SENSOR_PIN, INPUT);
  
  Blynk.begin(auth, ssid, pass);
  timer.setInterval(2000L, checkSensors);
}

void loop() {
  Blynk.run();
  timer.run();
}
