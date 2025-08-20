#include <WiFi.h>
#include "esp_wifi.h"
#include "wifi_names.h"

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(); 
  delay(100);

  Serial.printf("🚀 Loaded %d SSID names\n", WIFI_NAMES_COUNT);
}

void loop() {
  for (int i = 0; i < WIFI_NAMES_COUNT; i++) {
    broadcastSSID(wifi_names[i]);
    delay(10); // tránh treo chip
  }
}

void broadcastSSID(const char* ssid) {
  uint8_t packet[128] = {
    0x80, 0x00,                         // Beacon frame
    0x00, 0x00,                         // Duration
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, // Destination (broadcast)
    0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, // Source (fake MAC)
    0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, // BSSID (fake MAC)
    0x00, 0x00,                         // Seq-ctl
    // Fixed parameters
    0x00, 0x00, 0x00, 0x00,             // Timestamp
    0x64, 0x00,                         // Beacon interval
    0x31, 0x04                          // Capability info
  };

  int ssidLen = strlen(ssid);
  packet[36] = 0x00;      // SSID parameter set
  packet[37] = ssidLen;   // SSID length
  memcpy(&packet[38], ssid, ssidLen);

  int packetSize = 38 + ssidLen;

  esp_wifi_80211_tx(WIFI_IF_STA, packet, packetSize, false);
  Serial.printf("📡 Sent SSID: %s\n", ssid);
}
