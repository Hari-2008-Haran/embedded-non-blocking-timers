/*
  Level 4 Capstone: ESP32 -> MQTT -> browser dashboard
  Maintainer: Hariharan (Hari-2008-Haran)
  Based on the project by lokesh08-cloud:
  https://github.com/lokesh08-cloud/embedded-non-blocking-timers
  Sensor: LDR voltage divider on GPIO34
  Library: PubSubClient by Nick O'Leary
  Copy secrets.h.example to secrets.h and add local Wi-Fi credentials.
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h"

const char* MQTT_HOST = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_TOPIC = "Hari-2008-Haran/level4/light";
const uint8_t LDR_PIN = 34;
const unsigned long SAMPLE_MS = 5000UL;
const unsigned long WIFI_RETRY_MS = 10000UL;
const unsigned long MQTT_RETRY_MS = 5000UL;
const size_t QUEUE_SIZE = 50;

struct Sample { uint32_t seq; uint32_t uptime; uint16_t light; };
Sample queueData[QUEUE_SIZE];
size_t head = 0, tail = 0, count = 0;
uint32_t sequenceNumber = 0, dropped = 0;
unsigned long lastSample = 0, lastWifiTry = 0, lastMqttTry = 0;
String deviceId;
WiFiClient net;
PubSubClient mqtt(net);

void enqueue(const Sample& s) {
  if (count == QUEUE_SIZE) {
    head = (head + 1) % QUEUE_SIZE;
    --count;
    ++dropped;
    Serial.printf("Queue full; oldest sample dropped (total %lu)\\n", (unsigned long)dropped);
  }
  queueData[tail] = s;
  tail = (tail + 1) % QUEUE_SIZE;
  ++count;
}

bool publishSample(const Sample& s) {
  char payload[180];
  snprintf(payload, sizeof(payload),
    "{\\\"device\\\":\\\"%s\\\",\\\"seq\\\":%lu,\\\"uptime_ms\\\":%lu,\\\"light\\\":%u}",
    deviceId.c_str(), (unsigned long)s.seq, (unsigned long)s.uptime, s.light);
  return mqtt.publish(MQTT_TOPIC, payload);
}

void reconnectWiFi(unsigned long now) {
  if (WiFi.status() == WL_CONNECTED || now - lastWifiTry < WIFI_RETRY_MS) return;
  lastWifiTry = now;
  Serial.println("Wi-Fi reconnect attempt");
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void reconnectMqtt(unsigned long now) {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected() ||
      now - lastMqttTry < MQTT_RETRY_MS) return;
  lastMqttTry = now;
  String clientId = "esp32-capstone-" + deviceId;
  Serial.print("MQTT reconnect: ");
  if (mqtt.connect(clientId.c_str())) Serial.println("connected");
  else Serial.printf("failed, state=%d\\n", mqtt.state());
}

void sampleIfDue(unsigned long now) {
  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;
  Sample s = { sequenceNumber++, now, (uint16_t)analogRead(LDR_PIN) };
  Serial.printf("Sample seq=%lu light=%u\\n", (unsigned long)s.seq, s.light);
  if (mqtt.connected() && count == 0) {
    if (!publishSample(s)) enqueue(s);
  } else {
    enqueue(s);
    Serial.printf("Buffered; queue=%u\\n", (unsigned int)count);
  }
}

void drainOne() {
  if (!mqtt.connected() || count == 0) return;
  const Sample s = queueData[head];
  if (publishSample(s)) {
    head = (head + 1) % QUEUE_SIZE;
    --count;
    Serial.printf("Sent buffered seq=%lu; remaining=%u\\n",
                  (unsigned long)s.seq, (unsigned int)count);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(LDR_PIN, INPUT);
  uint64_t mac = ESP.getEfuseMac();
  char id[16];
  snprintf(id, sizeof(id), "%08lx", (unsigned long)(mac & 0xFFFFFFFF));
  deviceId = id;
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(2);
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastWifiTry = millis();
  Serial.printf("Capstone device %s starting\\n", deviceId.c_str());
}

void loop() {
  const unsigned long now = millis();
  reconnectWiFi(now);
  reconnectMqtt(now);
  if (mqtt.connected()) {
    mqtt.loop();
    drainOne();
  }
  sampleIfDue(now);
}
