#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>
#include <Servo.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// RTC
RTC_DS3231 rtc;

// Servo
Servo myServo;

// Pins
int servoPin = 9;
int buzzerPin = 8;
int buttonPin = 7;

// SLOT ANGLES (START FROM 0 → THEN STEPS)
int slotAngles[4] = {45, 90, 135, 180};

// USER TIMES (EDIT HERE)
int alarmHours[4] = {9, 9, 9, 9};
int alarmMinutes[4] = {41, 42, 43, 44};

// Trigger control
bool triggered[4] = {false, false, false, false};

void setup() {
Wire.begin();

lcd.init();
lcd.backlight();

rtc.begin();


rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

myServo.attach(servoPin);
myServo.write(0);   // START FROM ZERO

pinMode(buzzerPin, OUTPUT);
pinMode(buttonPin, INPUT_PULLUP);

lcd.print("Medicine Box");
delay(2000);
lcd.clear();
}

void loop() {
DateTime now = rtc.now();

int h = now.hour();
int m = now.minute();
int s = now.second();


lcd.setCursor(0, 0);
lcd.print("Time: ");
printTime(h, m, s);

int nextIndex = findNextSlot(h, m);

lcd.setCursor(0, 1);
lcd.print("Next Alarm:");
printHM(alarmHours[nextIndex], alarmMinutes[nextIndex]);

for (int i = 0; i < 4; i++) {


if (h == alarmHours[i] && m == alarmMinutes[i] && s == 0 && !triggered[i]) {
  triggered[i] = true;
  runAlarm(i);
}

if (m != alarmMinutes[i]) {
  triggered[i] = false;
}


}

delay(200);
}

// ================= NEXT SLOT =================

int findNextSlot(int h, int m) {

int currentTime = h * 60 + m;

int minDiff = 1440;
int nextIndex = 0;

for (int i = 0; i < 4; i++) {


int alarmTime = alarmHours[i] * 60 + alarmMinutes[i];

int diff = alarmTime - currentTime;

if (diff <= 0) {
  diff += 1440;
}

if (diff < minDiff) {
  minDiff = diff;
  nextIndex = i;
}


}

return nextIndex;
}

// ================= DISPLAY =================

void printTime(int h, int m, int s) {
if (h < 10) lcd.print("0");
lcd.print(h); lcd.print(":");
if (m < 10) lcd.print("0");
lcd.print(m); lcd.print(":");
if (s < 10) lcd.print("0");
lcd.print(s);
}

void printHM(int h, int m) {
if (h < 10) lcd.print("0");
lcd.print(h); lcd.print(":");
if (m < 10) lcd.print("0");
lcd.print(m);
}

// ================= ALARM =================

void runAlarm(int slot) {

lcd.clear();
lcd.setCursor(0, 0);
lcd.print("Take Medicine!");

// MOVE TO SLOT
myServo.write(slotAngles[slot]);
delay(1500);

lcd.setCursor(0, 1);
lcd.print("Slot: ");
lcd.print(slot + 1);

// AFTER SLOT 4 → RESET TO ZERO
if (slot == 3) {
delay(2000);
myServo.write(0);
delay(1000);
}

// BUZZER UNTIL BUTTON PRESS
while (true) {


if (digitalRead(buttonPin) == LOW) {
  stopAlarm();
  return;
}

digitalWrite(buzzerPin, HIGH);
delay(500);

digitalWrite(buzzerPin, LOW);
delay(500);


}
}

void stopAlarm() {
digitalWrite(buzzerPin, LOW);

lcd.clear();
lcd.print("Alarm Stopped");

delay(2000);
lcd.clear();
}