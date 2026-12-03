#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int TRIG_PIN = 2;
const int ECHO_PIN = 3;
const int RELAY_PIN = 4;

const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

const int DISTANCE_THRESHOLD_CM = 50;      // أقصى مسافة يلقط عندها (50 سم)
const unsigned long TIMEOUT_MS = 30000UL;  // الديد لاين: 30 ثانية قبل الفصل

unsigned long lastPresenceTime = 0;
unsigned long lastLcdUpdate = 0;
long lastDisplayedSec = -1;
bool roomOccupied = false;
bool inCountdown = false;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);

  lcd.init();
  Wire.setClock(50000);
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Lighting");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");
  delay(1500);
  showEmpty();
}

void loop() {
  long distance = getDistanceCm();
  bool presenceDetected = (distance >= 5 && distance <= DISTANCE_THRESHOLD_CM);

  if (presenceDetected) {
    lastPresenceTime = millis();
    if (!roomOccupied) {
      roomOccupied = true;
      digitalWrite(RELAY_PIN, RELAY_ON);
    }
    if (inCountdown || (millis() - lastLcdUpdate >= 300)) {
      inCountdown = false;
      lastDisplayedSec = -1;
      lastLcdUpdate = millis();
      showOccupied(distance);
    }
  } else if (roomOccupied) {
    unsigned long elapsed = millis() - lastPresenceTime;
    if (elapsed >= TIMEOUT_MS) {
      roomOccupied = false;
      inCountdown = false;
      lastDisplayedSec = -1;
      digitalWrite(RELAY_PIN, RELAY_OFF);
      showEmpty();
    } else {
      inCountdown = true;
      long remainingSec = (TIMEOUT_MS - elapsed + 999) / 1000;
      if (remainingSec != lastDisplayedSec) {
        lastDisplayedSec = remainingSec;
        showCountdown(remainingSec);
      }
    }
  }

  delay(60);
}

long getDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;

  return (duration * 0.034) / 2;
}

void showOccupied(long dist) {
  lcd.setCursor(0, 0);
  lcd.print("ROOM OCCUPIED   ");
  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(dist);
  lcd.print(" cm      ");
}

void showCountdown(long sec) {
  lcd.setCursor(0, 0);
  lcd.print("NO MOTION - WAIT");
  lcd.setCursor(0, 1);
  lcd.print("Off in: ");
  lcd.print(sec);
  lcd.print(" sec    ");
}

void showEmpty() {
  lcd.setCursor(0, 0);
  lcd.print("Status:         ");
  lcd.setCursor(0, 1);
  lcd.print("ROOM EMPTY      ");
}