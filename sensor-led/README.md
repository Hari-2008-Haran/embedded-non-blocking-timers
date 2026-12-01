# Sensor-to-Output: LDR Controls an LED

## Aim
Read a light-dependent resistor (LDR) at a sensible interval and control an LED based on the measured light level.

## Hardware
- Arduino Uno
- LDR (photoresistor)
- 10 kΩ resistor for the voltage divider
- LED
- 220 Ω resistor for LED current limiting
- Breadboard and jumper wires

## Wiring
See [wiring-diagram.svg](wiring-diagram.svg).

| Connection | Arduino |
|---|---|
| LDR first leg | 5V |
| LDR second leg / sensor junction | A0 |
| 10 kΩ resistor from sensor junction | GND |
| LED anode through 220 Ω resistor | D9 |
| LED cathode | GND |

The LDR and 10 kΩ resistor form a voltage divider. The junction is connected to A0.

## How it works
The sketch samples A0 every 100 ms using `millis()`. If the measured value is below the configurable threshold, the LED turns on; otherwise it turns off. With this divider orientation, a darker environment generally produces a lower analog reading.

## Run it
1. Wire the circuit as shown in the diagram.
2. Open `ldr_led.ino` in Arduino IDE.
3. Select Arduino Uno and the correct port, then upload.
4. Open Serial Monitor at 9600 baud to view sensor readings.
5. Cover or uncover the LDR and observe the LED respond.

## Adjusting sensitivity
Change `LIGHT_THRESHOLD` in the sketch to suit your room and LDR. Check the Serial Monitor readings in bright and dim conditions before choosing a threshold.

## Requirements
- [x] Sensor sampled at a sensible interval (100 ms)
- [x] Output responds to the sensor reading
- [x] Wiring diagram included
