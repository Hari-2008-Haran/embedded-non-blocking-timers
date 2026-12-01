# Wokwi Simulation Setup

This folder contains a browser-simulated ESP32 version of the Level 4 IoT capstone.

## What is simulated

- ESP32 DevKit v1
- Potentiometer used as a controllable analogue light-sensor input
- Wokwi virtual Wi-Fi
- MQTT publishing to the same demo topic used by the dashboard

The potentiometer is a stand-in for the LDR circuit. Turning its knob changes the analogue reading.

## Run it

1. Open https://wokwi.com/ and create a new **ESP32** project.
2. Copy `esp32_iot_monitor.ino` into the sketch editor.
3. Add a `libraries.txt` file containing `PubSubClient`.
4. Open the diagram editor and replace its content with `diagram.json` from this folder.
5. Start the simulation.
6. Open the dashboard at `../dashboard/index.html` in a browser tab. Keep the simulation running.
7. If the dashboard does not receive messages, check the Serial Monitor and confirm that both files use the same MQTT topic.

## MQTT details

- Broker: `broker.hivemq.com`
- Port: `1883`
- Topic: `iot-capstone/lokesh/light`
- Wi-Fi: `Wokwi-GUEST` (no password)

This is a public demonstration broker and topic. Do not publish personal or confidential information.

## Evidence for submission

Capture your own screenshots while the simulation is running:
- ESP32 and potentiometer in Wokwi
- Serial Monitor showing Wi-Fi/MQTT connection and published readings
- Dashboard showing incoming readings

Label the evidence as **simulation evidence**. It is not proof of physical ESP32 hardware testing.
