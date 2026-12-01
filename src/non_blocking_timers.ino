/*
  Non-blocking timer demonstration
  Board: Arduino Uno (built-in LED on pin 13)

  Task 1: Toggle the LED every 500 ms.
  Task 2: Print a status message every 2000 ms.

  Both tasks are scheduled independently with millis().
  No delay() is used, so loop() remains responsive.
*/

const byte LED_PIN = LED_BUILTIN;

const unsigned long LED_INTERVAL_MS = 500UL;
const unsigned long STATUS_INTERVAL_MS = 2000UL;

unsigned long previousLedTime = 0;
unsigned long previousStatusTime = 0;

bool ledState = LOW;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, ledState);

  Serial.begin(9600);
  Serial.println("Non-blocking timer demo started");
}

void loop() {
  const unsigned long now = millis();

  // Task 1: LED task (runs every 500 ms)
  if (now - previousLedTime >= LED_INTERVAL_MS) {
    previousLedTime = now;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }

  // Task 2: Serial status task (runs every 2000 ms)
  if (now - previousStatusTime >= STATUS_INTERVAL_MS) {
    previousStatusTime = now;
    Serial.println("System is running - loop is non-blocking");
  }

  // Other fast tasks can be added here without waiting.
}
