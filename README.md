# 💊 Smart Pill Dispenser and Reminder System

An Arduino-based smart medicine dispenser that automatically rotates to the correct pill slot and triggers a buzzer alarm at scheduled times — with real-time clock tracking and an LCD display showing the current time and next alarm.

---

## 📌 Overview

This project helps patients (especially elderly users) never miss a dose. Using a DS3231 RTC module, the system tracks real time and triggers a buzzer alarm at up to 4 pre-set medication times per day. A servo motor rotates to the correct pill compartment, and the alarm keeps buzzing until the user presses a button to confirm they've taken their medicine.

---

## 🎯 Features

- ⏰ **RTC-based Scheduling** — Uses DS3231 Real Time Clock for accurate timekeeping
- 💊 **4-Slot Servo Dispenser** — Servo motor rotates to the correct compartment at each alarm
- 🔔 **Buzzer Alarm** — Sounds continuously until the patient presses the confirmation button
- 📟 **16×2 LCD Display** — Shows current time and the next upcoming alarm
- 🔘 **Button Acknowledgment** — Patient confirms medicine taken by pressing a button
- 🔁 **Auto Reset** — Servo returns to zero after all 4 slots are used

---

## 🛠️ Hardware Requirements

| Component | Quantity |
|---|---|
| Arduino Uno / Nano | 1 |
| DS3231 RTC Module | 1 |
| SG90 Servo Motor | 1 |
| 16×2 I2C LCD (address 0x27) | 1 |
| Buzzer (5V) | 1 |
| Push Button | 1 |
| Pill Dispenser Box (4 slots) | 1 |
| Jumper Wires | As needed |
| Breadboard / PCB | 1 |
| Power Supply (5V) | 1 |

---

## 🔌 Circuit Connections

### DS3231 RTC → Arduino

| RTC Pin | Arduino Pin |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

### I2C LCD → Arduino

| LCD Pin | Arduino Pin |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

### Other Components → Arduino

| Component | Arduino Pin |
|---|---|
| Servo Signal | Pin 9 |
| Buzzer | Pin 8 |
| Push Button | Pin 7 |

> The RTC and LCD share the same I2C bus (SDA/SCL). Both can be connected in parallel on A4 and A5.

---

## 💻 Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (v1.8+ or v2.x)
- Libraries (install via Arduino Library Manager):
  - `RTClib` by Adafruit
  - `LiquidCrystal_I2C` by Frank de Brabander
  - `Servo` (built-in)
  - `Wire` (built-in)

---

## 🚀 Getting Started

### 1. Clone the Repository

git clone https://github.com/indubumesh04-beep/Smart_pill_dispenser_and_reminder.git
cd Smart_pill_dispenser_and_reminder

### 2. Install Required Libraries

In Arduino IDE: Sketch → Include Library → Manage Libraries

Search and install:
- RTClib
- LiquidCrystal_I2C

### 3. Set Your Medication Times

In small_pill_dispenser.ino, update the alarm times:

int alarmHours[4]   = {9, 13, 18, 21};
int alarmMinutes[4] = {0,  0,  0,  0};

### 4. Set Servo Angles for Each Slot

Adjust angles to match your physical dispenser compartments:

int slotAngles[4] = {45, 90, 135, 180};

### 5. Upload and Run

- Connect Arduino via USB
- Select the correct Board and Port in Arduino IDE
- Click Upload
- The RTC auto-syncs to your computer time on first upload

---

## 📋 How It Works

Power ON
   │
   ▼
RTC syncs time → LCD shows current time + next alarm
   │
   ▼
Loop: Check current time every 200ms
   │
   ├── Time matches alarm? ──YES──► Servo rotates to correct slot
   │                                       │
   │                               Buzzer starts beeping
   │                                       │
   │                               LCD shows "Take Medicine! Slot: X"
   │                                       │
   │                               Wait for button press...
   │                                       │
   │                               Button pressed → Buzzer stops
   │                                       │
   │                               LCD shows "Alarm Stopped"
   │                                       │
   │                         (After Slot 4 → Servo resets to 0°)
   │
   └── No match → Continue displaying time and next alarm

---

## ⚙️ Configuration

| Parameter | Location in Code | Default |
|---|---|---|
| Alarm Times | alarmHours[] / alarmMinutes[] | 9:41, 9:42, 9:43, 9:44 |
| Servo Slot Angles | slotAngles[] | 45°, 90°, 135°, 180° |
| Servo Pin | servoPin | Pin 9 |
| Buzzer Pin | buzzerPin | Pin 8 |
| Button Pin | buttonPin | Pin 7 |
| LCD I2C Address | LiquidCrystal_I2C lcd(0x27,...) | 0x27 |

> Note: If your LCD doesn't turn on, try changing 0x27 to 0x3F in the code.

---

## 📁 Project Structure

Smart_pill_dispenser_and_reminder/
│
└── small_pill_dispenser.ino    # Main Arduino sketch

---

## 🔮 Future Enhancements

- [ ] Add GSM module to send SMS alerts to caretaker if alarm is not acknowledged
- [ ] Support more than 4 daily slots
- [ ] Add EEPROM storage so alarm times survive power cuts
- [ ] Mobile app to set alarm times wirelessly via Bluetooth
- [ ] Add a missed-dose counter and weekly log

---

## 🧑‍💻 Author

**Indubumesh**
- GitHub: [@indubumesh04-beep](https://github.com/indubumesh04-beep)

---

## 📄 License

This project is open source and available under the MIT License.

---

## 🙏 Acknowledgements

- RTClib by Adafruit
- LiquidCrystal_I2C Library by Frank de Brabander
- Arduino Community for documentation and support
