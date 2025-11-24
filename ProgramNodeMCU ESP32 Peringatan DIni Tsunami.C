#define BLYNK_TEMPLATE_ID "TMPL6XXXXXX"
#define BLYNK_TEMPLATE_NAME "ESP32 Tsunami Early Warning System"
#define BLYNK_AUTH_TOKEN "YourAuthTokenHere"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Arduino.h>

// Tambahan untuk ThingSpeak dan Multi WiFi
#include <HTTPClient.h>
#include <WiFiUdp.h>
#include <NTPClient.h>

// ==================== WiFi ====================
char ssid1[] = "NameSSID";
char pass1[] = "Pass";

char ssid2[] = "SSIDBackup";        
char pass2[] = "PassBackup";

// ==================== Relay ====================
#define RELAY_PIN 23
int statusRelay = 0;

// ==================== Sensor Tegangan ====================
#define SENSOR_PIN_1 35   // Tegangan Baterai
#define SENSOR_PIN_2 32   // Tegangan DC
 
int sensor_raw_1;
float sensor_value_1;
float tegangan_1;

int sensor_raw_2;
float sensor_value_2;
float tegangan_2;

float R1 = 30100.0;
float R2 = 7500.0;

float calibration_factor_1 = 1.082;
float calibration_factor_2 = 1.077;

// ==================== Sensor Suara (MAX4466) ====================
const int MIC_PIN = 34;
const unsigned int SAMPLE_WINDOW = 200; 
float dB = 0.0f; 

// ==================== Timer Blynk ====================
BlynkTimer timer;

// ==================== Variabel Dropdown ====================
int menuChoice = 0;

// ==================== Notifikasi control flags & last SSID ====================
bool notifBatteryLowSent = false;
String lastConnectedSSID = "";

// ==================== Kontrol Relay Manual dari Blynk ====================
BLYNK_WRITE(V0) {
  int relayState = param.asInt();
  digitalWrite(RELAY_PIN, relayState);

  statusRelay = relayState;

  if (relayState == 1) {
    Serial.println("Relay ON (manual dari Blynk)");
  } else {
    Serial.println("Relay OFF (manual dari Blynk)");
  }

  Blynk.virtualWrite(V8, relayState);

  // === NOTIFIKASI SELALU MUNCUL SAAT ON/OFF ===
  if (Blynk.connected()) {
    if (relayState == 1) {
      Blynk.logEvent("sirine_on", "📢 Sirine dinyalakan!");
    } else {
      Blynk.logEvent("sirine_off", "🔇 Sirine dimatikan!");
    }
  }
}

// ==================== Dropdown Menu ====================
BLYNK_WRITE(V7) {
  menuChoice = param.asInt();
  Serial.print("Dropdown dipilih: ");
  Serial.println(menuChoice);
}

// ------------------------------------
// 🔋 Fungsi Membaca Tegangan
// ------------------------------------
void bacaSensorTegangan() {
  // Sensor 1 (Baterai)
  sensor_raw_1 = analogRead(SENSOR_PIN_1);
  sensor_value_1 = sensor_raw_1 * (3.3 / 4096.0);
  tegangan_1 = (sensor_value_1 / (R2 / (R1 + R2))) * calibration_factor_1;

  Serial.print("Tegangan DC: ");
  Serial.println(tegangan_1);
  Blynk.virtualWrite(V1, tegangan_1);

  // Status Baterai
  String statusBat = "Normal";
  if (tegangan_1 >= 12.5) statusBat = "Full";
  else if (tegangan_1 >= 12.0) statusBat = "Normal";
  else statusBat = "Low";

  Blynk.virtualWrite(V9, statusBat);
  Serial.print("Status Baterai: ");
  Serial.println(statusBat);

  // === NOTIFIKASI BATERAI LOW ===
  if (statusBat == "Low" && !notifBatteryLowSent) {
    if (Blynk.connected()) {
      Blynk.logEvent("battery_low", "⚠️ Tegangan baterai di bawah 12.0 V!");
      notifBatteryLowSent = true;
    }
  }
  if (statusBat != "Low") {
    notifBatteryLowSent = false;
  }

  // Sensor 2 (DC)
  sensor_raw_2 = analogRead(SENSOR_PIN_2);
  sensor_value_2 = sensor_raw_2 * (3.3 / 4096.0);
  tegangan_2 = (sensor_value_2 / (R2 / (R1 + R2))) * calibration_factor_2;

  Serial.print("Tegangan Baterai: ");
  Serial.println(tegangan_2);
  Blynk.virtualWrite(V2, tegangan_2);
}

// ==================== Fungsi Baca Sound Level ====================
void bacaSoundLevel() {
  unsigned long startMillis = millis();
  int sample;
  long sum = 0;
  int count = 0;

  while (millis() - startMillis < SAMPLE_WINDOW) {
    sample = analogRead(MIC_PIN);
    sum += sample;
    count++;
  }
  float mean = (float)sum / count;

  startMillis = millis();
  float sumSquares = 0;
  count = 0;
  while (millis() - startMillis < SAMPLE_WINDOW) {
    sample = analogRead(MIC_PIN);
    float centered = sample - mean;
    sumSquares += centered * centered;
    count++;
  }

  float rms = sqrt(sumSquares / count);
  float Vrms = (rms / 4095.0f) * 3.3f;
  if (Vrms < 0.0005f) Vrms = 0.0005f;

  dB = 20.0f * log10(Vrms / 0.0002);
  dB = dB + 10.0;
  dB = constrain(dB, 0, 120);

  Serial.print("Vrms: ");
  Serial.print(Vrms, 6);
  Serial.print(" V | dB (estimasi): ");
  Serial.println(dB, 2);

  Blynk.virtualWrite(V3, dB);

  if (dB >= 80.0f) {
    Blynk.virtualWrite(V4, 255);
    Serial.println("➡️  IndikATOR V4: ON");
  } else {
    Blynk.virtualWrite(V4, 0);
    Serial.println("➡️  Indikator V4: OFF");
  }
}

// ==================== Update Status Online ====================
void updateStatus() {
  if (WiFi.status() == WL_CONNECTED && Blynk.connected()) {
    Blynk.virtualWrite(V6, "Online");
  } else {
    Blynk.virtualWrite(V6, "Offline");
  }
}

void cekKoneksiWiFi() {
  long rssi = WiFi.RSSI();
  int wifiLevel = map(rssi, -100, -50, 0, 255);
  wifiLevel = constrain(wifiLevel, 0, 255);

  if (WiFi.status() == WL_CONNECTED) {
    Blynk.virtualWrite(V5, wifiLevel);
    Serial.println("📶 WiFi Terhubung");
  } else {
    Blynk.virtualWrite(V5, 0);
    Serial.println("⚠️ WiFi Terputus");
  }
}

// ==================== Fungsi Update SuperChart ====================
void updateSuperChart() {
  switch (menuChoice) {
    case 0: Blynk.virtualWrite(V8, tegangan_1); break;
    case 1: Blynk.virtualWrite(V8, tegangan_2); break;
    case 2: Blynk.virtualWrite(V8, dB); break;
    case 3:
      if (tegangan_1 >= 12.5) Blynk.virtualWrite(V8, 2);
      else if (tegangan_1 >= 12.0) Blynk.virtualWrite(V8, 1);
      else Blynk.virtualWrite(V8, 0);
      break;
    case 4:
      if (WiFi.status() == WL_CONNECTED && Blynk.connected()) Blynk.virtualWrite(V8, 1);
      else Blynk.virtualWrite(V8, 0);
      break;
    default:
      Blynk.virtualWrite(V8, 0);
      break;
  }
}

// ==================== Saat ESP32 reconnect ke Blynk ====================
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V7);
}

// ==================== ThingSpeak + WiFi ====================
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 25200);
#define THINGSPEAK_URL "https://api.thingspeak.com/update"
String writeAPIKey = "YourThingSpeakWriteAPIKey";

void kirimKeThingSpeak() {
  if (WiFi.status() == WL_CONNECTED) {
    timeClient.update();
    String waktuSekarang = timeClient.getFormattedTime();

    String url = String(THINGSPEAK_URL) +
      "?api_key=" + writeAPIKey +
      "&field1=" + String(tegangan_1, 2) +
      "&field2=" + String(tegangan_2, 2) +
      "&field3=" + String(dB, 2) +
      "&field4=" + String(statusRelay);

    HTTPClient http;
    http.begin(url);
    int httpResponseCode = http.GET();
    if (httpResponseCode == 200) {
      Serial.println("✅ Data berhasil dikirim ke ThingSpeak!");
    } else {
      Serial.print("⚠️ Gagal kirim ke ThingSpeak, code: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  } else {
    Serial.println("⚠️ Tidak ada koneksi WiFi untuk kirim data ke ThingSpeak!");
    connectWiFiAuto();
  }
}

// ==================== WiFi Auto Connect ====================
void connectWiFiAuto() {
  Serial.println("🔍 Mencari jaringan WiFi...");

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("✔ Sudah terhubung ke WiFi!");
    return;
  }

  WiFi.mode(WIFI_STA);

  Serial.print("🔗 Menghubungkan ke: ");
  Serial.println(ssid1);
  WiFi.begin(ssid1, pass1);

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 5000) {
    delay(300);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✔ Berhasil terhubung ke SSID 1!");
    if (Blynk.connected()) {
      if (lastConnectedSSID != ssid1) {
        Blynk.logEvent("wifi_switch", "📡 Berpindah ke WiFi Utama (SSID1)");
        lastConnectedSSID = ssid1;
      }
    } else if (lastConnectedSSID != ssid1) {
      lastConnectedSSID = ssid1;
    }
    return;
  }

  Serial.println("\n❌ Gagal! Mencoba SSID kedua...");
  Serial.print("🔗 Menghubungkan ke: ");
  Serial.println(ssid2);
  WiFi.begin(ssid2, pass2);

  startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 5000) {
    delay(300);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✔ Berhasil terhubung ke SSID 2!");

    if (Blynk.connected()) {
      if (lastConnectedSSID != ssid2) {
        Blynk.logEvent("wifi_switch", "📡 Berpindah ke WiFi Backup (SSID2)");
        lastConnectedSSID = ssid2;
      }
    } else if (lastConnectedSSID != ssid2) {
      lastConnectedSSID = ssid2;
    }
  } else {
    Serial.println("\n❌ Gagal terhubung ke semua WiFi!");
  }
}

// ==================== Setup ====================
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32 mulai...");

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  connectWiFiAuto();
  timeClient.begin();

  Blynk.config(BLYNK_AUTH_TOKEN);
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.connect(5000);
    if (Blynk.connected()) Serial.println("Blynk terhubung!");
    else Serial.println("Blynk gagal konek!");
  }

  timer.setInterval(1000L, bacaSensorTegangan);
  timer.setInterval(800L, bacaSoundLevel);
  timer.setInterval(3000L, updateStatus);
  timer.setInterval(1000L, updateSuperChart);
  timer.setInterval(2000L, kirimKeThingSpeak);
}

// ==================== Loop ====================
void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    if (Blynk.connected()) {
      Blynk.run();
    } else {
      Serial.println("Mencoba rekoneksi Blynk...");
      Blynk.connect(5000);
    }
  } else {
    connectWiFiAuto();
  }
  timer.run();
}
