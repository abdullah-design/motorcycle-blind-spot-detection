# Design and Analysis of a Blind Spot Detection System for Motorcycles

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Arduino-orange.svg)
![Language](https://img.shields.io/badge/Language-C%2B%2B-green.svg)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen.svg)

A Bachelor of Mechanical Engineering thesis project (Universiti Malaysia Perlis, 2019): an affordable, real-time blind-spot detection system for motorcycles, built on an Arduino Uno with dual ultrasonic sensors and audio/visual alerts.

📄 **Published research:** Hashim, M.S.M., Al Hamati, A.A., et al. (2019). *"Determination of Blind Spot Zone for Motorcycles."* IOP Conference Series: Materials Science and Engineering, 670, 012075.

The paper reports the blind-spot zone study from this thesis, published with the supervisor's research group (author is second author). The Arduino prototype and the code in this repository are the author's thesis work.

---

## Table of Contents

- [Overview](#-overview)
- [Key Objectives](#-key-objectives)
- [Project Workflow](#-project-workflow)
- [Circuit & Hardware Architecture](#-circuit--hardware-architecture)
- [Prototype & Scale Modeling](#-prototype--scale-modeling)
- [Experimental Testing & Results](#-experimental-testing--results)
- [Code](#-code)
- [Getting Started](#-getting-started)
- [Repository Structure](#-repository-structure)
- [Future Work](#-future-work)
- [Author](#-author)
- [License](#-license)

---

## 📌 Overview

Motorcycles are inherently subject to blind spots that rear-view mirrors cannot cover, contributing significantly to lane-change accidents. This project presents an affordable, real-time **Blind Spot Detection (BSD) System** for motorcycles using an **Arduino Uno**, **ultrasonic sensors**, and **audible/visual alerts** (buzzers and LEDs) to notify riders of approaching vehicles in critical zones.

---

## 🎯 Key Objectives

1. Identify and map the precise blind spot zone dimensions around standard motorcycles.
2. Develop an embedded hardware-software system using Arduino to detect objects within the mapped ranges.
3. Integrate dual-side sensors for complete left and right blind spot coverage.
4. Test and validate system functionality under laboratory conditions: a grid-based blind-spot study with real motorcycles, and bench testing of the detection system on a scale-model motorcycle.

---

## 🔄 Project Workflow

The development follows a structured methodology from initial blind spot calculation to final prototype testing:

<img width="462" height="501" alt="Project workflow flowchart: determine blind spot zone, design the data analysis program, prepare hardware, integrate, test, and iterate until functionality requirements are satisfied" src="https://github.com/user-attachments/assets/07e451b1-fe23-4be7-8bb1-fc8099a0d4be" />

1. **Determine Blind Spot Zone:** Mathematical and experimental layout of blind angles.
2. **Design Data Analysis Program:** Algorithm development for distance measurement and filtering.
3. **Hardware Preparation:** Assembly of microcontrollers, sensors, indicators, and power distribution.
4. **Integration:** Linking software logic with physical hardware modules.
5. **Testing & Optimization:** Functional testing with iterative refinement until compliance.

---

## 🔌 Circuit & Hardware Architecture

The system utilizes dual HC-SR04 ultrasonic sensors mounted on both sides of the motorcycle tail, wired to an Arduino Uno microcontroller with separate buzzers and a visual indicator LED.

<img width="1173" height="1288" alt="Circuit diagram simulated in Fritzing: Arduino Uno wired to two HC-SR04 ultrasonic sensors, two buzzers, and an indicator LED" src="https://github.com/user-attachments/assets/ade3e73f-78f4-470a-aa5c-c0bb747926e6" />

### Hardware Components

| Component | Role |
|---|---|
| Arduino Uno R3 | Microcontroller |
| 2× HC-SR04 Ultrasonic Sensors | Left & right distance sensing |
| 2× Piezo Buzzers | Audible alert |
| 1× LED | Visual alert |
| Breadboard, jumper wires, resistors | Interconnects |
| 9V DC power supply | Power |

---

## 🛵 Prototype & Scale Modeling

The detection system was built and tested on a scale-model (toy) motorcycle to verify circuit operation, sensor range limits, and alarm logic. The thesis report documents testing on this scale model; testing on a full-size motorcycle on the road is listed under [Future Work](#-future-work).

<img width="1268" height="1515" alt="Scale model prototype of a motorcycle with ultrasonic sensors and electronics mounted for bench testing" src="https://github.com/user-attachments/assets/864b0bf7-dedc-47ab-a73d-470e1b7b5748" />

---

## 🧪 Experimental Testing & Results

**Blind-spot zone study.** Conducted in a controlled laboratory environment using three real motorcycles (110 cc, 115 cc and 200 cc) placed on a grid-mapped surface (500 × 500 mm cells, 36 cells per side). Eight volunteer riders between 172 cm and 189 cm sat on the motorcycles, and each grid cell was recorded as visible or not through the side mirror. The figure below shows an example with three riders (186 cm, 176 cm, 189 cm).

<img width="1238" height="666" alt="Blind-spot zone mapping results on a grid-mapped surface, green squares marking the visible area and red squares marking the blind area, for three riders of different heights" src="https://github.com/user-attachments/assets/9a187c79-65d9-4346-bc0a-55f89f6caf20" />

**Key findings:**

- Averaged over all rider/motorcycle test configurations in the thesis report (Table 3.1), the blind spot measured **2.441 m²** and **45.3°** on both the left and right sides, so the zone is symmetric.
- Rider height and posture matter: on the 110 cc and 115 cc motorcycles the blind-spot area generally grows with rider height, while on the 200 cc motorcycle riders lean forward, which reduces it (a few outlier values appear in the data).
- The detection prototype was tested in the lab on a scale-model motorcycle, and it triggered the buzzer and LED when an object entered the mapped zone.
- Both research objectives, building the detection system and the accompanying warning system, were achieved at prototype level.

---

## 💻 Code

The main control script (`blind_spot_detector.ino`) is written in C++ for the Arduino environment. It measures pulse durations from both ultrasonic sensors and dynamically triggers audio-visual feedback based on proximity thresholds.

```cpp
void loop() {
  calculateDistance(echoPin1, trigPin1, buzzerPin1); // Left blind spot
  calculateDistance(echoPin2, trigPin2, buzzerPin2); // Right blind spot
}

void calculateDistance(int echo, int trigger, int buzzer) {
  long duration, distance;

  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);

  duration = pulseIn(echo, HIGH);
  distance = (duration / 2) / 29.1; // Distance in cm

  if (distance >= 100 || distance <= 0) {
    Serial.println("Out of range");
  } else {
    tone(buzzer, 2000, 25);
    digitalWrite(led, HIGH);
    delay(100);
    digitalWrite(led, LOW);
    delay(100);
    delay(distance * 10);
  }
}
```

An object closer than 100 cm triggers the alert; readings at or beyond 100 cm are ignored as out of range. The HC-SR04 itself can sense out to about 2 m, so 100 cm is a chosen alert threshold rather than the sensor limit.

The full source is in [`blind_spot_detector.ino`](blind_spot_detector.ino).

---

## 🚀 Getting Started

1. Wire the hardware as shown in the [circuit diagram](#-circuit--hardware-architecture):

   | Arduino Pin | Connects to |
   |---|---|
   | 13 / 12 | Left HC-SR04 (Trig / Echo) |
   | 11 / 10 | Right HC-SR04 (Trig / Echo) |
   | 6 | Left buzzer |
   | 7 | Right buzzer |
   | 8 | Indicator LED |

2. Open [`blind_spot_detector.ino`](blind_spot_detector.ino) in the [Arduino IDE](https://www.arduino.cc/en/software).
3. Select **Arduino Uno** as the board and the correct serial port.
4. Upload the sketch. Open the Serial Monitor (9600 baud) to see live distance readings.

---

## 📁 Repository Structure

```
.
├── blind_spot_detector.ino          # Arduino source code
├── Blind-Spot-Detection-Full-Report.pdf   # Full thesis report
├── LICENSE                          # MIT license
└── README.md
```

---

## 🔭 Future Work

- Test the detection system on a full-size motorcycle on the road.
- Extend testing to more motorcycle types and sizes.
- Study the effect of rider posture and mirror size on blind-spot coverage.
- Explore native Arduino alarm/notification pipelines for a production-ready version.

---

## 👤 Author

**Abdullah Al Hamati** — B.Eng Mechanical Engineering, Universiti Malaysia Perlis
[GitHub](https://github.com/abdullah-design) · [LinkedIn](https://linkedin.com/in/abdullah-al-hamati-62a434232)

---

## 📄 License

This project is licensed under the [MIT License](LICENSE).
