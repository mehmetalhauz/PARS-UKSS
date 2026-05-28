#include <Servo.h>

// Servo motorlarımıza isim veriyoruz
Servo yatayMotor;  // Sağa-sola dönecek motor (Pin 9)
Servo dikeyMotor;  // Yukarı-aşağı dönecek motor (Pin 10)

// Pin numaralarını tanımlıyoruz
const int joyXPin = A0;   // Joystick Sağa-Sola
const int joyYPin = A1;   // Joystick Yukarı-Aşağı
const int butonPin = 2;   // Joystick Ateşleme Butonu
const int atesLedPin = 7; // Namlu Işığı (LED)

void setup() {
  // Motorları pinlere bağlıyoruz
  yatayMotor.attach(9);
  dikeyMotor.attach(10);
  
  pinMode(atesLedPin, OUTPUT);
  
  // ÇOK ÖNEMLİ: Joystick butonları GND'ye bağlı çalıştığı için INPUT_PULLUP kullanırız.
  // Bu sayede butona basıldığında Arduino "LOW (0)" sinyali alır.
  pinMode(butonPin, INPUT_PULLUP);
}

void loop() {
  // 1. JOYSTICK DEĞERLERİNİ OKUMA
  // Analog pinler (A0, A1) bize 0 ile 1023 arasında bir sayı verir.
  // Joystick ortadayken bu sayı 512'dir.
  int xDegeri = analogRead(joyXPin); 
  int yDegeri = analogRead(joyYPin);

  // 2. DEĞERLERİ MOTOR AÇISINA ÇEVİRME (MAP KOMUTU)
  // map() komutu oranlama yapar. 0-1023 arasındaki değeri, 0-180 derece arasına sıkıştırır.
  int yatayAci = map(xDegeri, 0, 1023, 0, 180);
  int dikeyAci = map(yDegeri, 0, 1023, 0, 180);

  // 3. MOTORLARI DÖNDÜRME
  yatayMotor.write(yatayAci);
  dikeyMotor.write(dikeyAci);

  // 4. ATEŞLEME SİSTEMİ KONTROLÜ
  // INPUT_PULLUP kullandığımız için butona basıldığında değer LOW olur.
  int butonDurumu = digitalRead(butonPin);
  
  if (butonDurumu == LOW) {
    // Tetiğe basıldı! Namlu ışığını yak!
    digitalWrite(atesLedPin, HIGH);
  } else {
    // Tetik bırakıldı! Işığı söndür.
    digitalWrite(atesLedPin, LOW);
  }

  // Motorların titrememesi ve hareketi tamamlaması için çok kısa bir bekleme
  delay(15); 
}