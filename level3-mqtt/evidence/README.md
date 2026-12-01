# Evidence capture checklist

Evidence must come from an actual device and MQTT subscriber; do not submit fabricated screenshots.

## Capture 1 — Data arriving
- Start an MQTT subscriber (for example MQTT Explorer).
- Broker: test.mosquitto.org
- Port: 1883
- Topic: lokesh08-cloud/level3/ldr
- Capture a screenshot showing multiple JSON messages arriving.

## Capture 2 — Offline buffering and recovery
- Keep Serial Monitor open at 115200 baud.
- Interrupt Wi-Fi for a short period.
- Capture serial output showing readings being buffered.
- Restore Wi-Fi and capture output showing MQTT reconnecting and buffered sequence numbers publishing.
- Capture the MQTT subscriber receiving the queued messages after recovery.

Save the screenshots in this folder as:
- mqtt-received.png
- offline-reconnect.png

The source repository contains the firmware and test procedure, but no hardware execution is claimed until these screenshots are added.
