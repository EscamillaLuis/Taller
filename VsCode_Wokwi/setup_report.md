# Setup Report — Smart Home Dashboard ESP32

Fecha de generación: 2026-05-19

---

## Correcciones aplicadas

### 1. Bug crítico: tamaño incorrecto del array de atributos compartidos (`main.cpp:47`)
- **Problema:** `std::array<const char *, 6U>` declaraba 6 elementos pero el inicializador solo contenía 5.  
  En C++ esto produce un elemento `nullptr` en la posición 5, causando comportamiento indefinido al iterar.
- **Corrección:** Cambiado a `std::array<const char *, 5U>`.

### 2. Modularización de credenciales (`main.cpp` → `include/secrets.h`)
- **Problema:** SSID, contraseña WiFi, token de ThingsBoard y servidor estaban como literales en el código fuente.
- **Corrección:**
  - Creado `include/secrets.h` con macros `SECRET_WIFI_SSID`, `SECRET_WIFI_PASSWORD`, `SECRET_TB_TOKEN`, `SECRET_TB_SERVER`, `SECRET_TB_PORT`.
  - `main.cpp` ahora incluye `"secrets.h"` y usa esas macros para inicializar sus constantes internas.
  - `include/secrets.h` agregado a `.gitignore` para evitar exposición accidental de credenciales.

### 3. Mejoras en `platformio.ini`
| Cambio | Motivo |
|--------|--------|
| `monitor_speed = 115200` | Habilita `pio device monitor` con el baud rate correcto |
| `src_dir = .` | `main.cpp` está en la raíz del proyecto, no en `src/` |
| `bblanchon/ArduinoJson@^6.21.2` | Fija ArduinoJson en v6 (compatible con ThingsBoard 0.12.2 y con `StaticJsonDocument`) |

### 4. Organización de assets de ThingsBoard
- Creada carpeta `thingsboard_assets/` en la raíz del repositorio.
- Creado `thingsboard_assets/README_import.md` con el orden y destino exacto de importación de cada archivo JSON.

---

## Librerías declaradas en `platformio.ini`

| Librería | Versión | Propósito |
|----------|---------|-----------|
| `thingsboard/ThingsBoard` | `^0.12.2` | Cliente MQTT/HTTP para ThingsBoard |
| `bblanchon/ArduinoJson` | `^6.21.2` | Serialización JSON (fijado en v6) |
| `knolleary/PubSubClient` | `^2.8` | MQTT de bajo nivel |
| `arduino-libraries/ArduinoMqttClient` | `^0.1.8` | Capa MQTT usada por ThingsBoard SDK |
| `jandrassy/ArduinoOTA` | `^1.1.0` | Actualizaciones Over-The-Air |
| `marcoschwartz/LiquidCrystal_I2C` | `^1.1.4` | Pantalla LCD I2C 20×4 |
| `adafruit/DHT sensor library` | `^1.4.6` | Sensor de temperatura/humedad DHT22 |
| `adafruit/Adafruit Unified Sensor` | `^1.1.14` | Capa de abstracción de sensores Adafruit |

---

## Hardware objetivo

| Parámetro | Valor |
|-----------|-------|
| Placa | ESP32 DOIT DevKit V1 |
| Framework | Arduino |
| Sensor temperatura/humedad | DHT22 en pin GPIO 15 |
| Pantalla LCD | I2C 20×4, dirección 0x27 |
| LEDs de estado | GPIO 25, 33, 32, 26, 27 |
| Protocolo IoT | MQTT sobre TCP (puerto 1883) |

---

## Pasos para subir el firmware al hardware

1. **Instalar PlatformIO** (si no está instalado):  
   En VS Code → extensión *PlatformIO IDE* → instalar.

2. **Configurar credenciales:**  
   Edita `esp32/include/secrets.h` y reemplaza los valores de:
   ```c
   #define SECRET_WIFI_SSID     "TU_SSID"
   #define SECRET_WIFI_PASSWORD "TU_PASSWORD"
   #define SECRET_TB_TOKEN      "TU_TOKEN_DE_THINGSBOARD"
   ```

3. **Instalar dependencias:**  
   ```
   pio pkg install
   ```
   O simplemente abre el proyecto en VS Code con PlatformIO — instala automáticamente.

4. **Compilar:**  
   ```
   pio run
   ```

5. **Conectar el ESP32** vía USB y flashear:  
   ```
   pio run --target upload
   ```

6. **Monitorear la consola serial** (115200 baud):  
   ```
   pio device monitor
   ```

7. **Importar los dashboards y assets** en ThingsBoard  
   → ver `thingsboard_assets/README_import.md` para el orden de importación.

---

## Notas adicionales

- El sketch `wokwi/sketch/sketch.ino` es la variante para el simulador Wokwi.  
  Usa `PubSubClient` directamente en lugar del ThingsBoard SDK, con lógica más robusta  
  (intervalos no bloqueantes, NaN-check en lecturas DHT). Útil para pruebas sin hardware.

- El archivo `Taller.ino` en la raíz es un sketch independiente de taller que usa  
  un sensor SCD41 (CO₂/Temp/Humedad) con API REST HTTP. No es parte del flujo principal.

- Las variables `previousStateChange`, `previousDataSend` y `telemetrySendInterval`  
  en `main.cpp` fueron declaradas con la intención de implementar un intervalo de envío  
  no bloqueante; la implementación actual usa `delay(2000)` en su lugar.  
  Son candidatas a refactorización futura si se requiere OTA o respuesta RPC más ágil.
