#include "SolarSensor.h"
#include "../config/config.h"
#include <Wire.h>

bool SolarSensor::begin() {
  Wire.begin(SDA, SCL);

  if (!_ina219.begin()) {
    Serial.println("ERRO: INA219 nao encontrado. Verifique VCC, GND, SDA e SCL.");
    _initialized = false;
    return false;
  }

  // Configuração comum para módulos INA219 com shunt de 0,1 ohm.
  // Confirme a resistência do shunt do seu módulo antes de usar esta calibração.
  _ina219.setCalibration_32V_2A();
  _initialized = true;
  Serial.println("INA219 inicializado com sucesso.");
  return true;
}

SolarMeasurement SolarSensor::read() {
  SolarMeasurement result = {0.0f, 0.0f, 0.0f};
  if (!_initialized) return result;

  // O INA219 mede a tensão de barramento em VIN-.
  // A tensão do painel é obtida somando a queda no shunt (VIN+ - VIN-).
  const float busVoltage = _ina219.getBusVoltage_V();
  const float shuntVoltage = _ina219.getShuntVoltage_mV() / 1000.0f;

  result.voltage = busVoltage + shuntVoltage;
  result.current = _ina219.getCurrent_mA() / 1000.0f;
  result.power = result.voltage * result.current;

  return result;
}
