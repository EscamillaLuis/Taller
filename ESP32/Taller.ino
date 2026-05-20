#include <Wire.h>
#include "SparkFun_SCD4x_Arduino_Library.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// -------------------------
// Configuración WiFi y HTTP ThingsBoard
// -------------------------
const char* ssid = "PJEA-IoT";         
const char* password = "Pi3.141592";      
const char* access_token = "VKlXSwNhgJnAaOt3Oj7w"; 

// URL Base del Endpoint REST de ThingsBoard para Telemetría
const String tb_url = "http://thingsboard.cloud/api/v1/" + String(access_token) + "/telemetry";

// -------------------------
// Instancias de Clientes y Sensores
// -------------------------
SCD4x mySensor;
WiFiClient wifiClient;

// -------------------------
// Control de tiempo para envío instantáneo
// -------------------------
unsigned long lastSendTime = 0;
const unsigned long sendInterval = 5000UL; // Envío cada 5 segundos

void connectWiFi() {
  Serial.print("Conectando a WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n[WiFi] Conectado exitosamente.");
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Inicializar SCD41
  if (mySensor.begin() == false) {
    Serial.println("Sensor SCD4x no detectado. Verifique el cableado I2C.");
    while (1);
  }

  connectWiFi();
  lastSendTime = millis();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  unsigned long now = millis();
  if (now - lastSendTime > sendInterval) {
    lastSendTime = now;

    // Verificar si hay nuevos datos disponibles en el sensor SCD41
    if (mySensor.readMeasurement()) {
      uint16_t co2 = mySensor.getCO2();
      float temperature = mySensor.getTemperature();
      float humidity = mySensor.getHumidity();

      Serial.printf("[SCD41] CO2: %u ppm | Temp: %.2f C | Hum: %.2f %%\n", co2, temperature, humidity);

      // Empaquetar los datos instantáneos directamente en formato JSON
      StaticJsonDocument<200> jsonDoc;
      jsonDoc["temperature"] = temperature;
      jsonDoc["humidity"] = humidity;
      jsonDoc["co2"] = co2;

      String jsonPayload;
      serializeJson(jsonDoc, jsonPayload);

      // Iniciar cliente HTTP y realizar la petición POST
      HTTPClient http;
      http.begin(wifiClient, tb_url);
      http.addHeader("Content-Type", "application/json");

      Serial.println("\n[HTTP] Enviando datos instantáneos a ThingsBoard...");
      int httpResponseCode = http.POST(jsonPayload);

      if (httpResponseCode > 0) {
        Serial.printf("[HTTP] Respuesta del Servidor: %d\n", httpResponseCode);
        String response = http.getString();
        Serial.println("[HTTP] Cuerpo: " + response);
      } else {
        Serial.printf("[HTTP] Error en la petición POST: %s\n", http.errorToString(httpResponseCode).c_str());
      }
      
      http.end(); // Cerrar conexión
    }
  }
}