#ifndef WATT_MONITOR_API_CLIENT_H
#define WATT_MONITOR_API_CLIENT_H
#include <Arduino.h>
#include "../sensors/SolarSensor.h"

class ApiClient {
public:
  bool sendMeasurement(const char* serverUrl, const String& deviceId,
                       const SolarMeasurement& measurement);
};
#endif
