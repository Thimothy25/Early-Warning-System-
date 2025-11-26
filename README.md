# 🌊 Tsunami Early Warning System (TEWS) based on ESP32

![Platform](https://img.shields.io/badge/Platform-ESP32-blue) ![IoT](https://img.shields.io/badge/IoT-Blynk%20%7C%20ThingSpeak-green) ![Language](https://img.shields.io/badge/Language-C%2B%2B%20%2F%20Arduino-orange) ![License](https://img.shields.io/badge/License-Academic-grey)

## 📖 Deskripsi Proyek (Overview)

Repositori ini berisi *source code* firmware untuk **Sistem Peringatan Dini Tsunami** berbasis *Internet of Things* (IoT). Proyek ini dikembangkan sebagai bagian dari **Skripsi/Tugas Akhir**.

Sistem ini dirancang untuk mendeteksi potensi bahaya berdasarkan anomali suara (akustik) lingkungan dan memonitor status daya sistem secara *real-time*. Dilengkapi dengan fitur **konektivitas ganda (WiFi Failover)** untuk memastikan pengiriman data tetap berjalan meskipun satu jaringan terputus.

### 🎯 Tujuan Utama
1.  **Deteksi Dini:** Menggunakan sensor suara untuk mendeteksi level kebisingan (dB) yang tidak wajar (indikasi gemuruh gelombang).
2.  **Power Management:** Memonitor tegangan Baterai dan Sumber DC Utama.
3.  **Data Logging:** Mencatat data historis ke **ThingSpeak**.
4.  **Remote Monitoring:** Kontrol dan notifikasi via **Blynk IoT**.

## 🛠️ Arsitektur Perangkat Keras (Hardware)

Sistem ini menggunakan mikrokontroler **ESP32** sebagai otak pemrosesan utama.

| Komponen | Tipe/Model | Fungsi | Pin ESP32 |
| :--- | :--- | :--- | :--- |
| **Microcontroller** | ESP32 DevKit V1 | Pusat kontrol & WiFi | - |
| **Sound Sensor** | MAX4466 | Mendeteksi level suara (dB) | GPIO 34 (ADC) |
| **Voltage Sensor 1** | Voltage Divider | Monitor Tegangan Baterai | GPIO 35 (ADC) |
| **Voltage Sensor 2** | Voltage Divider | Monitor Tegangan DC | GPIO 32 (ADC) |
| **Actuator** | Relay Module | Sirine / Alarm Peringatan | GPIO 23 |

## ✨ Fitur Unggulan (Key Features)

* **📡 WiFi Redundancy (Failover):** Sistem otomatis beralih ke SSID cadangan (*Backup*) jika koneksi utama terputus.
* **🔊 Acoustic Trigger:** Sirine otomatis menyala (Relay ON) jika intensitas suara melebihi **80 dB**.
* **🔋 Smart Power Monitoring:** Notifikasi otomatis ke HP jika tegangan baterai *drop* di bawah 12.0V.
* **☁️ Cloud Integration:**
    * **Blynk:** Dashboard real-time, grafik tegangan, dan tombol manual sirine.
    * **ThingSpeak:** Penyimpanan log data jangka panjang (Time-series data).
* **⚠️ Push Notifications:** Mengirim peringatan saat bahaya terdeteksi, baterai lemah, atau perpindahan jaringan WiFi.

## 📊 Dashboard & Visualisasi

Sistem terhubung ke Blynk dengan Virtual Pin berikut:

* **V0:** Kontrol Relay (Manual Switch)
* **V1:** Grafik Tegangan DC
* **V2:** Grafik Tegangan Baterai
* **V3:** Grafik Level Suara (dB)
* **V4:** Indikator LED Bahaya (High dB)
* **V5:** Kekuatan Sinyal WiFi
* **V6:** Status Koneksi (Online/Offline)
* **V8:** SuperChart Data Feed
* **V9:** Label Status Baterai (Normal/Low/Full)

## 🚀 Instalasi & Konfigurasi

### 1. Persiapan Library
Pastikan library berikut terinstall di Arduino IDE:
* `Blynk` (by Volodymyr Shymanskyy)
* `WiFi` (Built-in ESP32)
* `HTTPClient` (Built-in ESP32)
* `NTPClient` (by Fabrice Weinberg)

### 2. Konfigurasi Kredensial
Buka file `.ino` dan sesuaikan bagian berikut dengan kredensial Anda:

```cpp
// Konfigurasi Blynk
#define BLYNK_TEMPLATE_ID "TMPL6XXXXXX"
#define BLYNK_TEMPLATE_NAME "ESP32 Tsunami Early Warning System"
#define BLYNK_AUTH_TOKEN "Masukan_Token_Blynk_Disini"

// Konfigurasi WiFi (Utama & Backup)
char ssid1[] = "NamaWiFiUtama";
char pass1[] = "PasswordUtama";
char ssid2[] = "NamaWiFiBackup";
char pass2[] = "PasswordBackup";

// Konfigurasi ThingSpeak
String writeAPIKey = "API_KEY_THINGSPEAK_ANDA";
