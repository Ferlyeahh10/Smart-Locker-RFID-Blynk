#define BLYNK_TEMPLATE_ID   "TMPL6vjPYZwUw"
#define BLYNK_TEMPLATE_NAME "Smart Locker RFID"
#define BLYNK_AUTH_TOKEN    "c6e_A8yCthTY_b3Lt4DbNZBk_v2dFIPu"
#define BLYNK_PRINT Serial


#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

#define PIN_BUTTON 19  
#define PIN_SERVO  18  
#define LED_HIJAU  12  
#define LED_MERAH  14  

Servo myServo;
bool statusLoker = false; 

void bukaLoker() {
  myServo.write(90); 
  digitalWrite(LED_HIJAU, HIGH);
  digitalWrite(LED_MERAH, LOW);
  statusLoker = true;
  
  // Hanya kirim ke Blynk jika statusnya terhubung agar tidak crash
  if(Blynk.connected()) {
    Blynk.virtualWrite(V2, "Loker Terbuka");
    Blynk.virtualWrite(V1, 1); 
  }
  Serial.println("Status: Loker Terbuka (Akses Diterima)");
}

void kunciLoker() {
  myServo.write(0); 
  digitalWrite(LED_HIJAU, LOW);
  digitalWrite(LED_MERAH, HIGH);
  statusLoker = false;
  
  if(Blynk.connected()) {
    Blynk.virtualWrite(V2, "Loker Terkunci");
    Blynk.virtualWrite(V1, 0); 
  }
  Serial.println("Status: Loker Terkunci");
}

BLYNK_WRITE(V1) {
  int tombolBlynk = param.asInt();
  Serial.print("Menerima Perintah Blynk: ");
  if (tombolBlynk == 1 && !statusLoker) {
    bukaLoker();
  } else if (tombolBlynk == 0 && statusLoker) {
    kunciLoker();
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("--- INISIALISASI SMART LOCKER SYSTEM ---");
  
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);
  
  myServo.attach(PIN_SERVO, 500, 2400); 
  kunciLoker();

  Serial.println("Memulai WiFi...");
  WiFi.begin(ssid, pass);

  // Tunggu WiFi konek dulu
  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 40) {
    delay(500);
    Serial.print(".");
    timeout++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi tersambung, IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("Wifi GAGAL konek, restart simulasi!");
  }
 
  Blynk.config(auth, "sgp1.blynk.cloud", 80);
  Blynk.connect();

  if (Blynk.connected()) {
    Serial.println("Berhasil konek ke Blynk!");
  } else {
    Serial.println("Gagal konek ke Blynk, cek Auth Token / Template ID");
  }
}

void loop() {
  // Hanya jalankan Blynk jika jaringan WiFi simulator sudah siap
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();
  }

  // Tombol fisik dipastikan TETAP RESPONSIF kapan pun
  if (digitalRead(PIN_BUTTON) == LOW) {
    delay(50); // Debounce
    if (digitalRead(PIN_BUTTON) == LOW) {
      Serial.println("\n[Fisik] Tombol Ditekan...");
      
      if (!statusLoker) {
        bukaLoker();
      } else {
        kunciLoker();
      }
      
      while(digitalRead(PIN_BUTTON) == LOW) {
        if (WiFi.status() == WL_CONNECTED) Blynk.run();
        delay(10);
      }
    }
  }
}