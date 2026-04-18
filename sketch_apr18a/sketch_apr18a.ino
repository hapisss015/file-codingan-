#define BLYNK_TEMPLATE_ID "MASUKKAN_ID_DISINI"
#define BLYNK_TEMPLATE_NAME "MASUKKAN_NAMA_TEMPLATE"
#define BLYNK_AUTH_TOKEN "MASUKKAN_TOKEN_DISINI"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// WIFI
char ssid[] = "hapis";
char pass[] = "1234567890";

// PIN (FIX)
const int sensorPin =  2;  
const int buzzerPin = 27;  

bool isNotified = false;
BlynkTimer timer;

void checkSensor() {
  int sensorValue = digitalRead(sensorPin);

  Serial.print("Sensor Value: ");
  Serial.println(sensorValue);

  if (sensorValue == LOW) { 
    Serial.println("TERDETEKSI!");
    digitalWrite(buzzerPin, HIGH); 
    
    if (!isNotified) {
      Blynk.virtualWrite(V1, "⚠️ ALERT! Akses Terdeteksi!");
      Blynk.logEvent("peringatan_ir", "Pintu terbuka / ada pergerakan!");
      isNotified = true; 
    }
  } 
  else { 
    Serial.println("AMAN");
    digitalWrite(buzzerPin, LOW); 
    
    if (isNotified) {
      Blynk.virtualWrite(V1, "✅ Area Aman");
      isNotified = false; 
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(sensorPin, INPUT_PULLUP); 
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  Serial.println("Connecting to Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(500L, checkSensor);

  Serial.println("Sistem Aktif!");
}

void loop() {
  Blynk.run();
  timer.run();
}