# Motorcycle Blind Spot Detection System 🏍️📡

An embedded real-time alert system designed to detect vehicles in motorcycle blind spots using ultrasonic sensors and Arduino. This project accompanies the research paper on motorcycle blind spot zone determination.

---

## 📌 Features
- **Proximity Detection:** Continuously monitors blind spot zones within a 1-meter range.
- **Dynamic Proximity Alert:** Audio-visual warning frequency increases as the object gets closer to the vehicle (`delay(distance * 10)`).
- **Dual Channel Monitoring:** Independent left and right blind spot coverage using dedicated ultrasonic sensors.

---

## 🛠️ Hardware Requirements
- **Microcontroller:** Arduino Uno (ATmega328P)
- **Sensors:** 2x HC-SR04 Ultrasonic Sensors
- **Output Devices:** 2x Buzzers, 1x LED Indicator
- Breadboard & Jumper Wires

---

## 🧮 Distance Calculation Formula
The system calculates distance based on the speed of sound ($340\text{ m/s}$ or $29.1\,\mu\text{s/cm}$):

$$\text{Distance (cm)} = \frac{\text{Duration (µs)}}{2 \times 29.1}$$

---

## 📂 Project Structure
```text
├── src/
│   └── blind_spot_detector.ino   # Arduino Source Code
└── README.md                     # Project Documentation
