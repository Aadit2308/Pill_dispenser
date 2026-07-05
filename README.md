# 💊 Smart Medicine Dispenser using ESP32, RFID & Firebase

An IoT-based smart medicine dispensing system that authenticates patients using RFID cards, retrieves medication schedules from Firebase Realtime Database, and automatically dispenses medicine at the scheduled time using a servo motor.

---

## 📖 Overview

This project is designed for hospitals, clinics, and assisted living facilities to automate medicine dispensing. Each patient is assigned an RFID card linked to a hospital bed. When the RFID card is scanned, the ESP32 retrieves the patient's medication details from Firebase, records the medication event, and dispenses medicine if the current time matches the scheduled dosage time.

---

## ✨ Features

* 🔖 RFID-based patient identification
* 🌐 Wi-Fi connectivity using ESP32
* ☁ Firebase Realtime Database integration
* ⏰ Automatic NTP time synchronization
* 💊 Scheduled medicine dispensing
* ⚙ Servo motor-controlled medicine release
* 📝 Automatic dosage logging
* 📅 Records last scan timestamp
* 👨‍⚕ Displays patient and medication details on Serial Monitor

---

## 🛠 Hardware Requirements

| Component                | Quantity    |
| ------------------------ | ----------- |
| ESP32 Development Board  | 1           |
| MFRC522 RFID Reader      | 1           |
| RFID Cards/Tags          | 4 or more   |
| Servo Motor (SG90/MG90S) | 1           |
| Jumper Wires             | As required |
| Breadboard               | 1           |
| 5V Power Supply          | 1           |

---

## 🔌 Pin Configuration

### MFRC522 RFID Reader

| MFRC522 Pin | ESP32 Pin |
| ----------- | --------- |
| SDA (SS)    | GPIO5     |
| SCK         | GPIO18    |
| MOSI        | GPIO23    |
| MISO        | GPIO19    |
| RST         | GPIO22    |
| VCC         | 3.3V      |
| GND         | GND       |

---

### Servo Motor

| Servo Pin | ESP32 Pin |
| --------- | --------- |
| Signal    | GPIO13    |
| VCC       | 5V        |
| GND       | GND       |

> **Note:** Use an external 5V power supply for the servo motor if required. Avoid powering it directly from the ESP32 when under load.

---

## 📦 Libraries Used

Install the following libraries using the Arduino Library Manager:

* SPI
* MFRC522
* WiFi
* HTTPClient
* ArduinoJson
* ESP32Servo

---

## ☁ Firebase Database Structure

```json
{
  "patients": {
    "patient_id": {
      "name": "John Doe",
      "bed": "1",
      "dosage_received": false,
      "last_scanned": "",
      "dosages": [
        {
          "name": "Paracetamol",
          "dose": "500mg",
          "freq": "13:35",
          "start": "2025-01-01",
          "dur": "5 Days"
        }
      ]
    }
  }
}
```

---

## 🚀 Working Principle

1. ESP32 connects to the configured Wi-Fi network.
2. System synchronizes time using an NTP server.
3. User scans an RFID card.
4. RFID UID is mapped to a patient bed number.
5. ESP32 downloads patient information from Firebase.
6. Medication schedule is retrieved.
7. Current time is compared with the scheduled dosage time.
8. If both times match:

   * Servo motor rotates to dispense medicine.
   * Servo returns to the home position.
9. Firebase is updated with:

   * `dosage_received = true`
   * Current timestamp (`last_scanned`)

---

## 🔄 Workflow

```text
Power ON
     │
     ▼
Connect to Wi-Fi
     │
     ▼
Synchronize Time
     │
     ▼
Wait for RFID Scan
     │
     ▼
Read RFID UID
     │
     ▼
Identify Patient Bed
     │
     ▼
Fetch Patient Data from Firebase
     │
     ▼
Compare Current Time with Schedule
     │
 ┌───┴──────────────┐
 │                  │
 │ Time Matches     │ Time Doesn't Match
 ▼                  ▼
Dispense Medicine   Wait
 │
 ▼
Update Firebase
```

---

## 🪪 RFID Mapping

Example mapping used in the project:

| RFID UID | Bed Number |
| -------- | ---------- |
| D3C5BB12 | Bed 1      |
| 6273F55C | Bed 2      |
| C3232910 | Bed 3      |
| 93985C10 | Bed 4      |

Additional RFID cards can be added by extending the UID mapping in the source code.

---

## 📋 Serial Monitor Output

Example:

```text
WiFi Connected

Time synced: 2025-04-15 13:34:50

Scan RFID Card...

===== PATIENT =====

Name: John Doe

Bed: 1

Medicine: Paracetamol

Dose: 500mg

Schedule: 13:35

Start Date: 2025-04-15

Duration: 5 Days

===================

Current Time: 13:35

Schedule Time: 13:35

>>> TIME MATCH!

Dispensing medicine...

Firebase updated
```

---

## 📂 Project Structure

```text
Smart-Medicine-Dispenser/
│
├── SmartMedicineDispenser.ino
├── README.md


```

---

## 🔮 Future Improvements

* OLED/LCD display for patient information
* Buzzer and LED status indicators
* Multiple medicine compartments
* Fingerprint authentication
* Mobile application for caregivers
* SMS or email notifications
* QR code patient identification
* Missed dosage alerts
* Voice assistance
* Cloud dashboard for hospital monitoring

---

## ⚠ Limitations

* Requires a stable Wi-Fi connection.
* Depends on Firebase availability.
* Dispenses only one scheduled medicine at a time.
* RFID UID mapping is currently hardcoded.
* No verification that medicine was actually collected after dispensing.

---

## 📄 License

This project is released under the MIT License.

---

## 👨‍💻 Author

**Aadit**

If you found this project useful, consider giving the repository a ⭐ on GitHub.
