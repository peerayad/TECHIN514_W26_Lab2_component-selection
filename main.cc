#include <Arduino.h>

// ---------- Configuration ----------
const int ADC_PIN = A0;
const float ADC_REF_VOLTAGE = 3.3;
const int ADC_RESOLUTION = 4095;   // 12-bit ADC
const int NUM_SAMPLES = 10;        // for averaging
const unsigned long READ_INTERVAL = 1000; // ms

unsigned long lastReadTime = 0;

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  while (!Serial); // wait for Serial Monitor (optional)

  Serial.println("ADC Voltage Monitor Started");
}

// ---------- Helper Function ----------
float readVoltage() {
  long sum = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    sum += analogRead(ADC_PIN);
    delay(2); // small delay for ADC stability
  }

  float averageRaw = sum / (float)NUM_SAMPLES;
  return (averageRaw * ADC_REF_VOLTAGE) / ADC_RESOLUTION;
}

// ---------- Loop ----------
void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastReadTime >= READ_INTERVAL) {
    lastReadTime = currentTime;

    int raw = analogRead(ADC_PIN);
    float voltage = readVoltage();

    Serial.print("ADC Raw: ");
    Serial.print(raw);
    Serial.print(" | Voltage: ");
    Serial.print(voltage, 3); // 3 decimal places
    Serial.println(" V");
  }
}
