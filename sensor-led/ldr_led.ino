/*
  LDR light sensor controls an LED.
  Board: Arduino Uno

  LDR voltage divider:
    5V --- LDR ---+--- A0
                  |
                 10k ohm
                  |
                 GND

  LED:
    D9 --- 220 ohm --- LED anode
    LED cathode --- GND
*/

const byte LDR_PIN = A0;
const byte LED_PIN = 9;

const unsigned long SENSOR_INTERVAL_MS = 100UL;
const int LIGHT_THRESHOLD = 500; // Tune using Serial Monitor readings.

unsigned long previousSampleTime = 0;
int lightReading = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  const unsigned long now = millis();

  if (now - previousSampleTime >= SENSOR_INTERVAL_MS) {
    previousSampleTime = now;

    lightReading = analogRead(LDR_PIN);

    // With the documented divider, lower readings indicate less light.
    const bool isDark = (lightReading < LIGHT_THRESHOLD);
    digitalWrite(LED_PIN, isDark ? HIGH : LOW);

    Serial.print("LDR reading: ");
    Serial.print(lightReading);
    Serial.print(" | LED: ");
    Serial.println(isDark ? "ON (dark)" : "OFF (bright)");
  }

  // Other non-blocking work can run here.
}
