#ifndef WATT_MONITOR_WIFI_MANAGER_H
#define WATT_MONITOR_WIFI_MANAGER_H
#include <Arduino.h>
#include <WiFi.h>

class WifiManager {
public:
  void begin(const char* ssid, const char* password);
  bool ensureConnected();
  String localIP() const;
private:
  const char* _ssid = nullptr;
  const char* _password = nullptr;
  unsigned long _lastAttempt = 0;
};
#endif
