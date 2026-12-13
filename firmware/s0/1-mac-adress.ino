#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  delay(500);
  Serial.print("Empfaenger MAC-Adresse: ");
  Serial.println(WiFi.macAddress());
}

void loop() {}