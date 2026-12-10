# Level 3 — ESP32 MQTT Sensor Monitor with Offline Buffering

**Maintainer:** Hariharan ([Hari-2008-Haran](https://github.com/Hari-2008-Haran))  
**Original project:** [lokesh08-cloud/embedded-non-blocking-timers](https://github.com/lokesh08-cloud/embedded-non-blocking-timers) — credit to the original author.

## Overview
This project reads an LDR light sensor with an ESP32 and publishes readings to an MQTT broker over Wi-Fi. If Wi-Fi or MQTT is unavailable, readings are queued in a fixed-size RAM buffer and sent after the connection returns.

## Requirements covered
- Sensor readings published over Wi-Fi using MQTT.
- Periodic Wi-Fi and MQTT reconnect attempts.
- Offline readings buffered and delivered after reconnection.
- Non-blocking sampling and retry scheduling using `millis()`.

## Hardware
- ESP32 DevKit board
- LDR (photoresistor)
- 10 kΩ resistor
- Breadboard and jumper wires

## Wiring
See [wiring-diagram.svg](wiring-diagram.svg).
- LDR first leg → 3.3V
- LDR second leg / divider junction → GPIO 34
- 10 kΩ resistor from GPIO 34 junction → GND

This divider orientation generally gives a higher ADC reading in brighter light. ADC values vary by board and sensor.

## Software
- Arduino IDE with ESP32 board support
- PubSubClient library by Nick O'Leary
- Built-in ESP32 WiFi library

## Configure and upload
1. Open `esp32_mqtt_buffer.ino` in Arduino IDE.
2. Install **PubSubClient** from Library Manager.
3. Set `WIFI_SSID` and `WIFI_PASSWORD` near the top of the sketch. Do not commit personal Wi-Fi credentials.
4. Select your ESP32 board and serial port.
5. Upload and open Serial Monitor at 115200 baud.

## MQTT destination
This version uses the public test broker `test.mosquitto.org:1883` and topic `Hari-2008-Haran/level3/ldr`. This broker is public and unencrypted; use it only for non-sensitive demonstration data. Public test brokers are not guaranteed to be available and other users may see or publish to public topics.

Subscribe to the topic with MQTT Explorer or another MQTT client to see live JSON messages.

## Offline buffering and reconnect behavior
- Sensor sampling continues every 1 second regardless of network state.
- Wi-Fi reconnection is retried on a timer.
- MQTT reconnection is retried on a separate timer.
- When disconnected, readings enter a 50-entry FIFO RAM queue.
- Once MQTT reconnects, the oldest queued item is published first; queued messages are drained before the newest live reading is sent.
- If the queue fills, the oldest unsent reading is discarded to make room for the newest. A counter reports how many were dropped.
- The queue is in RAM, so a power loss or reset clears pending readings. Persistent storage is intentionally out of scope for this small build.

## Evidence: verify data arriving
A hardware run is needed to produce genuine broker evidence; this repository does not claim a device test has already happened.
1. Subscribe to `Hari-2008-Haran/level3/ldr` on `test.mosquitto.org` using MQTT Explorer.
2. Power the ESP32 and confirm JSON messages arrive with `device`, `seq`, `uptime_ms`, and `ldr` fields.
3. Temporarily switch off the ESP32's Wi-Fi access point, or otherwise interrupt network access. Confirm the Serial Monitor reports queued readings.
4. Restore Wi-Fi. Confirm the Serial Monitor reports MQTT reconnection and queued messages being published, and observe the messages arrive in the subscriber.
5. Save screenshots of the MQTT subscriber showing received messages and the Serial Monitor showing offline queueing followed by reconnection/draining. Add them to this folder as `evidence/mqtt-received.png` and `evidence/offline-reconnect.png`.

## Example payload
```json
{"device":"esp32-a1b2c3d4","seq":12,"uptime_ms":12000,"ldr":1840}
```

## Limitations
This is a demonstration using a public, non-TLS MQTT broker and an in-memory queue. For production, use an authenticated TLS broker, unique access-controlled topics, and persistent storage (for example, ESP32 Preferences or LittleFS) if readings must survive power loss.
