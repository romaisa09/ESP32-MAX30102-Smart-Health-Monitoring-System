#include <Wire.h>
#include "MAX30105.h"

MAX30105 particleSensor;

const byte RATE_SIZE = 4; // Heart rate averaging window
byte rates[RATE_SIZE]; // Stores last 4 heart beats
byte rateSpot = 0;
long lastBeat = 0; // Time of last beat
float beatsPerMinute;
int beatAvg;

void setup() {
  Serial.begin(115200);
  Serial.println("Initializing...");
  
  if (!particleSensor.begin()) {
    Serial.println("MAX30102 sensor not found. Check connections!");
    while (1);
  }
  
  Serial.println("Sensor initialized.");
  particleSensor.setup();
}

void loop() {
  long irValue = particleSensor.getIR();

  if (irValue < 50000) {
    Serial.println("Finger NOT detected! Place your finger properly.");
  } else {
    if (checkForBeat(irValue) == true) {  // Detect heartbeat
      long delta = millis() - lastBeat;  // Time between beats
      lastBeat = millis();

      beatsPerMinute = 60 / (delta / 1000.0); // Convert to BPM

      if (beatsPerMinute < 255 && beatsPerMinute > 20) { // Valid range check
        rates[rateSpot++] = (byte)beatsPerMinute;
        rateSpot %= RATE_SIZE;

        beatAvg = 0;
        for (byte x = 0; x < RATE_SIZE; x++) {
          beatAvg += rates[x];
        }
        beatAvg /= RATE_SIZE;
      }
    }

    Serial.print("Heart Rate (BPM): ");
    Serial.println(beatAvg);
  }

  delay(1000);
}

// Function to detect heartbeat
bool checkForBeat(long irValue) {
  static long lastIR = 0;
  static bool pulseDetected = false;

  if (irValue > lastIR + 2000) {  // Simple peak detection
    pulseDetected = true;
  } else {
    pulseDetected = false;
  }

  lastIR = irValue;
  return pulseDetected;
}
