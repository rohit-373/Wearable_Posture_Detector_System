# Wearable Posture Detector System

### Objective

This project's objective is to create a wearable device that helps a user maintain good posture. By combining data from an accelerometer and a flex sensor, the device can accurately detect when a person's back or neck is in a bent position. The system provides a vibrating alert if the poor posture is held for an extended period, encouraging the user to adjust their position.

### How It Works

1. **Calibration & Threshold Tuning:** Before regular use, the system can be calibrated to the user’s natural upright posture. This sets a personalized baseline for both the flex sensor and the accelerometer values. Instead of relying on fixed thresholds, the device can dynamically adjust sensitivity based on the user’s normal posture, body type, and wearing position — reducing false positives and making feedback more accurate.
2. **Sensor Input:** The device uses two main sensors:

   * **Flex Sensor:** A flex sensor is typically worn on the user's back or a joint. It measures the degree of bending. A high value indicates a bent posture.

   * **Accelerometer (ADXL345):** This sensor measures acceleration along the Z-axis. The code uses the Z-axis acceleration to determine the device's orientation. A value outside of a defined range (`-3.0` to `3.0`) suggests a change from a neutral, upright position.

3. **Posture Detection:** The code checks for a "bent" posture when the Z-axis acceleration is outside the defined range **or** the flex sensor value is above a set threshold (`flexThreshold`).

4. **Timed Monitoring:** If a bent posture is detected, the program monitors the user for three seconds.

   * If the posture is corrected within this timeframe, no action is taken.

   * If the user remains in the bent position for the full three seconds, the vibrational motor is activated.

5. **Vibrational Feedback:** The vibration motor turns on and continues to run. It only stops when the sensors detect that the user has returned to a good posture, providing immediate and persistent feedback.

### Circuit Diagram

A circuit diagram illustrating the component connections is provided in the `Wearable_Posture_Detector_System.jpg` file.

![Wearable_Posture_Detector_System.jpg](Wearable_Posture_Detector_System.jpg)

### Contributors

* [Rohit E](https://github.com/rohit-373)
* [Pranesh Umasankar](https://github.com/pranesh-u)
* [Hamsavardhan O M](https://github.com/Hamsavardhan-om)
