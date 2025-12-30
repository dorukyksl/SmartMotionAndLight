#include <ServoTimer2.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal.h>

// HM10 Bluetooth Modülü Bağlantıları
SoftwareSerial HM10(2, 3); // RX = 2, TX = 3

// Servo Motor Tanımlaması
ServoTimer2 myServo;

int ledPin = 10; // LED pinini tanımla
int brightness = 127; // LED parlaklık değişkeni
unsigned long previousMillis = 0; // Önceki milisaniye değişkeni
unsigned long currentMillis = 0; // Mevcut milisaniyeyi tanımla
unsigned long blinkInterval = 500; // Yanıp sönme modu için interval
bool ledState = false; // LED durumu
int smoothness_pts = 100; // Geçişlerin daha yumuşak veya hızlı olması için ayarla
int ledMode = 0; // Varsayılan LED modu Kapalı

int servoPin = 11; // Servo motorun bağlı olduğu pin
int servoSpeed = 0; // Servo motor hız değişkeni (0-255)
int servoDirection = 0; // Servo motor yön değişkeni (0: durdur, 1: sağa, 2: sola)
int targetAngle = 90; // Servo motor hedef açısı
int initialAngle = 90; // Servo motorun mevcut açısı
int currentAngle = 90; // Servo motorun mevcut açısı

// LCD Ekran Bağlantıları (RS = 8, E = 9, D4 = 4, D5 = 5, D6 = 6, D7 = 7)
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

void setup() {
  Serial.begin(9600); // Seri haberleşmeyi başlat
  HM10.begin(9600); // HM-10 modülünü başlat
  myServo.attach(servoPin); // Servo motoru servoPin'e bağla
  myServo.write(1500); // Servo motoru başlangıç pozisyonuna getir (1500us, durma pozisyonu)
  pinMode(ledPin, OUTPUT); // LED pinini çıkış olarak ayarla
  digitalWrite(ledPin, LOW); // LED'i başlangıçta kapalı tut
  
  lcd.begin(16, 2); // LCD ekranı başlat (16 sütun ve 2 satır)
  lcd.print("HM10 Ready");
  Serial.println("HM10 seri bağlantı 9600 baud hızında başlatıldı");
}

void loop() {
  currentMillis = millis(); // Mevcut milisaniyeyi güncelle

  if (HM10.available() >= 2) { // En az 2 byte mevcut olana kadar bekle
    int newMode = HM10.read(); // İlk byte'ı mod olarak oku
    int newValue = HM10.read(); // İkinci byte'ı parlaklık veya hız olarak oku
    Serial.print("Mod değişti: ");
    Serial.println(newMode);
    Serial.print("Değer değişti: ");
    Serial.println(newValue);
    
    lcd.clear(); // LCD ekranı temizle
    
    if (newMode >= 0 && newMode <= 4) {
      ledMode = newMode; // LED modunu ayarla
      brightness = newValue; // LED parlaklığını ayarla
      int displayBrightness = round((newValue / 255.0) * 100); // Brightness değerini 0-100 arası eşle
      
      if (newMode == 0) {
        lcd.print("LED Mode: Off");
      } else if (newMode == 1) {
        lcd.print("LED Mode:Normal");
      } else if (newMode == 2) {
        lcd.print("LED Mode:Blink");
      } else if (newMode == 3) {
        lcd.print("LED Mode:Breathe");
      } else if (newMode == 4) {
        lcd.print("LED Mode:Strobe");
      }

      lcd.setCursor(0, 1);
      lcd.print("Brightness: ");
      lcd.print(displayBrightness);

    } else if (newMode == 5) {
      targetAngle = 180; // Hedef açıyı ayarla
      servoSpeed = map(newValue, 0, 255, 1, 100); // Servo hızını 100 üzerinden ayarla
      servoDirection = 1; // Sağa dönüş
      lcd.print("Motor Mode:Right");
      lcd.setCursor(0, 1);
      lcd.print("Speed: ");
      lcd.print(servoSpeed);
    } else if (newMode == 6) {
      targetAngle = 0; // Hedef açıyı ayarla
      servoSpeed = map(newValue, 0, 255, 1, 100); // Servo hızını 100 üzerinden ayarla
      servoDirection = 2; // Sola dönüş
      lcd.print("Motor Mode:Left");
      lcd.setCursor(0, 1);
      lcd.print("Speed: ");
      lcd.print(servoSpeed);
    } else if (newMode == 7) {
      servoDirection = 0; // Durdur
      myServo.write(1500); // Durdur (1500us, durma pozisyonu)
      lcd.print("Motor Mode:Stop");
      lcd.setCursor(0, 1);
      lcd.print("Speed: ");
      lcd.print(servoSpeed);
    }
  }

  // LED kontrolü
  handleLED();

  // Servo motor kontrolü
  adjustServoSpeed();

  if (Serial.available()) { // Kullanıcı girdisi mevcutsa oku
    HM10.write(Serial.read());
  }
}

void handleLED() {
  switch (ledMode) {
    case 0: // Kapalı mod
      analogWrite(ledPin, 0); // LED parlaklığını 0 olarak ayarla
      break;

    case 1: // Normal mod
      analogWrite(ledPin, brightness); // LED parlaklığını ayarla
      break;

    case 2: // Yanıp sönme modu
      if (currentMillis - previousMillis >= blinkInterval) {
        previousMillis = currentMillis;
        ledState = !ledState;
        analogWrite(ledPin, ledState ? brightness : 0);
      }
      break;

    case 3: // Nefes alma modu
      for (int ii = 0; ii < smoothness_pts; ii++) {
        float progress = float(ii) / smoothness_pts;
        int pwm_val = int(brightness * sqrt(1.0 - pow(abs(2.0 * progress - 1.0), 2.0)));
        analogWrite(ledPin, pwm_val);
        delay(10); // Geçişlerin daha yumuşak olması için gecikmeyi ayarla
      }
      break;

    case 4: // Strobe modu
      if (currentMillis - previousMillis >= blinkInterval) {
        previousMillis = currentMillis;
        ledState = !ledState;
        if (ledState) {
          analogWrite(ledPin, brightness);
          blinkInterval = random(100, 300); // Yanıp sönme aralığını rastgele belirle
        } else {
          analogWrite(ledPin, 0);
          blinkInterval = random(100, 300); // Yanıp sönme aralığını rastgele belirle
        }
      }
      break;

    default:
      break;
  }
}

void adjustServoSpeed() {
  int mappedServoSpeed = map(servoSpeed, 0, 100, 1, 10); // Servo hızını yeniden eşle

  if (servoDirection == 1) { // Sağa dönüş
    if (currentAngle < targetAngle) { // Mevcut açı hedef açıdan küçükse
      currentAngle += mappedServoSpeed; // Mevcut açıyı servo hızıyla artır
      if (currentAngle > targetAngle) { // Mevcut açı hedef açıyı aşarsa
        currentAngle = targetAngle; // Mevcut açıyı hedef açıya ayarla
      }
      myServo.write(map(currentAngle, 0, 180, 750, 2250)); // Sağa dönüş hızını ayarla
      delay(15);
    }
  } else if (servoDirection == 2) { // Sola dönüş
    if (currentAngle > targetAngle) { // Mevcut açı hedef açıdan büyükse
      currentAngle -= mappedServoSpeed; // Mevcut açıyı servo hızıyla azalt
      if (currentAngle < targetAngle) { // Mevcut açı hedef açının altına düşerse
        currentAngle = targetAngle; // Mevcut açıyı hedef açıya ayarla
      }
      myServo.write(map(currentAngle, 0, 180, 750, 2250)); // Sola dönüş hızını ayarla
      delay(15);
    }
  } else { // Ne sağa ne sola dönüş
    if (currentAngle != initialAngle) { // Mevcut açı başlangıç açısına eşit değilse
      if (currentAngle < initialAngle) { // Mevcut açı başlangıç açısından küçükse
        currentAngle += mappedServoSpeed; // Mevcut açıyı servo hızıyla artır
        if (currentAngle > initialAngle) { // Mevcut açı başlangıç açısını aşarsa
          currentAngle = initialAngle; // Mevcut açıyı başlangıç açısına ayarla
        }
      } else { // Mevcut açı başlangıç açısından büyükse
        currentAngle -= mappedServoSpeed; // Mevcut açıyı servo hızıyla azalt
        if (currentAngle < initialAngle) { // Mevcut açı başlangıç açısının altına düşerse
          currentAngle = initialAngle; // Mevcut açıyı başlangıç açısına ayarla
        }
      }
      myServo.write(map(currentAngle, 0, 180, 750, 2250)); // Başlangıç açısına hareket et
      delay(15);
    } else { // Mevcut açı başlangıç açısına eşitse
      myServo.write(map(initialAngle, 0, 180, 750, 2250)); // Başlangıç pozisyonunu koru
    }
  }
}

