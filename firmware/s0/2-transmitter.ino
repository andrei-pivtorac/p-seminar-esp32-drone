#include <esp_now.h>
#include <WiFi.h>

// HIER die MAC-Adresse von Board 2 eintragen (Hex-Format):
uint8_t receiverMac[] = {0xA0, 0xB1, 0xC2, 0xD3, 0xE4, 0xF5};

// Datenpaket-Struktur (muss auf Sender und Empfänger identisch sein)
typedef struct struct_message {
  char text[32];
  int wert;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("Sendestatus: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Erfolgreich!" : "Fehlgeschlagen");
}

void setup() {
  Serial.begin(115200);
  pinMode(0, INPUT_PULLUP); // Eingebaute BOOT-Taste auf GPIO 0

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Fehler beim Starten von ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, receiverMac, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Empfaenger konnte nicht hinzugefuegt werden");
    return;
  }
}

void loop() {
  // Wenn die BOOT-Taste gedrückt wird (LOW)
  if (digitalRead(0) == LOW) {
    strcpy(myData.text, "Hallo Drohne!");
    myData.wert = random(100, 999);

    esp_now_send(receiverMac, (uint8_t *) &myData, sizeof(myData));
    delay(400); // Kurzes Entprellen der Taste
  }
}