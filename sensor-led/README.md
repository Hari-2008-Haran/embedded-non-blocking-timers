# Sensor-to-Output: LDR Controls an LED

**Maintained by:** Hariharan  
**GitHub:** [Hari-2008-Haran](https://github.com/Hari-2008-Haran)

## Aim
Read light intensity using a light-dependent resistor (LDR) and control an LED without blocking the Arduino loop.

## Components
- Arduino Uno
- LDR (photoresistor)
- 10 kΩ resistor
- LED
- 220 Ω resistor
- Breadboard and jumper wires

## Circuit connections

| Component connection | Arduino connection |
|---|---|
| LDR first leg | 5V |
| LDR second leg / sensor junction | A0 |
| 10 kΩ resistor from sensor junction | GND |
| LED anode through 220 Ω resistor | D9 |
| LED cathode | GND |

The LDR and 10 kΩ resistor form a voltage divider. The junction between them connects to A0. See [wiring diagram](wiring-diagram.svg).

## How the program works
1. The Arduino checks the sensor every 100 milliseconds using millis().
2. It reads the analog value from pin A0.
3. If the reading is below LIGHT_THRESHOLD, the program considers the environment dark and turns the LED on.
4. Otherwise, it turns the LED off.
5. The reading and LED state are printed to the Serial Monitor at 9600 baud.

The loop does not use delay(), so other tasks can run while the sensor waits for its next sample time.

## Upload and test
1. Open ldr_led.ino in Arduino IDE.
2. Connect the Arduino Uno to your computer.
3. Select Arduino Uno and the correct port.
4. Upload the sketch.
5. Open Serial Monitor and select 9600 baud.
6. Cover and uncover the LDR to observe the LED response.

## Adjust the light threshold
The starting threshold is 500. Watch the Serial Monitor in bright and dim conditions, then adjust LIGHT_THRESHOLD in the sketch to suit your sensor and room.

## Project checklist
- [x] LDR reading on analog pin A0
- [x] Non-blocking 100 ms sampling with millis()
- [x] LED output on digital pin D9
- [x] Serial Monitor feedback
- [x] Circuit diagram included

## Original project credit
This implementation is based on the Sensor-LED example in [lokesh08-cloud/embedded-non-blocking-timers](https://github.com/lokesh08-cloud/embedded-non-blocking-timers/tree/main/sensor-led). The original project is credited here; this copy is maintained in my GitHub repository.
