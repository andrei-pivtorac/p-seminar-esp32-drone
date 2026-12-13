#include <esp_now.h>
#include <WiFi.h>

typedef struct struct_message {
  char text[32];
  int wert;
} struct_message;

struct_message incomingData;

// Wird automatisch aufgerufen, sobald ein Funkpaket ankommt
void OnDataRecv(const esp_now_recv_info *recv_info, const uint8_t *data, int len) {
  memcpy(&incomingData, data, sizeof(incomingData));
  
  Serial.print("Empfangen: ");
  Serial.print(incomingData.text);
  Serial.print(" | Wert: ");
  Serial.println(incomingData.wert);

//   // Eingebaute LED (GPIO 2) nicht auf der Platte mitdabei
//   digitalWrite(2, HIGH);
//   delay(100);
//   digitalWrite(2, LOW);

}

void setup() {
  Serial.begin(115200);
//   pinMode(2, OUTPUT); // Eingebaute LED auf vielen DevKits

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Fehler beim Starten von ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("Empfaenger bereit und wartet auf Daten...");
}

void loop() {
  // Bleibt leer – ESP-NOW arbeitet komplett über den Interrupt-Callback oben
}