#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include <ESP32Servo.h>

#define SS_PIN 5
#define RST_PIN 22
#define SERVO_PIN 13

MFRC522 rfid(SS_PIN, RST_PIN);
Servo myServo;

const char* ssid = "aadit1234";
const char* password = "Aadit@123";
const char* firebaseURL = "https://saaksham-7599f-default-rtdb.firebaseio.com/patients.json";

String foundPatientKey = "";
String scheduleTime = "13:35:00";

String getCurrentTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "00:00";
  char buf[6];
  strftime(buf, sizeof(buf), "%H:%M", &timeinfo);
  return String(buf);
}

String getCurrentDateTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "Time unavailable";
  char buf[30];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buf);
}

void dispenseMedicine() {
  Serial.println(">>> TIME MATCH! Dispensing medicine...");
  myServo.write(90);
  delay(2000);
  myServo.write(0);
  Serial.println(">>> Servo returned to home position");
}

void fetchPatientByBed(String bedNumber) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  HTTPClient http;
  http.begin(firebaseURL);

  int httpCode = http.GET();

  if (httpCode > 0) {
    String payload = http.getString();

    DynamicJsonDocument doc(4096);
    DeserializationError error = deserializeJson(doc, payload);

    if (error) {
      Serial.print("JSON Error: ");
      Serial.println(error.c_str());
      http.end();
      return;
    }

    bool found = false;

    for (JsonPair p : doc.as<JsonObject>()) {
      JsonObject data = p.value();
      String bed = data["bed"] | "";

      if (bed == bedNumber) {
        found = true;
        foundPatientKey = p.key().c_str();
        scheduleTime = "";

        String name = data["name"] | "N/A";

        Serial.println("===== PATIENT =====");
        Serial.print("Name: ");         Serial.println(name);
        Serial.print("Bed: ");          Serial.println(bed);

        if (data.containsKey("dosages")) {
          JsonArray meds = data["dosages"];
          for (int i = 0; i < meds.size(); i++) {
            String freq = meds[i]["freq"] | "N/A";
            Serial.print("Medicine: ");  Serial.println(meds[i]["name"]  | "N/A");
            Serial.print("Dose: ");      Serial.println(meds[i]["dose"]  | "N/A");
            Serial.print("Schedule: ");  Serial.println(freq);
            Serial.print("Start Date: ");Serial.println(meds[i]["start"] | "N/A");
            Serial.print("Duration: ");  Serial.println(meds[i]["dur"]   | "N/A");
            Serial.println("---");
            if (i == 0) scheduleTime = freq;
          }
        } else {
          Serial.println("No dosage found");
        }

        Serial.println("===================");
        break;
      }
    }

    if (!found) {
      Serial.println("No patient found for bed: " + bedNumber);
      foundPatientKey = "";
    }

  } else {
    Serial.print("HTTP Error: ");
    Serial.println(httpCode);
  }

  http.end();
}

void markDosageReceived(String patientKey) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  String currentTime = getCurrentDateTime();
  Serial.print("Scan Time: ");
  Serial.println(currentTime);

  String url = "https://saaksham-7599f-default-rtdb.firebaseio.com/patients/" + patientKey + ".json";

  HTTPClient http;
  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  String body = "{\"dosage_received\": true, \"last_scanned\": \"" + currentTime + "\"}";

  int httpCode = http.PATCH(body);

  if (httpCode > 0) {
    Serial.println("Firebase updated");
  } else {
    Serial.print("PATCH Error: ");
    Serial.println(httpCode);
  }

  http.end();
}

void checkScheduleAndDispense() {
  if (scheduleTime == "" || scheduleTime == "N/A") return;

  String currentTime = getCurrentTime();
  Serial.print("Current Time: "); Serial.println(currentTime);
  Serial.print("Schedule Time: "); Serial.println(scheduleTime);

  if (currentTime == scheduleTime) {
    dispenseMedicine();
  } else {
    Serial.println("Time does not match. No dispensing.");
  }
}

void setup() {
  Serial.begin(115200);

  myServo.attach(SERVO_PIN);
  myServo.write(0);

  SPI.begin(18, 19, 23, 5);

  pinMode(RST_PIN, OUTPUT);
  digitalWrite(RST_PIN, LOW);
  delay(50);
  digitalWrite(RST_PIN, HIGH);
  delay(50);

  rfid.PCD_Init();
  rfid.PCD_AntennaOn();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");

  configTime(19800, 0, "pool.ntp.org", "time.nist.gov");
  Serial.print("Syncing time");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTime synced: " + getCurrentDateTime());
  Serial.println("Scan RFID Card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  String bedNumber = "";
  if      (uid == "D3C5BB12") bedNumber = "1";
  else if (uid == "6273F55C") bedNumber = "2";
  else if (uid == "C3232910") bedNumber = "3";
  else if (uid == "93985C10") bedNumber = "4";

  if (bedNumber != "") {
    fetchPatientByBed(bedNumber);
    if (foundPatientKey != "") {
      markDosageReceived(foundPatientKey);
      checkScheduleAndDispense();
    }
  } else {
    Serial.println("Unknown Card");
  }

  rfid.PICC_HaltA();
  delay(1000);
}