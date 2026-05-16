#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

int buzzer = 8;

int Hour, Min, Sec, Day;
int period = 1;
bool onBreak = false;

unsigned long lastPeriodChange = 0;
const unsigned long periodDuration = 5000;    // 5 sec demo
const unsigned long breakDuration  = 10000;   // 10 sec demo

void setup() {
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  if (!rtc.begin()) while (1);

  DateTime now = rtc.now();
  Day = now.dayOfTheWeek();

  lastPeriodChange = millis();
  showPeriod();
  ringBuzzer();
}

void loop() {

  DateTime now = rtc.now();
  Hour = now.hour();
  Min = now.minute();
  Sec = now.second();
  Day = now.dayOfTheWeek();

  // TIME DISPLAY (Row 0)
  lcd.setCursor(0,0);
  lcd.print("Time:");
  char t[9];
  sprintf(t,"%02d:%02d:%02d",Hour,Min,Sec);
  lcd.print(t);

  // SUNDAY HOLIDAY
  if (Day == 0) {
    lcd.setCursor(0,1);
    lcd.print("Sunday - Holiday ");
    return;
  }

  unsigned long currentMillis = millis();

  // BREAK MODE ACTIVE
  if (onBreak) {
    if (currentMillis - lastPeriodChange >= breakDuration) {

      // After break → move to next class
      period++;
      if (period > 8) period = 1;

      onBreak = false;
      lastPeriodChange = currentMillis;

      showPeriod();
      ringBuzzer();
    }
    return;  // keep showing break message
  }

  // PERIOD CHANGE AFTER 5s
  if (currentMillis - lastPeriodChange >= periodDuration) {

    // ⭐ CHECK BREAK FOR CURRENT PERIOD (before increment)
    if (period == 2 || period == 4 || period == 6) {

      onBreak = true;

      if (period == 4)
        showBreak("LUNCH BREAK");
      else
        showBreak("BREAK TIME");

      ringBuzzer();
      lastPeriodChange = currentMillis;
      return;
    }

    // ⭐ MOVE TO NEXT PERIOD
    period++;
    if (period > 8) period = 1;

    lastPeriodChange = currentMillis;

    showPeriod();
    ringBuzzer();
  }
}

// DISPLAY PERIOD ON LCD
void showPeriod() {
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print(getDayName(Day));
  lcd.print(" ");
  lcd.print(getSubject(period));
}

// DISPLAY BREAK MESSAGE
void showBreak(String msg) {
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print(msg);
}

// SHORT BUZZER BEEP
void ringBuzzer() {
  digitalWrite(buzzer, HIGH);
  delay(300);
  digitalWrite(buzzer, LOW);
}

// DAY NAMES
String getDayName(int d) {
  switch(d){
    case 0:return "Sun";
    case 1:return "Mon";
    case 2:return "Tue";
    case 3:return "Wed";
    case 4:return "Thu";
    case 5:return "Fri";
    case 6:return "Sat";
  }
  return "Day";
}

// SUBJECT NAMES (YOUR EXACT ORDER)
String getSubject(int p) {
  switch(p){
    case 1: return "Java";
    case 2: return "Python";
    case 3: return "EPC";
    case 4: return "Kannada";
    case 5: return "C++";
    case 6: return "Microcontroller";
    case 7: return "DSDV";
    case 8: return "English";
  }
  return "---";
}