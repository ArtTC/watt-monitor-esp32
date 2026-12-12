#ifndef WATT_MONITOR_DEVICE_INFO_H
#define WATT_MONITOR_DEVICE_INFO_H
#include <Arduino.h>

class DeviceInfo {
public:
  void begin();
  String macAddress() const;
};
#endif
