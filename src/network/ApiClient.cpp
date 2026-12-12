#include "ApiClient.h"
#include <WiFi.h>
#include <HTTPClient.h>

bool ApiClient::sendMeasurement(const char* serverUrl, const String& deviceId,
                                const SolarMeasurement& measurement) {
  if (WiFi.status() != WL_CONNECTED) return false;

  String url(serverUrl);
  if (url.endsWith("/")) url.remove(url.length() - 1);
  url += "/api/medicao";

  HTTPClient http;
  http.setTimeout(5000);
  if (!http.begin(url)) {
    Serial.println("Não foi possível iniciar conexão HTTP.");
    return false;
  }

  http.addHeader("Content-Type", "application/json");
  String payload = "{\"esp_id\":\"" + deviceId +
    "\",\"tensao\":" + String(measurement.voltage, 3) +
    ",\"corrente\":" + String(measurement.current, 4) +
    ",\"potencia\":" + String(measurement.power, 3) + "}";

  const int statusCode = http.POST(payload);
  const String response = statusCode > 0 ? http.getString() : "";
  http.end();

  Serial.printf("HTTP status: %d\n", statusCode);
  if (response.length()) Serial.println(response);
  return statusCode >= 200 && statusCode < 300;
}
