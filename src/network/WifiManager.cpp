#include "WifiManager.h"

void WifiManager::begin(const char* ssid, const char* password) {
  _ssid = ssid;
  _password = password;
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(_ssid, _password);
  _lastAttempt = millis();
}

bool WifiManager::ensureConnected() {
  if (WiFi.status() == WL_CONNECTED) return true;
  if (millis() - _lastAttempt >= 10000UL) {
    Serial.println("Wi-Fi desconectado. Tentando reconectar...");
    WiFi.disconnect();
    WiFi.begin(_ssid, _password);
    _lastAttempt = millis();
  }
  return WiFi.status() == WL_CONNECTED;
}

String WifiManager::localIP() const {
  return WiFi.localIP().toString();
}
