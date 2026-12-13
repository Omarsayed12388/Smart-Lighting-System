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
