#include <Wire.h>
#include <EEPROM.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

const int ALARM_MINUTES = 1;   // testing. Use 15 for real use
const byte SAVED = 42;         // marks that a schedule is stored

struct Schedule {
  byte saved;
  int count;
  int doseAt[5];               // minutes after midnight
  long doneDay[5];             // last day each dose was dealt with
} s;

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS1307 rtc;
int activeDose = -1;           // -1 means no alarm
int lastButton = HIGH;
char message[17] = "Ready";

long readNumber() {
  while (Serial.available() == 0) {}
  long n = -1;
  if (isDigit(Serial.peek())) n = Serial.parseInt();
  delay(50);
  while (Serial.available() > 0) Serial.read();
  return n;
}

int readTime() {
  while (true) {
    long t = readNumber();
    if (t >= 0 && t / 100 < 24 && t % 100 < 60 && t <= 2340)
      return (t / 100) * 60 + t % 100;
    Serial.println("Try again (0 to 2340)");
  }
}

void askSchedule() {
  lcd.clear();
  lcd.print("Set on computer");
  s.count = 0;
  char clockText[24];
  snprintf(clockText, sizeof(clockText), "Clock now: %02d:%02d",
           rtc.now().hour(), rtc.now().minute());
  Serial.println(clockText);
  while (s.count < 1 || s.count > 5) {
    Serial.println("How many doses a day? (1 to 5)");
    s.count = readNumber();
  }
  for (int i = 0; i < s.count; i++) {
    Serial.println("Dose time? e.g. 900 (earliest first, 20+ min apart)");
    s.doseAt[i] = readTime();
    while (i > 0 && s.doseAt[i] < s.doseAt[i - 1] + 20) {
      Serial.println("Too close or out of order. Enter again");
      s.doseAt[i] = readTime();
    }
  }
  DateTime now = rtc.now();
  long today = now.unixtime() / 86400;
  int minuteNow = now.hour() * 60 + now.minute();
  for (int i = 0; i < s.count; i++) {
    // times already past today start from tomorrow
    s.doneDay[i] = (s.doseAt[i] < minuteNow) ? today : 0;
  }
  s.saved = SAVED;
  EEPROM.put(0, s);
  Serial.println("Schedule saved");
}

void finishDose(int i, long today, const char *result) {
  s.doneDay[i] = today;
  EEPROM.put(0, s);
  snprintf(message, sizeof(message), "%s dose %d", result, i + 1);
  Serial.println(message);
  if (activeDose == i) activeDose = -1;
  digitalWrite(8, LOW);
  noTone(9);
}

void setup() {
  pinMode(8, OUTPUT);
  pinMode(2, INPUT_PULLUP);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  if (!rtc.begin()) {
    lcd.print("Clock not found");
    while (true) {}
  }
  if (!rtc.isrunning()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  EEPROM.get(0, s);
  // hold the button while starting to enter a new schedule
  if (s.saved != SAVED || digitalRead(2) == LOW) askSchedule();
  lastButton = digitalRead(2);
  lcd.clear();
}

void loop() {
  DateTime now = rtc.now();
  long today = now.unixtime() / 86400;
  int minuteNow = now.hour() * 60 + now.minute();

  int button = digitalRead(2);
  bool newPress = (lastButton == HIGH && button == LOW);
  lastButton = button;

  for (int i = 0; i < s.count; i++) {
    if (s.doneDay[i] == today || minuteNow < s.doseAt[i]) continue;
    if (minuteNow - s.doseAt[i] >= ALARM_MINUTES) {
      finishDose(i, today, "Missed");
    } else if (activeDose < 0) {
      activeDose = i;
      snprintf(message, sizeof(message), "TAKE MEDICINE %d", i + 1);
      digitalWrite(8, HIGH);
      tone(9, 1000);
    }
  }

  if (activeDose >= 0 && newPress) finishDose(activeDose, today, "Taken");

  char line[17];
  snprintf(line, sizeof(line), "Time %02d:%02d", now.hour(), now.minute());
  lcd.setCursor(0, 0);
  lcd.print(line);
  snprintf(line, sizeof(line), "%-16s", message);   // pad to erase old text
  lcd.setCursor(0, 1);
  lcd.print(line);
  delay(50);
}
