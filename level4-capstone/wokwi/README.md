# Wokwi Simulation Setup

**Maintainer:** Hariharan ([Hari-2008-Haran](https://github.com/Hari-2008-Haran))  
**Original project credit:** [lokesh08-cloud](https://github.com/lokesh08-cloud/embedded-non-blocking-timers)

This folder contains a browser-simulated ESP32 version of the Level 4 IoT capstone.

## What is simulated

- ESP32 DevKit v1
- Potentiometer used as a controllable analogue light-sensor input
- Wokwi virtual Wi-Fi
- MQTT publishing to a public demonstration topic

The potentiometer is a stand-in for the LDR circuit. Turning its knob changes the analogue reading.

## Run it

1. Open https://wokwi.com/ and create a new **ESP32** project.
2. Copy `esp32_iot_monitor.ino` into the sketch editor.
3. Add a `libraries.txt` file containing `PubSubClient`.
4. Open the diagram editor and replace its content with `diagram.json` from this folder.
5. Start the simulation.
6. Open the Serial Monitor to check Wi-Fi/MQTT connection messages and published readings.

## MQTT details

- Broker: `broker.hivemq.com`
- Port: `1883`
- Topic: `Hari-2008-Haran/level4/light`
- Wi-Fi: `Wokwi-GUEST` (no password)

This is a public demonstration broker and topic. Messages may be visible to others. Do not publish personal or confidential information. The main `dashboard/index.html` page is a static sample-data demonstration; it does not subscribe to MQTT or display these live messages.

## Evidence for submission

Capture your own screenshots while the simulation is running:
- ESP32 and potentiometer in Wokwi
- Serial Monitor showing Wi-Fi/MQTT connection and published readings

Label the evidence as **simulation evidence**. It is not proof of physical ESP32 hardware testing.
