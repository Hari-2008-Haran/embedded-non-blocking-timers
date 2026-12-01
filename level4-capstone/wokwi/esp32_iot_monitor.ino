/*
  Level 4 IoT Capstone - Wokwi simulation edition
  Potentiometer on GPIO34 stands in for the LDR sensor.
  Simulated readings are published to a public MQTT demo broker.
*/

#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* MQTT_HOST = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_TOPIC = "iot-capstone/lokesh/light";

const int SENSOR_PIN = 34;
const unsigned long SAMPLE_INTERVAL_MS = 5000;
const unsigned long WIFI_RETRY_INTERVAL_MS = 10000;
const unsigned long MQTT_RETRY_INTERVAL_MS = 5000;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

unsigned long lastSample = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastMqttAttempt = 0;
unsigned long sequenceNumber = 0;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  unsigned long now = millis();
  if (now - lastWiFiAttempt < WIFI_RETRY_INTERVAL_MS) return;
  lastWiFiAttempt = now;

  Serial.println("Connecting to Wokwi virtual Wi-Fi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);
}

void connectMQTT() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;

  unsigned long now = millis();
  if (now - lastMqttAttempt < MQTT_RETRY_INTERVAL_MS) return;
  lastMqttAttempt = now;

  String clientId = "wokwi-capstone-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.print("Connecting to MQTT... ");

  if (mqtt.connect(clientId.c_str())) {
    Serial.println("connected");
  } else {
    Serial.print("failed, state=");
    Serial.println(mqtt.state());
  }
}

void publishReading() {
  int rawValue = analogRead(SENSOR_PIN);
  sequenceNumber++;

  char payload[160];
  snprintf(payload, sizeof(payload),
           "{\"device\":\"wokwi-esp32\",\"sequence\":%lu,\"light_raw\":%d,\"uptime_ms\":%lu,\"simulated\":true}",
           sequenceNumber, rawValue, millis());

  if (mqtt.connected() && mqtt.publish(MQTT_TOPIC, payload)) {
    Serial.print("Published: ");
    Serial.println(payload);
  } else {
    Serial.println("MQTT unavailable; this sample was not delivered.");
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setKeepAlive(30);
  Serial.println("\nLevel 4 IoT Capstone - Wokwi simulation");
  connectWiFi();
}

void loop() {
  connectWiFi();

  if (WiFi.status() == WL_CONNECTED) {
    connectMQTT();
    mqtt.loop();
  }

  unsigned long now = millis();
  if (now - lastSample >= SAMPLE_INTERVAL_MS) {
    lastSample = now;
    publishReading();
  }
}
