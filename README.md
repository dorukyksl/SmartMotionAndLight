# SmartMotionAndLight

Bluetooth ile kontrol edilebilen Arduino tabanlı akıllı hareket ve ışık sistemi.

![Proje Görüntüsü](project.jpg)

## Proje Hakkında

Bu proje, HM-10 Bluetooth modülü üzerinden mobil cihazlarla iletişim kurarak LED ve servo motor kontrolü sağlayan bir Arduino uygulamasıdır. 16x2 LCD ekran üzerinden mevcut mod ve değerler anlık olarak görüntülenir.

## Donanım Bileşenleri

- Arduino UNO
- HM-10 Bluetooth Modülü
- Servo Motor
- LED
- 16x2 LCD Ekran
- Breadboard ve Jumper Kablolar

## Pin Bağlantıları

| Bileşen | Pin |
|---------|-----|
| HM-10 RX | 2 |
| HM-10 TX | 3 |
| LCD RS | 8 |
| LCD E | 9 |
| LCD D4-D7 | 4, 5, 6, 7 |
| LED | 10 |
| Servo Motor | 11 |

## Özellikler

### LED Modları

| Mod | Açıklama |
|-----|----------|
| 0 | Kapalı |
| 1 | Normal (sabit parlaklık) |
| 2 | Yanıp Sönme (Blink) |
| 3 | Nefes Alma (Breathe) |
| 4 | Strobe (rastgele yanıp sönme) |

### Motor Modları

| Mod | Açıklama |
|-----|----------|
| 5 | Sağa Dönüş |
| 6 | Sola Dönüş |
| 7 | Durdur |

## Bluetooth Protokolü

Cihaz, 2 byte'lık komutlar alır:
- **1. Byte:** Mod (0-7)
- **2. Byte:** Değer (0-255) - LED parlaklığı veya motor hızı

## Kullanılan Kütüphaneler

- `ServoTimer2.h` - Servo motor kontrolü
- `SoftwareSerial.h` - Bluetooth seri haberleşme
- `LiquidCrystal.h` - LCD ekran kontrolü

## Kurulum

1. Arduino IDE'yi açın
2. Gerekli kütüphaneleri yükleyin
3. `Content.ino` dosyasını Arduino'ya yükleyin
4. Donanım bağlantılarını yapın
5. Bluetooth üzerinden bağlanarak kontrol edin

## Lisans

Bu proje eğitim amaçlı geliştirilmiştir.
