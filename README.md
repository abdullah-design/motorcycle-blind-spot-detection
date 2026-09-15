# Design and Analysis of a Blind Spot Detection System for Motorcycles

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Arduino-orange.svg)
![Language](https://img.shields.io/badge/Language-C%2B%2B-green.svg)

---

## 📌 Overview

Motorcycles are inherently subject to blind spots that rear-view mirrors cannot cover, contributing significantly to lane-change accidents. This project presents an affordable, real-time **Blind Spot Detection (BSD) System** for motorcycles using an **Arduino Uno**, **Ultrasonic Sensors**, and **Audible/Visual Alerts** (buzzers and LEDs) to notify riders of approaching vehicles in critical zones.

---

## 🎯 Key Objectives

1. Identify and map the precise blind spot zone dimensions around standard motorcycles.
2. Develop an embedded hardware-software system using Arduino to detect objects within detected ranges.
3. Integrate dual-side sensors for complete left and right blind spot coverage.
4. Test and validate system functionality under real laboratory and field environments.

---

## 🔄 Project Workflow

The development follows a structured methodology from initial blind spot calculation to final field testing:

<img width="462" height="501" alt="نن" src="https://github.com/user-attachments/assets/07e451b1-fe23-4be7-8bb1-fc8099a0d4be" />

1. **Determine Blind Spot Zone:** Mathematical and experimental layout of blind angles.
2. **Design Data Analysis Program:** Algorithm development for distance measurement and filtering.
3. **Hardware Preparation:** Assembly of microcontrollers, sensors, indicators, and power distribution.
4. **Integration:** Linking software logic with physical hardware modules.
5. **Testing & Optimization:** Functional testing with iterative refinement until compliance.

---

## 🔌 Circuit & Hardware Architecture

The system utilizes dual HC-SR04 ultrasonic sensors mounted on both sides of the motorcycle tail, wired to an Arduino Uno microcontroller with separate buzzers and a visual indicator LED.

<img width="1173" height="1288" alt="يييي" src="https://github.com/user-attachments/assets/ade3e73f-78f4-470a-aa5c-c0bb747926e6" />

### Hardware Components
* **Microcontroller:** Arduino Uno R3
* **Distance Sensors:** 2× HC-SR04 Ultrasonic Sensors (Left & Right)
* **Audio Alerts:** 2× Piezo Buzzers
* **Visual Alert:** LED Light Indicator
* **Power & Interconnects:** Breadboard, Jumper Wires, Resistors, 9V DC Power Supply

---

## 🛵 Prototype & Scale Modeling

Prior to full-scale testing, a functional scale model prototype was constructed to verify circuit operations, sensor range limits, and alarm logic triggering.

<img width="1268" height="1515" alt="ففففف" src="https://github.com/user-attachments/assets/864b0bf7-dedc-47ab-a73d-470e1b7b5748" />

---

## 🧪 Experimental Testing & Setup

Field testing was conducted in a controlled laboratory environment using real motorcycles placed on a grid-mapped surface to evaluate sensor coverage accuracy and real-time response times.

<img width="1238" height="666" alt="يي" src="https://github.com/user-attachments/assets/9a187c79-65d9-4346-bc0a-55f89f6caf20" />
---

## 💻 Code Structure

The main control script is written in C++ for the Arduino environment. It measures pulse durations from both sensors and dynamically triggers audio-visual feedback based on proximity thresholds.

```cpp
// Sample Logic Overview
void loop() {
  calculateDistance(echoPin1, trigPin1, buzzerPin1); // Left Blind Spot
  calculateDistance(echoPin2, trigPin2, buzzerPin2); // Right Blind Spot
}
