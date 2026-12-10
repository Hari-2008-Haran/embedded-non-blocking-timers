/*
  Level 4 IoT Capstone - Wokwi simulation edition
  Maintainer: Hariharan (Hari-2008-Haran)
  Based on the project by lokesh08-cloud:
  https://github.com/lokesh08-cloud/embedded-non-blocking-timers
  Potentiometer on GPIO34 stands in for the LDR sensor.
  MQTT demo broker is public and unencrypted: demonstration use only.
*/
#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";
const char* MQTT_HOST = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_TOPIC = "Hari-2008-Haran/level4/light";

const int SENSOR_PIN = 34;
const unsigned long SAMPLE_INTERVAL_MS = 5000;
const unsigned long WIFI_RETRY_INTERVAL_MS = 10000;
const unsigned long MQTT_RETRY_INTERVAL_MS = 5000;
const size_t QUEUE_CAPACITY = 20;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

struct Reading {
  unsigned long seq;
  int light;
  unsigned long uptimeMs;
};
Reading queueData[QUEUE_CAPACITY];
size_t queueHead = 0;
size_t queueCount = 0;

unsigned long lastSample = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastMqttAttempt = 0;
unsigned long sequenceNumber = 0;

void enqueueReading(const Reading& item) {
  if (queueCount == QUEUE_CAPACITY) {
    queueHead = (queueHead + 1) % QUEUE_CAPACITY;
    queueCount--;
    Serial.println("Offline queue full: oldest sample dropped");
  }
  size_t tail = (queueHead + queueCount) % QUEUE_CAPACITY;
  queueData[tail] = item;
  queueCount++;
}

void connectWiFiWhenDue(unsigned long now) {
  if (WiFi.status() == WL_CONNECTED) return;
  if (now - lastWiFiAttempt < WIFI_RETRY_INTERVAL_MS) return;
  lastWiFiAttempt = now;
  Serial.println("Connecting to Wokwi virtual Wi-Fi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);
}

void connectMQTTWhenDue(unsigned long now) {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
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

void sampleSensor(unsigned long now) {
  Reading item;
  item.seq = ++sequenceNumber;
  item.light = analogRead(SENSOR_PIN);
  item.uptimeMs = now;
  enqueueReading(item);
  Serial.printf("Sample #%lu light=%d queue=%u\\n", item.seq, item.light, (unsigned)queueCount);
}

void publishOneQueuedReading() {
  if (!mqtt.connected() || queueCount == 0) return;
  Reading item = queueData[queueHead];
  char payload[160];
  snprintf(payload, sizeof(payload),
           "{\\\"device\\\":\\\"wokwi-esp32\\\",\\\"seq\\\":%lu,\\\"light\\\":%d,\\\"uptime_ms\\\":%lu,\\\"simulated\\\":true}",
           item.seq, item.light, item.uptimeMs);
  if (mqtt.publish(MQTT_TOPIC, payload)) {
    queueHead = (queueHead + 1) % QUEUE_CAPACITY;
    queueCount--;
    Serial.print("Published: ");
    Serial.println(payload);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(2);
  Serial.println("\\nLevel 4 IoT Capstone - Wokwi simulation");
  lastWiFiAttempt = millis() - WIFI_RETRY_INTERVAL_MS;
}

void loop() {
  unsigned long now = millis();
  connectWiFiWhenDue(now);
  connectMQTTWhenDue(now);

  if (WiFi.status() == WL_CONNECTED && mqtt.connected()) {
    mqtt.loop();
  }

  if (now - lastSample >= SAMPLE_INTERVAL_MS) {
    lastSample = now;
    sampleSensor(now);
  }

  publishOneQueuedReading();
}
