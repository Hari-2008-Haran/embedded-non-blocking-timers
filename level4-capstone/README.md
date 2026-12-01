# Level 4 Capstone — ESP32 IoT Light Monitor

A complete device-to-dashboard IoT demonstration. An ESP32 samples an LDR, publishes JSON telemetry over Wi-Fi/MQTT, buffers readings while offline, and a browser dashboard displays live readings and connection status.

## Architecture
See [system-diagram.svg](system-diagram.svg).

- Device: ESP32 + LDR voltage divider
- Transport: MQTT over Wi-Fi using the public HiveMQ broker
- Dashboard: Static browser page using MQTT over secure WebSockets
- Reliability: timed reconnects, bounded FIFO RAM queue, periodic sampling
- Secrets: Wi-Fi credentials live in a local secrets.h file ignored by Git

## Hardware and wiring
- ESP32 DevKit, LDR/photoresistor, 10 kΩ resistor, breadboard and jumper wires
- Connect 3V3 → LDR → GPIO34 junction → 10 kΩ resistor → GND.
- Connect the junction to GPIO34. This divider orientation generally gives a higher ADC reading in brighter light.

## Firmware setup
1. Install Arduino IDE and ESP32 board support.
2. Install PubSubClient by Nick O'Leary through Library Manager.
3. Copy firmware/secrets.h.example to firmware/secrets.h.
4. Put your Wi-Fi SSID and password in the local secrets.h. Never commit that file.
5. Open firmware/esp32_iot_monitor.ino, select your ESP32 board/port and upload.
6. Open Serial Monitor at 115200 baud.

The firmware publishes to topic iot-capstone/lokesh/light on broker.hivemq.com:1883. This is a public unauthenticated demo broker; do not send sensitive data. Change the topic suffix for your own test.

## Dashboard setup
1. Open dashboard/index.html in a modern browser with internet access (or serve the folder with any static web server).
2. It connects to wss://broker.hivemq.com:8884/mqtt and subscribes to the same topic.
3. The page displays the latest light value, device ID, sequence number, uptime, message count and connection state.

## Reliability and power decisions
- Sensor sampling runs every 5 seconds using millis(), independently of network availability.
- Wi-Fi and MQTT reconnect attempts are rate-limited.
- Up to 50 readings are kept in a FIFO RAM queue while offline and sent oldest-first after reconnection.
- If full, the oldest pending sample is discarded and a counter is incremented.
- The queue is volatile: reset/power loss clears pending readings. Use NVS/Preferences or LittleFS for persistent storage.
- MQTT QoS 0 is used for this lightweight demo and does not guarantee broker delivery.
- Wi-Fi modem power saving is enabled. For battery deployment, measure current draw and consider deep sleep between samples with a deliberate buffering strategy.

## Evidence
See [evidence/README.md](evidence/README.md). Capture genuine screenshots of the dashboard receiving messages and offline buffering/recovery on Serial Monitor. Do not claim hardware testing until performed.

## Production hardening
The public broker is unauthenticated and topics are visible to other users. For production, use a private TLS broker, authentication, per-device ACLs, unique topic namespaces and persistent queue storage. Never commit Wi-Fi passwords or private broker credentials.
