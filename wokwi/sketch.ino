#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

// LCD
#define I2C_ADDR    0x27
#define LCD_COLUMNS 20
#define LCD_LINES   4
LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

// DHT SENSOR
#define DHTTYPE DHT22 
#define DHT_PIN 15
DHT dht(DHT_PIN, DHTTYPE);

// LED Pins
constexpr int LED_PIN1 = 25;
constexpr int LED_PIN2 = 33;
constexpr int LED_PIN3 = 32;
constexpr int LED_PIN4 = 26;
constexpr int LED_PIN5 = 27;

// Configuracion de WiFi y de ThingsBoard
constexpr char WIFI_SSID[] = "Wokwi-GUEST";
constexpr char WIFI_PASSWORD[] = "";
constexpr char TOKEN[] = "TU_ACCESS_TOKEN_AQUI"; // Token del dispositivo
constexpr char THINGSBOARD_SERVER[] = "thingsboard.cloud";
constexpr uint16_t THINGSBOARD_PORT = 1883U;
constexpr uint32_t SERIAL_DEBUG_BAUD = 115200U;

// Variables
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

bool deviceState1 = false, deviceState2 = false, deviceState3 = false, deviceState4 = false, deviceState5 = false;
int deviceValue5 = 0;
uint32_t previousDataSend = 0;
constexpr uint32_t telemetrySendInterval = 2000UL;

void InitWiFi() {
  Serial.println("Connecting to AP ...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to AP");
}

// Envia datos estáticos de diagnóstico al broker
void sendClientAttributes() {
  StaticJsonDocument<256> doc;
  doc["macAddress"] = WiFi.macAddress();
  doc["rssi"] = WiFi.RSSI();
  doc["channel"] = WiFi.channel();
  doc["bssid"] = WiFi.BSSIDstr();
  doc["localIp"] = WiFi.localIP().toString();
  doc["ssid"] = WiFi.SSID();
  doc["deviceValue5"] = deviceValue5;

  String payload;
  serializeJson(doc, payload);
  mqttClient.publish("v1/devices/me/attributes", payload.c_str());
  Serial.println("[MQTT] Atributos de diagnóstico enviados.");
}

// Callback central que procesa comandos desde ThingsBoard (Shared Attributes y RPC)
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  
  Serial.printf("\n[MQTT] Datos entrantes en: %s\n", topic);
  Serial.print("[MQTT] Payload: ");
  Serial.println(message);

  String topicStr = String(topic);

  // 1. MANEJO DE LEAN DE SWITCHES DESDE EL DASHBOARD (Shared Attributes)
  if (topicStr.startsWith("v1/devices/me/attributes")) {
    StaticJsonDocument<500> doc;
    DeserializationError error = deserializeJson(doc, message);
    if (!error) {
      if (doc.containsKey("deviceState1")) { deviceState1 = doc["deviceState1"]; digitalWrite(LED_PIN1, deviceState1); }
      if (doc.containsKey("deviceState2")) { deviceState2 = doc["deviceState2"]; digitalWrite(LED_PIN2, deviceState2); }
      if (doc.containsKey("deviceState3")) { deviceState3 = doc["deviceState3"]; digitalWrite(LED_PIN3, deviceState3); }
      if (doc.containsKey("deviceState4")) { deviceState4 = doc["deviceState4"]; digitalWrite(LED_PIN4, deviceState4); }
      if (doc.containsKey("deviceState5")) { deviceState5 = doc["deviceState5"]; digitalWrite(LED_PIN5, deviceState5); }
      Serial.println("[Atributos] Estado de LEDs sincronizado.");
    }
  }
  
  // 2. MANEJO DE COMANDOS DIRECTOS (RPC: set_switch)
  else if (topicStr.startsWith("v1/devices/me/rpc/request/")) {
    String requestId = topicStr.substring(26);
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, message);
    
    if (!error) {
      String method = doc["method"] | "";
      if (method == "set_switch") {
        // Extrae el valor numérico enviado por el widget knob/slider
        deviceValue5 = doc["params"]["switch"] | doc["params"] | 0;
        
        // Actualizar LCD de forma inmediata
        lcd.setCursor(0, 1);
        lcd.print("Value: ");
        lcd.print(deviceValue5);
        lcd.print("   "); // Limpia caracteres remanentes

        // Responder al servidor RPC para evitar Timeouts en la plataforma
        String responseTopic = "v1/devices/me/rpc/response/" + requestId;
        mqttClient.publish(responseTopic.c_str(), "{\"response\":1}");
        
        // Sincronizar el atributo del cliente en la nube
        StaticJsonDocument<50> attrDoc;
        attrDoc["deviceValue5"] = deviceValue5;
        String attrPayload;
        serializeJson(attrDoc, attrPayload);
        mqttClient.publish("v1/devices/me/attributes", attrPayload.c_str());

        Serial.printf("[RPC] Comando set_switch ejecutado con valor: %d\n", deviceValue5);
      }
    }
  }
}

void connectThingsBoard() {
  while (!mqttClient.connected()) {
    Serial.println("Conectando a ThingsBoard via MQTT Nativo...");
    if (mqttClient.connect("ESP32_Taller_Luis", TOKEN, "")) {
      Serial.println("¡Conectado exitosamente!");
      
      // Suscribirse a los tópicos de actualización de la plataforma
      mqttClient.subscribe("v1/devices/me/attributes");
      mqttClient.subscribe("v1/devices/me/rpc/request/+");
      
      // Solicitar estados de atributos al conectar para evitar desincronizaciones
      mqttClient.publish("v1/devices/me/attributes/request/1", "{\"sharedKeys\":\"deviceState1,deviceState2,deviceState3,deviceState4,deviceState5\"}");
      
      sendClientAttributes();
    } else {
      Serial.printf("Fallo, rc=%d. Reintentando en 5s...\n", mqttClient.state());
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(SERIAL_DEBUG_BAUD);
  
  // Inicializar LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Air Conditioner");
  lcd.setCursor(0, 1);
  lcd.print("Value: 0");

  dht.begin();

  pinMode(LED_PIN1, OUTPUT);
  pinMode(LED_PIN2, OUTPUT);
  pinMode(LED_PIN3, OUTPUT);
  pinMode(LED_PIN4, OUTPUT);
  pinMode(LED_PIN5, OUTPUT);

  InitWiFi();
  
  mqttClient.setServer(THINGSBOARD_SERVER, THINGSBOARD_PORT);
  mqttClient.setCallback(callback);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) InitWiFi();
  if (!mqttClient.connected())       connectThingsBoard();

  mqttClient.loop();

  uint32_t now = millis();
  if (now - previousDataSend >= telemetrySendInterval) {
    previousDataSend = now;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(t) && !isnan(h)) {
      // Publicar toda la estructura de telemetría esperada por el Dashboard
      StaticJsonDocument<256> doc;
      doc["tempIndoor"] = t;
      doc["humidity"] = h;
      doc["deviceValue5"] = deviceValue5;
      doc["tempOutdoor"] = random(12, 18);
      doc["energy"] = random(20, 35);

      String telemetryPayload;
      serializeJson(doc, telemetryPayload);
      mqttClient.publish("v1/devices/me/telemetry", telemetryPayload.c_str());
      
      // Actualizar dinámicamente la fuerza de la señal WiFi
      StaticJsonDocument<64> attrDoc;
      attrDoc["rssi"] = WiFi.RSSI();
      String attrPayload;
      serializeJson(attrDoc, attrPayload);
      mqttClient.publish("v1/devices/me/attributes", attrPayload.c_str());

      Serial.printf("Telemetria enviada -> T: %.1f C, H: %.1f %%\n", t, h);
    }
  }
}