#include <WiFi.h> // Ganti ke <WiFi.h> jika pakai ESP32
#include <FirebaseESP8266.h> // Install library by Mobizt

// --- BAGIAN INI WAJIB DILENGKAPI ---
#define WIFI_SSID "JUAN2"
#define WIFI_PASSWORD "Carlyn93"

// Masukkan URL database tanpa "https://" dan tanpa garis miring di akhir
#define FIREBASE_HOST "https://iot-juan-default-rtdb.firebaseio.com/" 
// Masukkan Database Secret yang tadi disalin
#define FIREBASE_AUTH "8pCoNHojJ4Sx7eHuETE2PkzeqOgXBt7OKClG8tn6" 
// ------------------------------------

FirebaseData firebaseData;

void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Menghubungkan ke Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  Serial.print("Terhubung dengan IP: ");
  Serial.println(WiFi.localIP());

  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  Firebase.reconnectWiFi(true);
}

void loop() {
  // Contoh mengirim data angka acak ke Firebase setiap 2 detik
  int dataSensor = random(0, 100); 
  
  // Mengirim ke folder "suhu" di database
  if (Firebase.setInt(firebaseData, "/sensor/suhu", dataSensor)) {
    Serial.println("Berhasil kirim: " + String(dataSensor));
  } else {
    Serial.println("Gagal kirim: " + firebaseData.errorReason());
  }
  
  delay(2000);
}