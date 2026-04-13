# 🤖 ESP32 Web Kontrollü 4WD Keşif Aracı

ESP32 DevKit v1 ile geliştirilmiş, gerçek zamanlı web kontrollü 4 tekerlekten çekişli robot. Herhangi bir cihazdan premium, mobil uyumlu web arayüzü üzerinden kontrol edilebilir — uygulama kurulumu gerektirmez.

<p align="center">
  <img src="docs/ui-preview-top.png" alt="Kontrol Paneli Üst" width="320">
  <img src="docs/ui-preview-bottom.png" alt="Kontrol Paneli Alt" width="320">
</p>

## ✨ Özellikler

- **📡 Wi-Fi Erişim Noktası** — ESP32 kendi Wi-Fi ağını oluşturur, router gerekmez
- **🎮 D-Pad Motor Kontrol** — Dokunmatik ve fare destekli sezgisel yön kontrolü
- **⚡ PWM Hız Kontrolü** — Slider ile ayarlanabilir motor hızı (0–255)
- **🔄 Pan-Tilt Servo Sistemi** — Kamera/sensör montajı için çift servo kontrolü (0°–180°)
- **📏 Ultrasonik Mesafe Sensörleri** — Renk kodlu görselleştirme ile gerçek zamanlı yakınlık izleme
- **📷 ESP-CAM Desteği** — Canlı MJPEG kamera yayını için hazır altyapı
- **🌐 Premium Web Arayüzü** — Glassmorphism koyu tema, akıcı animasyonlar, harici bağımlılık yok

## 🏗️ Donanım

| Bileşen | Adet | Açıklama |
|---------|------|----------|
| ESP32 DevKit v1 | 1 | Ana mikrodenetleyici |
| L298N Motor Sürücü | 1 | Çift H-Köprü motor sürücü |
| DC Motor | 4 | 4WD sürüş sistemi |
| SG90 Servo | 2 | Pan-Tilt kamera tutucu |
| HC-SR04 | 2 | Ultrasonik mesafe sensörü (4 port hazır) |
| ESP-CAM *(opsiyonel)* | 1 | Canlı görüntü yayını (gelecek) |

## 📌 Pin Bağlantıları

### L298N Motor Sürücü → ESP32

| L298N Pin | ESP32 GPIO | Fonksiyon |
|-----------|-----------|-----------|
| ENA | GPIO 32 | Sol motor PWM hız |
| IN1 | GPIO 33 | Sol motor yön 1 |
| IN2 | GPIO 25 | Sol motor yön 2 |
| IN3 | GPIO 26 | Sağ motor yön 1 |
| IN4 | GPIO 27 | Sağ motor yön 2 |
| ENB | GPIO 14 | Sağ motor PWM hız |

### Servo Motorlar → ESP32

| Servo | Sinyal Pini | Güç | Toprak |
|-------|------------|------|--------|
| Pan (Yatay) | GPIO 13 | 5V | GND |
| Tilt (Dikey) | GPIO 12 | 5V | GND |

### HC-SR04 Ultrasonik Sensörler → ESP32

| Sensör | Trigger | Echo | Durum |
|--------|---------|------|-------|
| Ön | GPIO 4 (ortak) | GPIO 5 | ✅ Aktif |
| Arka | GPIO 4 (ortak) | GPIO 21 | ✅ Aktif |
| Sağ | GPIO 4 (ortak) | GPIO 18 | ⏳ Pin Hazır |
| Sol | GPIO 4 (ortak) | GPIO 19 | ⏳ Pin Hazır |

> **Not:** Trigger pini (GPIO 4) tüm sensörler için ortaktır. Ölçümler crosstalk önlemek için sırayla yapılır.

## 📚 Gerekli Kütüphaneler

| Kütüphane | Kaynak | Kurulum |
|-----------|--------|---------|
| **ESPAsyncWebServer** | [GitHub](https://github.com/me-no-dev/ESPAsyncWebServer) | ZIP İndir → Add .ZIP Library |
| **AsyncTCP** | [GitHub](https://github.com/me-no-dev/AsyncTCP) | ZIP İndir → Add .ZIP Library |
| **ESP32Servo** | Arduino Library Manager | Ara & Yükle |

> ⚠️ Önce **AsyncTCP**, sonra **ESPAsyncWebServer** yüklenmelidir.

## 🚀 Kurulum

### 1. Depoyu Klonla
```bash
git clone https://github.com/SmtGcl22/esp32-web-controlled-robot.git
```

### 2. Kütüphaneleri Yükle
- Arduino IDE'yi aç
- Yukarıdaki 3 kütüphaneyi yükle

### 3. ESP32'ye Yükle
- Arduino IDE'de `esp32proje.ino` dosyasını aç
- **Board:** `ESP32 Dev Module` seç
- Doğru **Port**'u seç (ör: COM7)
- **Upload** butonuna tıkla ⬆️

### 4. Bağlan ve Kontrol Et
1. Telefonundan Wi-Fi ağına bağlan: **`Kesis-Robot`** (Şifre: `kesis1234`)
2. Tarayıcıyı aç: **`http://192.168.4.1`**
3. Robotu kontrol etmeye başla! 🎮

## 🌐 API Endpoint'leri

| Endpoint | Metod | Açıklama |
|----------|-------|----------|
| `/` | GET | Web kontrol panelini sunar |
| `/forward` | GET | İleri git |
| `/backward` | GET | Geri git |
| `/left` | GET | Sola dön |
| `/right` | GET | Sağa dön |
| `/stop` | GET | Tüm motorları durdur |
| `/speed?value=X` | GET | Motor hızını ayarla (0–255) |
| `/servo?pan=X&tilt=Y` | GET | Servo pozisyonunu ayarla (0°–180°) |
| `/distance` | GET | Sensör verilerini al (JSON) |

### Mesafe Yanıt Örneği
```json
{
  "front": 45.2,
  "back": 120.8,
  "right": -1,
  "left": -1
}
```
> `-1` değerleri aktif olmayan veya menzil dışı sensörleri gösterir.

## 🎨 Web Arayüzü Tasarımı

Kontrol paneli **premium koyu tema** ile tasarlanmıştır:
- Glassmorphism kart efektleri (backdrop blur)
- Neon cyan/mor gradient aksanlar
- Animasyonlu yakınlık sensörü görselleştirmesi
- Renk kodlu mesafe göstergeleri (🟢 Güvenli → 🟡 Dikkat → 🔴 Tehlike)
- Mobil cihazlar için optimize edilmiş responsive layout
- Orbitron + Inter tipografisi (Google Fonts)

## 📂 Proje Yapısı

```
esp32-web-controlled-robot/
├── esp32proje.ino       # Ana firmware (Wi-Fi, motor, servo, sensör, web sunucu)
├── index_html.h         # PROGMEM olarak saklanan Web UI (HTML/CSS/JS)
├── preview.html         # Tarayıcıda test için bağımsız önizleme dosyası
├── docs/                # Dökümantasyon görselleri
│   ├── ui-preview-top.png
│   └── ui-preview-bottom.png
└── README.md            # Bu dosya
```

## 🔮 Yol Haritası

- [x] PWM hız ayarlı 4WD motor kontrolü
- [x] Pan-Tilt servo sistemi
- [x] Ultrasonik mesafe algılama (ön ve arka)
- [x] Premium web tabanlı kontrol paneli
- [ ] ESP-CAM canlı video yayını entegrasyonu
- [ ] Otonom engelden kaçınma modu
- [ ] Sol ve sağ ultrasonik sensörler
- [ ] Daha düşük gecikme için WebSocket desteği

## 📄 Lisans

Bu proje açık kaynaklıdır ve [MIT Lisansı](LICENSE) altında sunulmaktadır.

---

<p align="center">
  ESP32 & AsyncWebServer ile ❤️ ile geliştirildi
</p>
