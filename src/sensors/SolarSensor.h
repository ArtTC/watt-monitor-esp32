#ifndef WATT_MONITOR_SOLAR_SENSOR_H
#define WATT_MONITOR_SOLAR_SENSOR_H

#include <Arduino.h>
#include <Adafruit_INA219.h>

struct SolarMeasurement {
  float voltage;  // Tensão do painel em volts
  float current;  // Corrente em ampères
  float power;    // Potência em watts
};

class SolarSensor {
public:
  bool begin();
  SolarMeasurement read();

private:
  Adafruit_INA219 _ina219;
  bool _initialized = false;
};

#endif
