/* Парктронік на Arduino Uno R3
 * HC-SR04: TRIG D7, ECHO D8; DHT22 DATA D4;
 * LED D5 через 220 Ом; пасивний buzzer D6;
 * SSD1306 I2C 128x64: SDA A4, SCL A5, адресу перевірити (0x3C типово).
 * Ліцензія: MIT (див. LICENSE).
 */
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define TRIG_PIN 7
#define ECHO_PIN 8
#define DHT_PIN 4
#define LED_PIN 5
#define BUZZER_PIN 6
#define DHT_TYPE DHT22
#define OLED_ADDR 0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define ALARM_LIMIT_CM 10.7f // консервативний запас до 10,7 см для консервативного спрацювання з похибкою моделі
#define ECHO_TIMEOUT_US 25000UL

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DHT dht(DHT_PIN, DHT_TYPE);
unsigned long lastReadMs = 0;
const unsigned long READ_INTERVAL_MS = 250;
bool displayReady = false;

// Повертає тривалість відбитого імпульсу; 0 означає timeout/відсутність еха.
unsigned long readEchoUs() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);
  Serial.begin(9600);
  dht.begin();
  displayReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  if (!displayReady) Serial.println(F("ERROR: SSD1306 init failed at I2C 0x3C"));
  if (displayReady) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("Parktronic HC-SR04"));
    display.println(F("Starting..."));
    display.display();
  }
  delay(1200); // стабілізація DHT22 після ввімкнення
}

void loop() {
  const unsigned long now = millis();
  if (now - lastReadMs < READ_INTERVAL_MS) return;
  lastReadMs = now;

  const float humidity = dht.readHumidity();
  const float tempC = dht.readTemperature();
  const bool dhtOk = !isnan(humidity) && !isnan(tempC) &&
                     humidity >= 0.0f && humidity <= 100.0f &&
                     tempC >= -40.0f && tempC <= 80.0f;
  // Якщо DHT22 несправний, вимір відстані продовжується з припущенням 20 C.
  const float usedTempC = dhtOk ? tempC : 20.0f;
  const float usedRh = dhtOk ? humidity : 50.0f;
  const float soundSpeed = 331.3f + 0.606f * usedTempC + 0.0124f * usedRh; // м/с

  const unsigned long echoUs = readEchoUs();
  const bool distanceOk = echoUs > 0;
  float distanceCm = -1.0f;
  if (distanceOk) distanceCm = (echoUs * soundSpeed) / 20000.0f; // туди й назад
  const bool alarm = distanceOk && distanceCm <= ALARM_LIMIT_CM;

  digitalWrite(LED_PIN, alarm ? HIGH : LOW);
  if (alarm) tone(BUZZER_PIN, 2200); else noTone(BUZZER_PIN);

  if (displayReady) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("PARKTRONIC / HC-SR04"));
    display.setTextSize(2);
    display.setCursor(0, 15);
    if (distanceOk) {
      display.print(distanceCm, 1);
      display.println(F(" cm"));
    } else {
      display.println(F("No echo"));
    }
    display.setTextSize(1);
    display.setCursor(0, 42);
    if (dhtOk) {
      display.print(F("T:")); display.print(tempC, 1);
      display.print(F("C RH:")); display.print(humidity, 0); display.println(F("%"));
    } else {
      display.println(F("DHT22 error; T=20C"));
    }
    display.setCursor(0, 54);
    if (!distanceOk) {
      display.println(F("DISTANCE ERROR"));
    } else if (alarm) {
      display.println(F("DANGER <= 10.7 cm"));
    } else {
      display.println(F("Zone clear"));
    }
    display.display();
  }
  Serial.print(F("echo_us=")); Serial.print(echoUs);
  Serial.print(F(" distance_cm="));
  if (distanceOk) Serial.print(distanceCm, 2); else Serial.print(F("INVALID"));
  Serial.print(F(" temp_C=")); Serial.print(dhtOk ? tempC : NAN);
  Serial.print(F(" humidity_pct=")); Serial.print(dhtOk ? humidity : NAN);
  Serial.print(F(" alarm=")); Serial.println(alarm ? F("ON") : F("OFF"));
}
