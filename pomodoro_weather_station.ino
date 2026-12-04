#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pin Definitions
#define DHTPIN    4
#define DHTTYPE   DHT22
#define BTN_START 18
#define BTN_MODE  19

DHT dht(DHTPIN, DHTTYPE);

// Timer Variables
const int WORK_TIME  = 25 * 60; // 25 mins
const int BREAK_TIME = 5 * 60;  // 5 mins
int timeLeft = WORK_TIME;
bool isRunning = false;
bool isBreak = false;

unsigned long prevMillis = 0;
unsigned long lastDhtRead = 0;
float currentTemp = 0.0;
float currentHum = 0.0;

// Button handling
unsigned long modePressTime = 0;
bool modeBtnHeld = false;

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(BTN_START, INPUT_PULLUP);
  pinMode(BTN_MODE, INPUT_PULLUP);

  // OLED Init (Default I2C address 0x3C)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found! Check SDA(21)/SCL(22) wiring.");
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  readWeather();
  updateDisplay();
}

void loop() {
  unsigned long now = millis();

  // 1. Start / Pause Button (GPIO 18)
  if (digitalRead(BTN_START) == LOW) {
    delay(200);
    isRunning = !isRunning;
    updateDisplay();
    while (digitalRead(BTN_START) == LOW);
  }

  // 2. Switch / Reset Button (GPIO 19)
  // Short press = Work/Break switch | Long press (1.5s) = Reset
  if (digitalRead(BTN_MODE) == LOW) {
    if (!modeBtnHeld) {
      modeBtnHeld = true;
      modePressTime = now;
    } else if (now - modePressTime > 1500) {
      isRunning = false;
      timeLeft = isBreak ? BREAK_TIME : WORK_TIME;
      updateDisplay();
      while (digitalRead(BTN_MODE) == LOW);
      modeBtnHeld = false;
    }
  } else if (modeBtnHeld) {
    if (now - modePressTime > 50 && now - modePressTime <= 1500) {
      isRunning = false;
      isBreak = !isBreak;
      timeLeft = isBreak ? BREAK_TIME : WORK_TIME;
      updateDisplay();
    }
    modeBtnHeld = false;
  }

  // 3. Countdown Logic
  if (isRunning && (now - prevMillis >= 1000)) {
    prevMillis = now;
    if (timeLeft > 0) {
      timeLeft--;
    } else {
      isRunning = false;
      isBreak = !isBreak;
      timeLeft = isBreak ? BREAK_TIME : WORK_TIME;
    }
    updateDisplay();
  }

  // 4. Weather Update (Har 5 second me)
  if (now - lastDhtRead >= 5000) {
    lastDhtRead = now;
    readWeather();
    updateDisplay();
  }
}

void readWeather() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) currentTemp = t;
  if (!isnan(h)) currentHum = h;
}

void updateDisplay() {
  display.clearDisplay();

  // Top Bar: Mode & Status
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(isBreak ? "BREAK TIME" : "STUDY MODE");
  display.setCursor(86, 0);
  display.print(isRunning ? "[RUN]" : "[PAUS]");
  display.drawLine(0, 11, 128, 11, WHITE);

  // Center: Big Timer
  int mins = timeLeft / 60;
  int secs = timeLeft % 60;
  char timeStr[6];
  sprintf(timeStr, "%02d:%02d", mins, secs);

  display.setTextSize(3);
  display.setCursor(18, 20);
  display.print(timeStr);

  // Bottom Bar: Live Temp & Humidity
  display.drawLine(0, 49, 128, 49, WHITE);
  display.setTextSize(1);
  display.setCursor(0, 54);
  display.print("T:");
  display.print(currentTemp, 1);
  display.print("C");

  display.setCursor(70, 54);
  display.print("H:");
  display.print(currentHum, 0);
  display.print("%");

  display.display();
}

