#include <WiFiNINA.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT11
#define VIBRATION_PIN 3
#define SOUND_PIN A0
#define GAS_PIN A1

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

const char* mqttServer = "172.20.10.4";
const int mqttPort = 1883;
const char* mqttTopic = "factory/machine1/data";
const char* clientId = "ArduinoMachine1";

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);
DHT dht(DHTPIN, DHTTYPE);

void connectToWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  int status = WL_IDLE_STATUS;
  while (status != WL_CONNECTED) {
    status = WiFi.begin(ssid, pass);
    Serial.print(".");
    delay(3000);
  }
  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("Arduino IP address: ");
  Serial.println(WiFi.localIP());
}

void connectToMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("Connecting to MQTT broker... ");
    if (mqttClient.connect(clientId)) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, state = ");
      Serial.println(mqttClient.state());
      delay(3000);
    }
  }
}

String createJsonMessage(float temperature, float humidity, int vibration, int soundValue, int gasValue, String statusText) {
  String message = "{";
  message += "\"machine\":\"machine1\",";
  message += "\"temperature\":" + String(temperature, 1) + ",";
  message += "\"humidity\":" + String(humidity, 1) + ",";
  message += "\"vibration\":" + String(vibration) + ",";
  message += "\"sound\":" + String(soundValue) + ",";
  message += "\"gas\":" + String(gasValue) + ",";
  message += "\"status\":\"" + statusText + "\"";
  message += "}";
  return message;
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  dht.begin();
  pinMode(VIBRATION_PIN, INPUT);
  connectToWiFi();
  mqttClient.setServer(mqttServer, mqttPort);
  connectToMQTT();
  Serial.println("Machine 1 sensor node started");
}

void loop() {
  if (!mqttClient.connected()) connectToMQTT();
  mqttClient.loop();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int vibrationValue = digitalRead(VIBRATION_PIN);
  int soundValue = analogRead(SOUND_PIN);
  int gasValue = analogRead(GAS_PIN);

  if (isnan(temperature) || isnan(humidity)) {
    temperature = -1;
    humidity = -1;
  }

  bool warning = false;
  if (temperature > 35) warning = true;
  if (vibrationValue == 1) warning = true;
  if (soundValue > 700) warning = true;
  if (gasValue > 600) warning = true;

  String statusText = warning ? "WARNING" : "NORMAL";
  String jsonMessage = createJsonMessage(temperature, humidity, vibrationValue, soundValue, gasValue, statusText);

  mqttClient.publish(mqttTopic, jsonMessage.c_str());
  Serial.println("Published MQTT message:");
  Serial.println(jsonMessage);
  Serial.println();

  delay(3000);
}
