#include "DeviceInfo.h"
#include <WiFi.h>

void DeviceInfo::begin() {
  WiFi.mode(WIFI_STA);
}

String DeviceInfo::macAddress() const {
  return WiFi.macAddress();
}
