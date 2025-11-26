# 🌊 Tsunami Early Warning System (TEWS) - IoT Project

![Platform](https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif&logoColor=white) ![IoT](https://img.shields.io/badge/IoT-Blynk_%7C_ThingSpeak-2E8B57?style=for-the-badge) ![Language](https://img.shields.io/badge/Language-C%2B%2B_(Arduino)-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white) ![Status](https://img.shields.io/badge/Status-Undergraduate_Thesis-red?style=for-the-badge)

## 📖 Overview

Welcome to the repository for my **Undergraduate Thesis (Skripsi)** project.

This system is a prototype of a **Tsunami Early Warning System (TEWS)** based on the **ESP32** microcontroller. It is designed to detect potential hazards through acoustic anomalies (sound levels) and monitor the device's power reliability in real-time.

The system features a robust **Dual-WiFi Failover** mechanism, ensuring that data logging to **ThingSpeak** and alerts to **Blynk** continue even if the primary network fails.

## ⚙️ Key Features

* **📡 Dual-Network Redundancy:** Automatically switches between Primary and Backup WiFi SSIDs to maintain connectivity.
* **🔊 Acoustic Trigger:** Detects high-decibel anomalies (>80dB) using the MAX4466 sensor to trigger early warnings.
* **🔋 Power Monitoring:** Real-time voltage tracking for both the Main DC Source and Backup Battery.
* **☁️ Cloud Integration:**
    * **Blynk IoT:** For real-time dashboard monitoring and manual control.
    * **ThingSpeak:** For long-term data logging and analysis.

## 🛠️ Hardware Specifications

The system is built using the following components:

| Component | Model | Function |
| :--- | :--- | :--- |
| **Microcontroller** | ESP32 DevKit V1 | Main Processing Unit & WiFi |
| **Sound Sensor** | MAX4466 | Acoustic/Noise Level Detection |
| **Voltage Sensor** | Resistor Divider | Battery & DC Source Monitoring |
| **Actuator** | 5V Relay Module | Siren/Alarm Trigger |

## 🔌 Pin Configuration (Wiring)

Mapping of ESP32 GPIO pins to the hardware components:

| Component | ESP32 Pin | Mode |
| :--- | :--- | :--- |
| **Relay (Siren)** | `GPIO 23` | OUTPUT |
| **Sound Sensor (Mic)** | `GPIO 34` | ANALOG INPUT (ADC) |
| **Battery Voltage** | `GPIO 35` | ANALOG INPUT (ADC) |
| **DC Source Voltage** | `GPIO 32` | ANALOG INPUT (ADC) |

## 🚀 Getting Started

To flash this firmware to your ESP32:

1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/Thimothy25/Tsunami-EWS-Project.git](https://github.com/Thimothy25/Tsunami-EWS-Project.git)
    cd Tsunami-EWS-Project
    ```

2.  **Install Libraries (Arduino IDE):**
    Ensure you have the following libraries installed via Library Manager:
    * `Blynk` by Volodymyr Shymanskyy
    * `NTPClient` by Fabrice Weinberg
    * `ESP32` Board Definition

3.  **Configure Credentials:**
    Open the `.ino` file and update the following lines with your details:

    ```cpp
    // WiFi Credentials
    char ssid1[] = "Your_Primary_WiFi";
    char ssid2[] = "Your_Backup_WiFi";

    // IoT Tokens
    #define BLYNK_AUTH_TOKEN "Your_Blynk_Token"
    String writeAPIKey = "Your_ThingSpeak_API_Key";
    ```

4.  **Upload:**
    Connect your ESP32 via USB and click **Upload**.

## 📊 Dashboard Preview

<img width="440" height="978" alt="image" src="https://github.com/user-attachments/assets/58492a1f-33ab-403a-becd-9b6dbafcfc07" />


## 📄 License & Academic Note

This project was developed as a final year project (Skripsi).
Feel free to use it for educational purposes or reference.
