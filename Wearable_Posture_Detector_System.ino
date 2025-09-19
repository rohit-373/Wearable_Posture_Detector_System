#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

const int flexPin = A0;
const int vibPin = D1;
const float upperVal = 3.0;
const float lowerVal = -3.0;
const float flexThreshold = 1800;

void setup() {
  Serial.begin(9600);
  pinMode(vibPin, OUTPUT);
  pinMode(flexPin, INPUT);
  if (!accel.begin()) {
    Serial.println("Accelerometer not found");
    while (1)
      ;
  }
  accel.setRange(ADXL345_RANGE_16_G);
}

void loop() {
  sensors_event_t event;
  accel.getEvent(&event);

  float accZ = event.acceleration.z;  // Read Z-axis acceleration
  Serial.print("AccZ Value: ");
  Serial.println(accZ);

  // Check if the posture is bent (flex sensor value > 2700)
  int flexValue = analogRead(flexPin);
  Serial.print(" Flex Value: ");
  Serial.println(flexValue);

  if (!((accZ <= upperVal && accZ >= lowerVal) && flexValue <= flexThreshold)) {  // If posture is bent
    unsigned long startTime = millis();
    bool stayedInPosition = true;

    // Monitor the accelerometer for 3 seconds
    while (millis() - startTime < 3000) {
      accel.getEvent(&event);
      accZ = event.acceleration.z;
      flexValue = analogRead(flexPin);
      // If the user moves out of the bent position, break the loop
      if ((accZ <= upperVal && accZ >= lowerVal) && flexValue <= flexThreshold) {
        stayedInPosition = false;
        break;
      }
    }

    // If the user stayed in the bent position for 3 seconds, start vibrating
    if (stayedInPosition) {
      Serial.println("Posture bent for 3 seconds. Vibrating motor ON.");
      digitalWrite(vibPin, HIGH);  // Turn on vibrational motor
      while (true) {               // Continuously vibrate as long as posture is bent
        flexValue = analogRead(flexPin);
        accel.getEvent(&event);
        accZ = event.acceleration.z;
        if ((accZ <= upperVal && accZ >= lowerVal) && flexValue <= flexThreshold) {  // If posture is no longer bent
          digitalWrite(vibPin, LOW);                                // Turn off vibrational motor
          Serial.println("Posture corrected. Vibrating motor OFF.");
          break;
        }
        delay(100);  // Small delay to avoid excessive loop iterations
      }
    } else {
      digitalWrite(vibPin, LOW);  // Turn off vibrational motor if posture is corrected
      Serial.println("Posture corrected within 3 seconds. No vibration.");
    }
  } else {
    digitalWrite(vibPin, LOW);  // Ensure motor is off if posture is not bent
    // Serial.println("Posture not bent. No vibration.");
  }

  delay(100);  // Small delay to avoid excessive loop iterations
}