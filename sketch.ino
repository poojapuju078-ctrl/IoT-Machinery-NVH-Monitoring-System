#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_MPU6050 mpu;

// Output Pins
#define GREEN_LED 15
#define RED_LED 14
#define BUZZER 16

// Potentiometer (Noise Sensor)
#define NOISE_PIN 26

void setup() {

  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(NOISE_PIN, INPUT);

  Wire.setSDA(0);
  Wire.setSCL(1);
  Wire.begin();

  // OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED NOT FOUND");
    while (1);
  }

  // MPU6050
  if (!mpu.begin()) {
    Serial.println("MPU6050 NOT FOUND");
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(5, 18);
  display.println("NVH");
  display.setTextSize(1);
  display.setCursor(0, 45);
  display.println("Monitoring System");
  display.display();

  delay(2000);
}

void loop() {

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float vibration = sqrt(
    a.acceleration.x * a.acceleration.x +
    a.acceleration.y * a.acceleration.y +
    a.acceleration.z * a.acceleration.z);

  int noise = analogRead(NOISE_PIN);

  // -------- Serial Monitor --------

  Serial.print("Vibration = ");
  Serial.print(vibration, 2);

  Serial.print("   Noise = ");
  Serial.println(noise);

  // -------- OLED --------

  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("INDUSTRIAL NVH");

  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setCursor(0, 18);
  display.print("Vib: ");
  display.print(vibration, 1);

  display.setCursor(0, 34);
  display.print("Noise: ");
  display.print(noise);

  // -------- ALERT --------

  if (vibration > 12.0 || noise > 800) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    tone(BUZZER, 1000);

    display.setCursor(0, 52);
    display.print("STATUS: ALERT");

  } else {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    noTone(BUZZER);

    display.setCursor(0, 52);
    display.print("STATUS: NORMAL");
  }

  display.display();

  delay(300);
}