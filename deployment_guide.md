# Deployment & Setup Guide

## 1. Hardware Setup
1. Upload `VoceHealthMonitor_Arduino.ino` to your Arduino.
2. Upload `VoceHealthMonitor_ESP8266.ino` to your NodeMCU ESP8266.
    - Update the SSID, Password, and ThingSpeak Write Key in the code.
3. Connect Arduino TX -> ESP8266 RX (Use a voltage divider if necessary as ESP8266 is 3.3V).
4. Power up the sensors and verify data on the Arduino Serial Monitor.

## 2. ThingSpeak Setup
1. Create a Channel with **8 fields**:
    - Field 1: BPM
    - Field 2: Room_Temperature (Labeled as Room Temp)
    - Field 3: Humidity
    - Field 4: Gesture_Code (Values 1-6)
    - Field 5: Accel_X
    - Field 6: Accel_Y
    - Field 7: Accel_Z
    - Field 8: Gyro_Magnitude
2. Note your **Channel ID** and **Read API Key**.

## 2.1 Hand Gesture Mapping
The system decodes Field 4 into these clinical commands:
- **1**: EMERGENCY ALERT
- **2**: I am OK
- **3**: Need Water
- **4**: Need Food
- **5**: Call Doctor
- **6**: Take Medicine

## 3. Local Dashboard Setup
1. Install Python 3.9+
2. Navigate to `web_app/` folder.
3. Install dependencies:
   ```bash
   pip install -r requirements.txt
   ```
4. Create `.streamlit/secrets.toml` and fill in your credentials.
5. Run the app:
   ```bash
   streamlit run app.py
   ```

## 4. Streamlit Cloud Deployment
1. Push the `web_app/` directory to a GitHub Repository.
2. Go to [Streamlit Cloud](https://share.streamlit.io/).
3. Connect your Repo and branch.
4. **Crucial:** In the deployment settings, go to "Secrets" and paste the contents of your `secrets.toml`.
5. Deploy!

## 5. Future Enhancements
- **Deep Learning:** Replace rule-based logic with a Random Forest or LSTM model trained on the health dataset.
- **Database Integration:** Move from ThingSpeak to a dedicated PostgreSQL or MongoDB instance for faster queries.
- **Mobile App:** Use Flutter to build a dedicated mobile interface consuming the same API.
- **Multi-Patient Support:** Implement a login system to track multiple patients simultaneously.
