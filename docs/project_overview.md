# Project Documentation: Smart Health Monitoring System

## 1. IEEE-Style Project Description

**Title:** Smart Health Monitoring System with Cloud Analytics, AI Risk Prediction, and Real-Time Alerting

**Abstract:**
Modern healthcare systems are increasingly shifting towards remote monitoring to alleviate the burden on hospital infrastructure and provide continuous care for chronic patients. This project proposes an integrated IoT-based health monitoring framework that leverages multi-sensor data fusion, cloud analytics, and artificial intelligence for proactive health management. The system utilizes an Arduino-based edge layer to capture vital physiological parameters including Heart Rate (BPM), Body Temperature, and Motion Activity (via MPU6050 and Flex sensors). Data is transmitted via a NodeMCU ESP8266 gateway to the ThingSpeak cloud platform. A centralized Streamlit-based web dashboard performs real-time data processing, utilizing Z-score anomaly detection and trend slope analysis to identify physiological irregularities. An AI-driven risk classification engine categorizes the patient's state into Normal, Warning, or Critical levels, triggering automated SMS alerts via the Twilio API in the event of emergencies. The proposed system provides a scalable, low-cost, and high-fidelity solution for real-time health surveillance.

**Keywords:** IoT, Cloud Computing, AI Risk Prediction, Healthcare Monitoring, Streamlit, ThingSpeak, Remote Patient Monitoring.

---

## 2. System Architecture (Viva Preparation)

### A. Edge Layer (Data Acquisition)
- **Arduino Uno/Mega:** Acts as the primary microcontroller for interfacing with analog and digital sensors.
- **Sensors:**
    - **DHT11:** Monitors ambient temperature and humidity around the patient.
    - **Pulse Sensor:** Measures heart rate in Beats Per Minute (BPM).
    - **MPU6050 (6-axis Accelerometer/Gyro):** Detects fall events or sudden movements.
    - **Flex Sensors:** Monitors finger/limb mobility for rehabilitation tracking.
    - **DS3231 RTC:** Ensures precise time-stamping of medical logs even during power failures.
    - **I2C LCD:** Provides local visual feedback of vital signs.

### B. Communication Layer (Data Gateway)
- **NodeMCU ESP8266:** Serves as the WiFi bridge. It receives processed sensor data from the Arduino via UART Serial Communication.
- **HTTP Protocol:** Sends JSON-formatted data to the ThingSpeak REST API.

### C. Cloud Layer (Data Storage & Management)
- **ThingSpeak:** An IoT analytics platform that hosts the incoming data streams in "Channels". It provides historical data buffering and initial visualization.

### D. Analytics & AI Layer (Processing Engine)
- **Streamlit Web Server:** A Python-based framework that fetches data from the cloud.
- **Signal Processing:**
    - **Moving Averages:** Used to smooth noisy sensor data (especially heart rate).
    - **Z-Score Anomaly Detection:** Statistically identifies outliers that deviate from the patient's baseline.
    - **Trend Analysis:** Calculates the slope of physiological parameters over time to predict potential health deterioration.
- **AI Risk Classifier:** A rule-based engine that evaluates the fusion of all sensors to determine a global health status.

### E. Alerting Layer (Response Mechanism)
- **Twilio API:** Triggers high-priority SMS alerts to registered caregivers or medical emergency contacts when a 'Critical' state is detected.
- **Spam Control:** A timestamp-based logic prevents redundant alerts for the same event.
