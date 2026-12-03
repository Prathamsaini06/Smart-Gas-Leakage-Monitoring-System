#include "../secrets.h"

#define BLYNK_TEMPLATE_ID ""
#define BLYNK_TEMPLATE_NAME "Smart Gas and Temp Monitor"
#define BLYNK_AUTH_TOKEN SECRET_BLYNK_AUTH_TOKEN

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// ---------- PIN CONFIGURATION ----------
#define MQ2_PIN       34
#define DHT_PIN       4
#define DHT_TYPE      DHT22

#define GREEN_LED     19
#define RED_LED       18
#define BUZZER_PIN    26

// ---------- GAS THRESHOLDS ----------

#define GAS_THRESHOLD       1800
#define GAS_RESET_THRESHOLD 1600

// ---------- TEMPERATURE THRESHOLDS ----------
#define TEMP_THRESHOLD      40.0
#define TEMP_RESET          38.0

// ---------- OBJECTS ----------
DHT dht(DHT_PIN, DHT_TYPE);
BlynkTimer timer;

// ---------- VARIABLES ----------
int gasRaw = 0;

float temperature = 0.0;
float humidity = 0.0;

bool gasAlert = false;
bool tempAlert = false;
bool dhtValid = false;
bool buzzerMuted = false;

// ---------- SENSOR OUTPUT CONTROL ----------
void updateOutputs() {

  bool alarmActive = gasAlert || tempAlert;

  digitalWrite(RED_LED, alarmActive ? HIGH : LOW);
  digitalWrite(GREEN_LED, alarmActive ? LOW : HIGH);

  if (alarmActive && !buzzerMuted) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// ---------- GAS SENSOR ----------
void checkGas() {

  long total = 0;

  // Average 10 analog readings
  for (int i = 0; i < 10; i++) {
    total += analogRead(MQ2_PIN);
    delay(5);
  }

  gasRaw = total / 10;

  // Gas alert with hysteresis
  if (!gasAlert && gasRaw >= GAS_THRESHOLD) {

    gasAlert = true;

    Serial.println("WARNING: HIGH GAS LEVEL!");

    if (Blynk.connected()) {
      Blynk.logEvent("gas_alert", "Gas level has crossed the threshold!");
    }
  }

  else if (gasAlert && gasRaw <= GAS_RESET_THRESHOLD) {

    gasAlert = false;

    Serial.println("Gas level returned to normal.");
  }
}

// ---------- TEMPERATURE SENSOR ----------
void checkTemperature() {

  float newTemp = dht.readTemperature();
  float newHumidity = dht.readHumidity();

  if (isnan(newTemp) || isnan(newHumidity)) {

    dhtValid = false;

    Serial.println("ERROR: DHT22 sensor reading failed!");

    return;
  }

  dhtValid = true;

  temperature = newTemp;
  humidity = newHumidity;

  // Temperature alert with hysteresis
  if (!tempAlert && temperature >= TEMP_THRESHOLD) {

    tempAlert = true;

    Serial.println("WARNING: HIGH TEMPERATURE!");

    if (Blynk.connected()) {
      Blynk.logEvent(
        "temp_alert",
        "Temperature has crossed the threshold!"
      );
    }
  }

  else if (tempAlert && temperature <= TEMP_RESET) {

    tempAlert = false;

    Serial.println("Temperature returned to normal.");
  }
}

// ---------- READ ALL SENSORS ----------
void readSensors() {

  checkGas();
  checkTemperature();

  updateOutputs();

  // Serial Monitor
  Serial.println("\n----- SENSOR READINGS -----");

  Serial.print("Gas ADC: ");
  Serial.println(gasRaw);

  Serial.print("Temperature: ");
  if (dhtValid) {
    Serial.print(temperature);
    Serial.println(" C");
  } else {
    Serial.println("Sensor error");
  }

  Serial.print("Humidity: ");
  if (dhtValid) {
    Serial.print(humidity);
    Serial.println(" %");
  } else {
    Serial.println("Sensor error");
  }

  Serial.print("Gas alert: ");
  Serial.println(gasAlert ? "YES" : "NO");

  Serial.print("Temperature alert: ");
  Serial.println(tempAlert ? "YES" : "NO");

  Serial.print("Buzzer mute: ");
  Serial.println(buzzerMuted ? "ON" : "OFF");

  Serial.println("---------------------------");

  // Send readings to Blynk
  if (Blynk.connected()) {

    Blynk.virtualWrite(V0, gasRaw);

    if (dhtValid) {
      Blynk.virtualWrite(V1, temperature);
      Blynk.virtualWrite(V2, humidity);
    }

    Blynk.virtualWrite(V3, gasAlert ? 1 : 0);
    Blynk.virtualWrite(V4, tempAlert ? 1 : 0);
  }
}

// ---------- BLYNK BUZZER MUTE SWITCH ----------
BLYNK_WRITE(V5) {

  buzzerMuted = param.asInt();

  updateOutputs();

  Serial.print("Buzzer mute: ");
  Serial.println(buzzerMuted ? "ON" : "OFF");
}

// ---------- BLYNK CONNECTION ----------
BLYNK_CONNECTED() {

  Serial.println("Blynk connected!");

  // Synchronize mute switch
  Blynk.syncVirtual(V5);
}

// ---------- CONNECTION MANAGEMENT ----------
unsigned long lastWiFiAttempt = 0;
unsigned long lastBlynkAttempt = 0;

void maintainConnections() {

  unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {

    if (now - lastWiFiAttempt >= 10000) {

      lastWiFiAttempt = now;

      Serial.println("Reconnecting WiFi...");

      WiFi.begin(WIFI_SSID, WIFI_PASS);
    }

    return;
  }

  if (!Blynk.connected()) {

    if (now - lastBlynkAttempt >= 5000) {

      lastBlynkAttempt = now;

      Serial.println("Reconnecting Blynk...");

      Blynk.connect(1000);
    }
  }
}

// ---------- SETUP ----------
void setup() {

  Serial.begin(115200);

  // Output pins
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // ADC configuration
  analogReadResolution(12);
  analogSetPinAttenuation(MQ2_PIN, ADC_11db);

  // Start DHT22
  dht.begin();

  Serial.println("\nSmart Gas Monitoring System Starting...");

  // WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  // Blynk
  Blynk.config(BLYNK_AUTH_TOKEN);

  Serial.print("Connecting to WiFi");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 15000) {

    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");

    Blynk.connect(10000);

  } else {

    Serial.println("\nWiFi connection pending...");
  }

  // Read sensors every 2.5 seconds
  timer.setInterval(2500L, readSensors);

  // Check connections every second
  timer.setInterval(1000L, maintainConnections);

  // Initial sensor reading
  readSensors();

  Serial.println("System Ready!");
}

// ---------- MAIN LOOP ----------
void loop() {

  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();
  }

  timer.run();
}
