/*
 * ═══════════════════════════════════════════════════════════════
 *  KESİS-ROBOT — ESP32 Web Kontrollü 4WD Keşif Aracı
 * ═══════════════════════════════════════════════════════════════
 *  Board     : ESP32 DevKit v1
 *  Motor     : L298N Dual H-Bridge
 *  Servo     : 2x SG90 (Pan-Tilt)
 *  Sensör    : HC-SR04 x2 (Ön + Arka) — 4 pin hazır
 *  Arayüz    : ESPAsyncWebServer (port 80)
 *  Wi-Fi     : AP modu — SSID: Kesis-Robot / Şifre: kesis1234
 * ═══════════════════════════════════════════════════════════════
 *  Kütüphaneler:
 *    - ESPAsyncWebServer  (https://github.com/me-no-dev/ESPAsyncWebServer)
 *    - AsyncTCP           (https://github.com/me-no-dev/AsyncTCP)
 *    - ESP32Servo         (Arduino Library Manager)
 * ═══════════════════════════════════════════════════════════════
 */

#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>

// ── Web arayüzü HTML (PROGMEM) ──
#include "index_html.h"

// ═══════════════════════════════════════
//  Wi-Fi AP Ayarları
// ═══════════════════════════════════════
const char* AP_SSID = "Kesis-Robot";
const char* AP_PASS = "kesis1234";

// ═══════════════════════════════════════
//  L298N Motor Sürücü Pin Tanımları
// ═══════════════════════════════════════
#define ENA_PIN   32    // Motor A PWM (Sol motorlar)
#define IN1_PIN   33    // Motor A yön 1
#define IN2_PIN   25    // Motor A yön 2
#define IN3_PIN   26    // Motor B yön 1
#define IN4_PIN   27    // Motor B yön 2
#define ENB_PIN   14    // Motor B PWM (Sağ motorlar)

// PWM ayarları (ESP32 LEDC)
#define MOTOR_PWM_FREQ   1000
#define MOTOR_PWM_RES    8      // 8-bit → 0-255

// ═══════════════════════════════════════
//  Servo Pin Tanımları
// ═══════════════════════════════════════
#define SERVO_PAN_PIN   13
#define SERVO_TILT_PIN  12

// ═══════════════════════════════════════
//  HC-SR04 Mesafe Sensörü Pin Tanımları
// ═══════════════════════════════════════
#define TRIG_PIN        4     // Ortak trigger
#define ECHO_FRONT_PIN  5     // Ön sensör
#define ECHO_BACK_PIN   21    // Arka sensör
#define ECHO_RIGHT_PIN  18    // Sağ sensör  (şu an bağlı değil)
#define ECHO_LEFT_PIN   19    // Sol sensör  (şu an bağlı değil)

#define SENSOR_TIMEOUT_US  30000  // ~5m max mesafe
#define FRONT_ACTIVE    true
#define BACK_ACTIVE     true
#define RIGHT_ACTIVE    false     // Sensör bağlanınca true yap
#define LEFT_ACTIVE     false     // Sensör bağlanınca true yap

// ═══════════════════════════════════════
//  Global Değişkenler
// ═══════════════════════════════════════
AsyncWebServer server(80);

Servo panServo;
Servo tiltServo;

volatile int motorSpeed = 200;   // Varsayılan PWM hızı

// Mesafe değerleri (cm) — negatif = geçersiz/bağlı değil
float distFront = -1;
float distBack  = -1;
float distRight = -1;
float distLeft  = -1;

unsigned long lastDistRead = 0;
const unsigned long DIST_INTERVAL = 200; // ms

// ═══════════════════════════════════════
//  Motor Kontrol Fonksiyonları
// ═══════════════════════════════════════

void setMotorSpeed(int speed) {
  motorSpeed = constrain(speed, 0, 255);
  ledcWrite(ENA_PIN, motorSpeed);
  ledcWrite(ENB_PIN, motorSpeed);
}

void moveForward() {
  Serial.println("[MOTOR] İleri");
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, HIGH);
  digitalWrite(IN4_PIN, LOW);
  setMotorSpeed(motorSpeed);
}

void moveBackward() {
  Serial.println("[MOTOR] Geri");
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, HIGH);
  digitalWrite(IN3_PIN, LOW);
  digitalWrite(IN4_PIN, HIGH);
  setMotorSpeed(motorSpeed);
}

void turnLeft() {
  Serial.println("[MOTOR] Sol");
  // Sol motorlar geri, sağ motorlar ileri
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, HIGH);
  digitalWrite(IN3_PIN, HIGH);
  digitalWrite(IN4_PIN, LOW);
  setMotorSpeed(motorSpeed);
}

void turnRight() {
  Serial.println("[MOTOR] Sağ");
  // Sol motorlar ileri, sağ motorlar geri
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, LOW);
  digitalWrite(IN4_PIN, HIGH);
  setMotorSpeed(motorSpeed);
}

void stopMotors() {
  Serial.println("[MOTOR] Dur");
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, LOW);
  digitalWrite(IN4_PIN, LOW);
  ledcWrite(ENA_PIN, 0);
  ledcWrite(ENB_PIN, 0);
}

// ═══════════════════════════════════════
//  HC-SR04 Mesafe Ölçümü
// ═══════════════════════════════════════

float readDistance(int echoPin) {
  // Trigger pulse gönder
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Echo süresini ölç
  long duration = pulseIn(echoPin, HIGH, SENSOR_TIMEOUT_US);

  if (duration == 0) {
    return -1; // Timeout — sensör yanıt vermedi
  }

  // Mesafeyi hesapla (cm)
  float distance = (duration * 0.0343) / 2.0;

  // Mantıksız değerleri filtrele
  if (distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

void updateDistances() {
  if (millis() - lastDistRead < DIST_INTERVAL) return;
  lastDistRead = millis();

  if (FRONT_ACTIVE) {
    distFront = readDistance(ECHO_FRONT_PIN);
  }
  // Sıralı ölçüm — sensörler arası crosstalk önleme
  delayMicroseconds(50);

  if (BACK_ACTIVE) {
    distBack = readDistance(ECHO_BACK_PIN);
  }
  delayMicroseconds(50);

  if (RIGHT_ACTIVE) {
    distRight = readDistance(ECHO_RIGHT_PIN);
  }
  delayMicroseconds(50);

  if (LEFT_ACTIVE) {
    distLeft = readDistance(ECHO_LEFT_PIN);
  }
}

// ═══════════════════════════════════════
//  Web Sunucu Route'ları
// ═══════════════════════════════════════

void setupRoutes() {
  // Ana sayfa
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html);
  });

  // Motor kontrol
  server.on("/forward", HTTP_GET, [](AsyncWebServerRequest *request) {
    moveForward();
    request->send(200, "text/plain", "OK");
  });

  server.on("/backward", HTTP_GET, [](AsyncWebServerRequest *request) {
    moveBackward();
    request->send(200, "text/plain", "OK");
  });

  server.on("/left", HTTP_GET, [](AsyncWebServerRequest *request) {
    turnLeft();
    request->send(200, "text/plain", "OK");
  });

  server.on("/right", HTTP_GET, [](AsyncWebServerRequest *request) {
    turnRight();
    request->send(200, "text/plain", "OK");
  });

  server.on("/stop", HTTP_GET, [](AsyncWebServerRequest *request) {
    stopMotors();
    request->send(200, "text/plain", "OK");
  });

  // Hız ayarı
  server.on("/speed", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasParam("value")) {
      int val = request->getParam("value")->value().toInt();
      motorSpeed = constrain(val, 0, 255);
      Serial.printf("[HIZ] PWM: %d\n", motorSpeed);
    }
    request->send(200, "text/plain", "OK");
  });

  // Servo kontrol
  server.on("/servo", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasParam("pan")) {
      int pan = request->getParam("pan")->value().toInt();
      pan = constrain(pan, 0, 180);
      panServo.write(pan);
      Serial.printf("[SERVO] Pan: %d°\n", pan);
    }
    if (request->hasParam("tilt")) {
      int tilt = request->getParam("tilt")->value().toInt();
      tilt = constrain(tilt, 0, 180);
      tiltServo.write(tilt);
      Serial.printf("[SERVO] Tilt: %d°\n", tilt);
    }
    request->send(200, "text/plain", "OK");
  });

  // Mesafe verileri (JSON)
  server.on("/distance", HTTP_GET, [](AsyncWebServerRequest *request) {
    String json = "{";
    json += "\"front\":" + String(distFront, 1) + ",";
    json += "\"back\":"  + String(distBack, 1)  + ",";
    json += "\"right\":" + String(distRight, 1) + ",";
    json += "\"left\":"  + String(distLeft, 1);
    json += "}";
    request->send(200, "application/json", json);
  });
}

// ═══════════════════════════════════════
//  SETUP
// ═══════════════════════════════════════

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("═══════════════════════════════════════");
  Serial.println("   KESİS-ROBOT — Başlatılıyor...");
  Serial.println("═══════════════════════════════════════");

  // ── Motor pinleri ──
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT);
  pinMode(IN4_PIN, OUTPUT);

  // PWM kanalları (ENA, ENB)
  ledcAttach(ENA_PIN, MOTOR_PWM_FREQ, MOTOR_PWM_RES);
  ledcAttach(ENB_PIN, MOTOR_PWM_FREQ, MOTOR_PWM_RES);

  stopMotors();
  Serial.println("[OK] Motor pinleri hazır");

  // ── Servo motorlar ──
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  panServo.setPeriodHertz(50);
  tiltServo.setPeriodHertz(50);
  panServo.attach(SERVO_PAN_PIN, 500, 2400);
  tiltServo.attach(SERVO_TILT_PIN, 500, 2400);
  panServo.write(90);
  tiltServo.write(90);
  Serial.println("[OK] Servo motorlar hazır (90°/90°)");

  // ── HC-SR04 pinleri ──
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);

  if (FRONT_ACTIVE) pinMode(ECHO_FRONT_PIN, INPUT);
  if (BACK_ACTIVE)  pinMode(ECHO_BACK_PIN, INPUT);
  if (RIGHT_ACTIVE) pinMode(ECHO_RIGHT_PIN, INPUT);
  if (LEFT_ACTIVE)  pinMode(ECHO_LEFT_PIN, INPUT);
  Serial.println("[OK] HC-SR04 pinleri hazır");

  // ── Wi-Fi Access Point ──
  WiFi.softAP(AP_SSID, AP_PASS);
  IPAddress IP = WiFi.softAPIP();
  Serial.println("[OK] Wi-Fi AP başlatıldı");
  Serial.print("     SSID : ");
  Serial.println(AP_SSID);
  Serial.print("     Şifre: ");
  Serial.println(AP_PASS);
  Serial.print("     IP   : ");
  Serial.println(IP);

  // ── Web sunucu ──
  setupRoutes();
  server.begin();
  Serial.println("[OK] Web sunucu başlatıldı (port 80)");

  Serial.println("═══════════════════════════════════════");
  Serial.println("   HAZIR — Kontrol paneli:");
  Serial.print("   http://");
  Serial.println(IP);
  Serial.println("═══════════════════════════════════════");
}

// ═══════════════════════════════════════
//  LOOP
// ═══════════════════════════════════════

void loop() {
  updateDistances();
}
