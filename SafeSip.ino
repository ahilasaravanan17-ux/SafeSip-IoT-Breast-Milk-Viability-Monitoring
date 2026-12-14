#include <Arduino.h>
#include <Wire.h>
#include "RTClib.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>

// RTC object
RTC_DS3231 rtc;

// WiFi credentials
const char* ssid     = "********";
const char* password = "********";

// Telegram bot details
String botToken = "8652179759:AAGSJxFp3uwhMjDXqc_rdIcSOqNMP8FZO9M";     // from BotFather
String chatId   = "-5142981401";        // from getUpdates

// Pins
const int analogPin   = 34;   // Thermistor ADC pin
const int BUZZER      = 25;   // Buzzer pin
const int mqAnalogPin = 32;   // MQ sensor analog output pin

// Constants
const float Vcc    = 3.3;   // ESP32 supply voltage
const float Rfixed = 4700;  // 4.7kΩ resistor

// Thermistor parameters
const float R0   = 10000;    // Resistance at 25°C
const float Tref = 298.15;   // 25°C in Kelvin
const float Beta = 3950;     // Beta coefficient

// Globals
float tempC, mqVoltage;
String status = "Safe";

// --- Telegram Function ---
void sendTelegramMessage(String message) {
  if(WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    client.setInsecure(); // skip certificate validation

    String url = "https://api.telegram.org/bot" + botToken +
                 "/sendMessage?chat_id=" + chatId +
                 "&text=" + message;

    if (client.connect("api.telegram.org", 443)) {
      client.println("GET " + url + " HTTP/1.1");
      client.println("Host: api.telegram.org");
      client.println("Connection: close");
      client.println();
      Serial.println("Telegram sent: " + message);
    } else {
      Serial.println("Telegram connection failed");
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);

  // RTC init
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); // run once, then comment

  // WiFi init
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP: " + WiFi.localIP().toString());

  // Startup message
  DateTime now = rtc.now();
  String timeStr = String(now.day()) + "/" + String(now.month()) + "/" + String(now.year()) +
                   " " + String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second());
  sendTelegramMessage("✅ SafeSip system online\nTime: " + timeStr);
}

void loop() {
  // --- Read Thermistor ---
  int samples = 10;
  long sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(analogPin);
    delay(5);
  }
  int adcValue = sum / samples;

  float voltage = (adcValue / 4095.0) * Vcc;
  float Rntc = (Rfixed * (Vcc / voltage - 1));
  float tempK = 1.0 / ((1.0 / Tref) + (1.0 / Beta) * log(Rntc / R0));
  tempC = tempK - 273.15;

  // --- Read MQ Sensor ---
  int mqValue = analogRead(mqAnalogPin);
  mqVoltage = (mqValue / 4095.0) * Vcc;

  // --- Status logic ---
  String prevStatus = status;
  if (tempC > 4 || mqVoltage > 2.0) {
    status = "Not Safe";
    digitalWrite(BUZZER, HIGH);
  } else if (tempC > 4 || mqVoltage > 1.5) {
    status = "Warning";
    digitalWrite(BUZZER, HIGH);
  } else {
    status = "Safe";
    digitalWrite(BUZZER, LOW);
  }

  // --- Send Telegram only if status changed ---
  if (status != prevStatus) {
    DateTime now = rtc.now();
    String timeStr = String(now.day()) + "/" + String(now.month()) + "/" + String(now.year()) +
                     " " + String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second());

    sendTelegramMessage("🚨 Bottle Alert: Status = " + status +
                        "\nTemp: " + String(tempC,1) + " °C" +
                        "\nMQ: " + String(mqVoltage,2) + " V" +
                        "\nTime: " + timeStr);
  }

  // Debug print
  Serial.print("Temp: "); Serial.print(tempC); Serial.print(" °C  ");
  Serial.print("MQ: "); Serial.print(mqVoltage); Serial.print(" V  ");
  Serial.print("Status: "); Serial.println(status);

  delay(1000);
}
