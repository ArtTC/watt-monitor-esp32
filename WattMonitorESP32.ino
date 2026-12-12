#include "src/config/config.h"
#include "src/config/secrets.h"
#include "src/network/WifiManager.h"
#include "src/network/ApiClient.h"
#include "src/sensors/SolarSensor.h"
#include "src/utils/DeviceInfo.h"

WifiManager wifiManager;
ApiClient apiClient;
SolarSensor solarSensor;
DeviceInfo deviceInfo;

unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("\n=== Watt Monitor ESP32 ===");

  deviceInfo.begin();
  Serial.print("ID (MAC): ");
  Serial.println(deviceInfo.macAddress());

  wifiManager.begin(WIFI_SSID, WIFI_PASSWORD);
  const bool sensorReady = solarSensor.begin();
  if (!sensorReady) {
    Serial.println("Verifique a ligacao do INA219. O envio de medicoes sera suspenso.");
  }

  if (wifiManager.ensureConnected()) {
    Serial.print("Wi-Fi conectado. IP: ");
    Serial.println(wifiManager.localIP());
  } else {
    Serial.println("Wi-Fi ainda não conectado. O firmware tentará novamente.");
  }
}

void loop() {
  if (!wifiManager.ensureConnected()) {
    delay(1000);
    return;
  }

  const unsigned long now = millis();
  if (now - lastSend >= SEND_INTERVAL_MS) {
    lastSend = now;

    SolarMeasurement measurement = solarSensor.read();
    if (measurement.voltage <= 0.0f) {
      Serial.println("Leitura invalida do INA219; medicao nao enviada.");
      return;
    }
    Serial.printf("Tensao: %.2f V | Corrente: %.3f A | Potencia: %.2f W\n",
                  measurement.voltage, measurement.current, measurement.power);

    const bool sent = apiClient.sendMeasurement(
      SERVER_URL, deviceInfo.macAddress(), measurement
    );

    Serial.println(sent ? "Medição enviada com sucesso." : "Falha ao enviar medição.");
  }

  delay(20);
}
