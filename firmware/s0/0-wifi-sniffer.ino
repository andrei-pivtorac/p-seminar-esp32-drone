#include <WiFi.h>
#include "esp_wifi.h"

// Zähler für empfangene Funkpakete
volatile uint32_t packetCount = 0;
volatile int lastRssi = 0;
uint8_t currentChannel = 1;

// Diese Funktion wird bei JEDEM aufgefangenen 2,4-GHz-Funkpaket ausgelöst
void wifiSnifferCallback(void* buf, wifi_promiscuous_pkt_type_t type) {
  wifi_promiscuous_pkt_t* pkt = (wifi_promiscuous_pkt_t*)buf;
  packetCount++;
  lastRssi = pkt->rx_ctrl.rssi; // Signalstärke in dBm messen
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Starte 2.4 GHz Funk-Empfaenger (Sniffer) ---");

  // WLAN im Station-Modus initialisieren, aber mit keinem Router verbinden
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  // Promiscuous Mode (Lauschmodus) aktivieren
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(&wifiSnifferCallback);
  esp_wifi_set_channel(currentChannel, WIFI_SECOND_CHAN_NONE);
}

void loop() {
  // Kanal wechseln (Kanäle 1 bis 13 im 2,4-GHz-Band)
  esp_wifi_set_channel(currentChannel, WIFI_SECOND_CHAN_NONE);
  packetCount = 0;
  lastRssi = -100;

  // 1,5 Sekunden lang auf diesem Kanal dem öffentlichen Funkverkehr lauschen
  delay(1500);

  // Ergebnis im Seriellen Monitor ausgeben
  Serial.printf("Kanal %2d (2.%03d GHz) | Empfangene Pakete: %4lu | Staerkstes Signal: %d dBm\n",
                currentChannel,
                407 + (currentChannel * 5), // Exakte Frequenz berechnen
                packetCount,
                lastRssi);

  currentChannel++;
  if (currentChannel > 13) {
    currentChannel = 1;
    Serial.println("------------------------------------------------------------------");
    
    // Zusätzlich einmal alle sichtbaren Sendestationen (Beacons) auflisten
    int n = WiFi.scanNetworks();
    Serial.printf("Gefundene 2.4-GHz-Sender in Reichweite: %d\n", n);
    for (int i = 0; i < min(n, 5); ++i) {
      Serial.printf("  -> %-22s | Kanal: %2d | Signal: %d dBm\n",
                    WiFi.SSID(i).c_str(), WiFi.channel(i), WiFi.RSSI(i));
    }
    Serial.println("------------------------------------------------------------------\n");
    WiFi.scanDelete();
    esp_wifi_set_promiscuous(true); // Sniffer wieder aktivieren
  }
}
