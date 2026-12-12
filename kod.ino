#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HardwareSerial.h>

// OLED Ayarlari
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_SDA      8
#define OLED_SCL      36
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// UART LoRa (E32) - M0 ve M1 GND'de
HardwareSerial LoRaSerial(1);
#define LORA_RX_PIN   18
#define LORA_TX_PIN   8

// LED ve Buzzer Pinleri
#define LED_SARI      5
#define LED_KIRMIZI   11
#define LED_YESIL     4
#define BUZZER_PIN    7

float testSicaklik = 20.0;
float testNem = 50.0;

void buzzerCal(int frekans) {
  if (frekans <= 0) {
    noTone(BUZZER_PIN);
  } else {
    tone(BUZZER_PIN, frekans);
  }
}

void setup() {
  Serial.begin(115200);

  // I2C ve UART baslatma
  Wire.begin(OLED_SDA, OLED_SCL);
  LoRaSerial.begin(9600, SERIAL_8N1, LORA_RX_PIN, LORA_TX_PIN);

  pinMode(LED_SARI, OUTPUT);
  pinMode(LED_KIRMIZI, OUTPUT);
  pinMode(LED_YESIL, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED bulunamadi (0x3C/0x3D ve pinleri kontrol et).");
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Sistem Hazir");
    display.display();
  }

  Serial.println("Basladi.");
}

void loop() {
  delay(2000);

  testSicaklik += 3.0;
  testNem += 5.0;
  if (testSicaklik > 40.0) {
    testSicaklik = 20.0;
    testNem = 50.0;
  }

  float sicaklik = testSicaklik;
  float nem = testNem;

  // 1. LED Kontrolu
  digitalWrite(LED_YESIL,   sicaklik >= 15.0 ? HIGH : LOW);
  digitalWrite(LED_SARI,    sicaklik >= 26.0 ? HIGH : LOW);
  digitalWrite(LED_KIRMIZI, sicaklik >= 34.0 ? HIGH : LOW);

  // 2. Buzzer Kontrolu
  int sesFrekansi = map(constrain(sicaklik, 20, 45), 20, 45, 200, 2000) +
                    map(constrain(nem, 30, 90), 30, 90, 0, 1000);

  if (sicaklik > 24.0 || nem > 60.0) {
    buzzerCal(sesFrekansi);
  } else {
    buzzerCal(0);
  }

  // 3. OLED Ekran Yazdirma
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("ORTAM IZLEME SISTEMI");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 18);
  display.print("T: ");
  display.print(sicaklik, 1);
  display.println(" C");

  display.setCursor(0, 42);
  display.print("H: %");
  display.println(nem, 1);
  display.display();

  // 4. UART LoRa (E32) Gonderimi
  String paket = "Sicaklik:" + String(sicaklik, 1) + ",Nem:" + String(nem, 1);
  LoRaSerial.println(paket);
  Serial.println("Gonderildi -> " + paket);
}