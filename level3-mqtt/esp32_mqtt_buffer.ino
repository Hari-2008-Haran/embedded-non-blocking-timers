/*
  Level 3: ESP32 LDR -> MQTT with reconnect + offline RAM queue
  Maintainer: Hariharan (Hari-2008-Haran)
  Original project structure and implementation credited to lokesh08-cloud.

  Libraries:
    - ESP32 Arduino core (WiFi)
    - PubSubClient by Nick O'Leary

  LDR divider:
    3V3 --- LDR ---+--- GPIO34
                   |
                  10k
                   |
                  GND
*/

#include <WiFi.h>
#include <PubSubClient.h>

// Enter your Wi-Fi details locally. Do not commit real credentials.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* MQTT_HOST = "test.mosquitto.org";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_TOPIC = "Hari-2008-Haran/level3/ldr";

const int LDR_PIN = 34;
const unsigned long SAMPLE_INTERVAL_MS = 1000UL;
const unsigned long WIFI_RETRY_INTERVAL_MS = 10000UL;
const unsigned long MQTT_RETRY_INTERVAL_MS = 5000UL;
const size_t QUEUE_CAPACITY = 50;

struct Reading {
  uint32_t sequence;
  uint32_t uptimeMs;
  int ldr;
};

Reading queueData[QUEUE_CAPACITY];
size_t queueHead = 0;
size_t queueTail = 0;
size_t queueCount = 0;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

unsigned long lastSampleMs = 0;
unsigned long lastWifiAttemptMs = 0;
unsigned long lastMqttAttemptMs = 0;
uint32_t nextSequence = 0;
uint32_t droppedReadings = 0;

String deviceId;

bool queueIsEmpty() {
  return queueCount == 0;
}

bool enqueueReading(const Reading& reading) {
  if (queueCount == QUEUE_CAPACITY) {
    // Keep the newest data: discard the oldest unsent item.
    queueHead = (queueHead + 1) % QUEUE_CAPACITY;
    queueCount--;
    droppedReadings++;
  }

  queueData[queueTail] = reading;
  queueTail = (queueTail + 1) % QUEUE_CAPACITY;
  queueCount++;
  return true;
}

bool publishReading(const Reading& reading) {
  char payload[160];
  snprintf(payload, sizeof(payload),
           "{\"device\":\"%s\",\"seq\":%lu,\"uptime_ms\":%lu,\"ldr\":%d}",
           deviceId.c_str(),
           (unsigned long)reading.sequence,
           (unsigned long)reading.uptimeMs,
           reading.ldr);

  return mqtt.publish(MQTT_TOPIC, payload);
}

bool publishOldestQueued() {
  if (queueIsEmpty() || !mqtt.connected()) {
    return false;
  }

  const Reading reading = queueData[queueHead];
  if (!publishReading(reading)) {
    return false; // Keep it queued; retry after connection recovers.
  }

  queueHead = (queueHead + 1) % QUEUE_CAPACITY;
  queueCount--;
  Serial.printf("Published buffered seq=%lu; remaining=%u\n",
                (unsigned long)reading.sequence,
                (unsigned int)queueCount);
  return true;
}

void startWifiIfDue(unsigned long now) {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  if (now - lastWifiAttemptMs >= WIFI_RETRY_INTERVAL_MS) {
    lastWifiAttemptMs = now;
    Serial.println("Wi-Fi disconnected; starting reconnect attempt");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}

void reconnectMqttIfDue(unsigned long now) {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) {
    return;
  }

  if (now - lastMqttAttemptMs < MQTT_RETRY_INTERVAL_MS) {
    return;
  }

  lastMqttAttemptMs = now;
  Serial.print("Connecting to MQTT... ");

  const String clientId = "esp32-" + deviceId;
  if (mqtt.connect(clientId.c_str())) {
    Serial.println("connected");
  } else {
    Serial.printf("failed, state=%d\n", mqtt.state());
  }
}

void sampleSensor(unsigned long now) {
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) {
    return;
  }

  lastSampleMs = now;

  Reading reading;
  reading.sequence = nextSequence++;
  reading.uptimeMs = now;
  reading.ldr = analogRead(LDR_PIN);

  Serial.printf("Sample seq=%lu, LDR=%d\n",
                (unsigned long)reading.sequence, reading.ldr);

  if (mqtt.connected() && queueIsEmpty()) {
    if (!publishReading(reading)) {
      Serial.println("Publish failed; buffering current reading");
      enqueueReading(reading);
    }
  } else {
    enqueueReading(reading);
    Serial.printf("Offline/buffered. Queue=%u, dropped=%lu\n",
                  (unsigned int)queueCount,
                  (unsigned long)droppedReadings);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LDR_PIN, INPUT);
  analogReadResolution(12);

  const uint64_t chipId = ESP.getEfuseMac();
  char idBuffer[16];
  snprintf(idBuffer, sizeof(idBuffer), "%08lx",
           (unsigned long)(chipId & 0xFFFFFFFF));
  deviceId = String(idBuffer);

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setSocketTimeout(2);
  mqtt.setKeepAlive(20);

  Serial.println("\nESP32 MQTT offline-buffer demo");
  Serial.printf("Device ID: %s\n", deviceId.c_str());

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastWifiAttemptMs = millis();
}

void loop() {
  const unsigned long now = millis();

  startWifiIfDue(now);
  reconnectMqttIfDue(now);

  if (mqtt.connected()) {
    mqtt.loop();

    // Drain one queued item per loop pass to keep loop work bounded.
    publishOldestQueued();
  }

  sampleSensor(now);
}
