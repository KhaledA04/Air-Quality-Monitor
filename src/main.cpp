#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// OLED
#define OLED_SDA 21
#define OLED_SCL 22

// DHT22
#define DHTPIN 25
#define DHTTYPE DHT22

// MQ135
#define MQ135_PIN 34

// Alert devices
#define BUZZER_PIN 26
#define LED_PIN 27

DHT dht(DHTPIN, DHTTYPE);

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

void setup() {

  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED Failed");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  Serial.println("Air Quality Monitor Started");
}

void loop() {

  // Read DHT22
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Read MQ135
  int gasValue = analogRead(MQ135_PIN);

  // Determine air quality
  String quality;

  if (gasValue < 1200)
    quality = "GOOD";
  else if (gasValue < 2500)
    quality = "MODERATE";
  else
    quality = "BAD";

  // Alarm when air quality is bad
  if (quality == "BAD") {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Serial Monitor
  Serial.println("-------------------");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  Serial.print("Air Quality: ");
  Serial.println(quality);

  // OLED Display
  display.clearDisplay();

  display.setTextSize(1);

  display.setCursor(0, 0);
  display.print("Temp: ");
  display.print(temperature, 1);
  display.println(" C");

  display.setCursor(0, 16);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.println("%");

  display.setCursor(0, 32);
  display.print("Gas: ");
  display.println(gasValue);

  display.setCursor(0, 48);
  display.print("AQ: ");
  display.println(quality);

  display.display();

  delay(2000);
}