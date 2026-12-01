# Level 4 Capstone — ESP32 IoT Light Monitor

A device-to-dashboard IoT project with ESP32 firmware, MQTT transport, offline buffering, and a browser dashboard demonstration.

## Architecture
See [system-diagram.svg](system-diagram.svg).

- Device: ESP32 + LDR voltage divider (or a virtual potentiometer in Wokwi)
- Transport: MQTT over Wi-Fi
- Dashboard: Browser page showing clearly labelled sample data in offline demo mode
- Reliability: timed reconnects and a bounded FIFO RAM queue in the simulator firmware
- Secrets: keep real Wi-Fi credentials in a local secrets file; never commit passwords

## Dashboard demonstration (no live readings)
1. Open [dashboard/index.html](dashboard/index.html) in a browser.
2. The page displays fixed example values and an example message log.
3. The dashboard does not connect to an ESP32, Wi-Fi, or MQTT and does not show live sensor readings.
4. All displayed values are labelled as sample data and must not be presented as real measurements.

## Wokwi simulation
The [wokwi folder](wokwi/) contains the ESP32 simulator sketch, circuit definition and library list. The simulator firmware is a separate optional demonstration of the device/MQTT part. You do not need to run it to view the offline dashboard sample.

## Hardware and wiring reference
- ESP32 DevKit, LDR/photoresistor, 10 kΩ resistor, breadboard and jumper wires
- Connect 3V3 → LDR → GPIO34 junction → 10 kΩ resistor → GND.
- Connect the junction to GPIO34. This divider orientation generally gives a higher ADC reading in brighter light.

## Reliability and power decisions
- The firmware samples periodically using millis() rather than blocking delays.
- Wi-Fi and MQTT reconnect attempts are rate-limited.
- A bounded FIFO RAM queue can hold readings while offline and send them oldest-first after reconnection.
- The queue is volatile: reset/power loss clears pending readings. Persistent storage would be needed to retain samples through power loss.
- The public MQTT broker used in the optional simulator is unauthenticated. Do not send personal or confidential data.

## Evidence
See [evidence/README.md](evidence/README.md). Label screenshots as simulation or sample-dashboard evidence. Do not claim hardware testing or live measurements unless you have actually performed them.

## Production hardening
For a real deployment, use a private TLS broker, authentication, per-device topic permissions, unique topic namespaces and persistent queue storage. Never commit Wi-Fi passwords or private broker credentials.
