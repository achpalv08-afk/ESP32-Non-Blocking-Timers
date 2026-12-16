// UpStartInterns - Task 02
// ESP32 Non-Blocking Timers using millis()
// Sensor task: 500 ms | Serial reporting task: 2000 ms

const int LDR_PIN = 34;   // Analog output from photoresistor sensor
const int LED_PIN = 25;   // LED control pin

const unsigned long SENSOR_INTERVAL = 500;
const unsigned long SERIAL_INTERVAL = 2000;

unsigned long previousSensorTime = 0;
unsigned long previousSerialTime = 0;

int sensorValue = 0;
bool ledState = false;

void setup() {
  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println();
  Serial.println("ESP32 Non-Blocking Timer Project");
  Serial.println("Sensor interval: 500 ms");
  Serial.println("Serial interval: 2000 ms");
}

void loop() {
  // Read the current elapsed time. millis() does not pause the program.
  const unsigned long currentTime = millis();

  // Task 1: Read the sensor and update the LED every 500 ms.
  if (currentTime - previousSensorTime >= SENSOR_INTERVAL) {
    previousSensorTime = currentTime;

    sensorValue = analogRead(LDR_PIN);

    // Initial threshold: adjust after observing your simulator readings.
    // This condition turns the LED on when the analog reading is below 2000.
    ledState = (sensorValue < 2000);
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }

  // Task 2: Report the latest sensor value and LED state every 2000 ms.
  if (currentTime - previousSerialTime >= SERIAL_INTERVAL) {
    previousSerialTime = currentTime;

    Serial.print("LDR value: ");
    Serial.print(sensorValue);
    Serial.print(" | LED: ");
    Serial.println(ledState ? "ON" : "OFF");
  }

  // Intentionally no delay(): loop() remains free to run other code.
}
