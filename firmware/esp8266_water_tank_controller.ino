/*
 * ESP8266 Smart Water Tank Level Monitor & Auto Pump Controller (JSN-SR04T + 30A Relay)
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/iot-smart-water-tank-level-pump-controller/
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define TRIG_PIN  D5
#define ECHO_PIN  D6
#define PUMP_PIN  D1

// Configure your tank geometry (cm from sensor face)
const float DIST_EMPTY_CM = 120.0f;
const float DIST_FULL_CM  = 25.0f;  // Must be >= 22cm for JSN-SR04T blind zone
const int   AUTO_ON_PCT   = 25;
const int   AUTO_OFF_PCT  = 92;

bool pumpRunning = false;
int currentLevelPct = 0;

ESP8266WebServer server(80);

float measureDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1.0f;
  return (duration * 0.0343f) / 2.0f;
}

void setPump(bool on) {
  pumpRunning = on;
  digitalWrite(PUMP_PIN, on ? LOW : HIGH); // Active-LOW relay
}

void handleRoot() {
  String json = "{\"tank_level_pct\":" + String(currentLevelPct) +
                ",\"pump\":\"" + String(pumpRunning ? "ON" : "OFF") + "\"}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PUMP_PIN, OUTPUT);
  setPump(false);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  server.on("/", handleRoot);
  server.begin();
  Serial.println("Avesh Tech Water Tank Controller Started.");
}

void loop() {
  server.handleClient();
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck >= 3000) {
    lastCheck = millis();
    float d = measureDistanceCm();
    if (d > 0) {
      int pct = (int)((DIST_EMPTY_CM - d) * 100.0f / (DIST_EMPTY_CM - DIST_FULL_CM));
      currentLevelPct = constrain(pct, 0, 100);

      if (!pumpRunning && currentLevelPct <= AUTO_ON_PCT) setPump(true);
      if (pumpRunning && currentLevelPct >= AUTO_OFF_PCT) setPump(false);

      Serial.printf("Dist: %.1f cm | Level: %d%% | Pump: %s\n",
                    d, currentLevelPct, pumpRunning ? "ON" : "OFF");
    }
  }
}
