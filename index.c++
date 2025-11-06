#include <DHTesp.h>
#include <LiquidCrystal_I2C.h>

#define DHT_PIN 15
#define LED_GREEN 32
#define LED_YELLOW 33
#define LED_RED 25
#define BUZZER_PIN 26

DHTesp dht;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200); // Menampilkan data berjalan di Serial Monitor

  dht.setup(DHT_PIN, DHTesp::DHT22);

  lcd.init();
  lcd.backlight();

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Matikan semua awal
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);
  noTone(BUZZER_PIN);

  lcd.setCursor(0,0);
  lcd.print("Monitoring Start");
  delay(1500);
  lcd.clear();
}

void loop() {
  float temperature = dht.getTemperature();
  float humidity = dht.getHumidity();

  // Tampilkan ke LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print((char)223);
  lcd.print("C ");

  lcd.setCursor(0, 1);
  lcd.print("H:");
  lcd.print(humidity, 1);
  lcd.print("% ");

  // Status & Indikator
  String status = "";

  if (temperature < 25) {
    status = "NORMAL";
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, LOW);
    noTone(BUZZER_PIN); // pastikan buzzer mati
  }
  else if (temperature >= 25 && temperature < 35) {
    status = "WASPADA";
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, HIGH);
    digitalWrite(LED_RED, LOW);
    noTone(BUZZER_PIN);
  }
  else {
    status = "BAHAYA!";
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, HIGH);
    tone(BUZZER_PIN, 1000); // bunyikan buzzer 1 kHz
  }

  // Tampilkan status di LCD
  lcd.setCursor(10, 1);
  lcd.print(status);

  // Log ke Serial Monitor
  Serial.print("Suhu: ");
  Serial.print(temperature);
  Serial.print(" C | Kelembaban: ");
  Serial.print(humidity);
  Serial.print(" % | Status: ");
  Serial.println(status);

  delay(1500);
}
