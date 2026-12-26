#include <Arduino.h>
#include <WiFi.h>
#define MQTT_MAX_PACKET_SIZE 512 // Add this for larger JSON payloads
#include <PubSubClient.h> // Add MQTT library
#include "mqtt.h"
#include "espnow.h"


// BWI WiFi credentials
static const char* ssid = "BWI_MicroTik";
static const char* password = "12345678";

// Static IP configuration
IPAddress local_IP(192, 168, 88, 52), gateway(192, 168, 88, 1), subnet(255, 255, 255, 0);
IPAddress primaryDNS(192, 168, 88, 1), secondaryDNS(1, 1, 1, 1);



// MQTT configuration
const char* mqtt_server = "bmq.gimmbh.com";
// const char* mqtt_server = "10.53.77.147";
// const char* mqtt_server = "93.240.37.92";
const int mqtt_port = 1883;
const char* mqtt_user = "lorMQTT";
const char* mqtt_pass = "l0rHBQND";
const char* mqtt_client_id = "M5Stack_Balloon";
const char* mqtt_topic = "balloon/readings";
const unsigned long mqtt_publish_interval = 5000; // Publish every 5 seconds


WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

// Variables for MQTT timing
unsigned long lastMqttPublish = 0;


// Reconnect to MQTT broker
void mqttReconnect() {
  while (!mqttClient.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (mqttClient.connect(mqtt_client_id, mqtt_user, mqtt_pass)) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

String generateJsonData() {
  // Format date/time as ISO 8601
  char dateTimeStr[20];
  snprintf(dateTimeStr, sizeof(dateTimeStr), "20%02d-%02d-%02dT%02d:%02d:%02d",
          gps_year, gps_mon, gps_day, gps_std, gps_min, gps_sek);

  String json = "{";
  json += "\"runtime\":" + String(runtime) + ",";
  json += "\"gpsDateTime\":\"" + String(dateTimeStr) + "\","; // e.g., "2025-05-28T08:02:27"
  json += "\"Lat_deg\":" + String(gps_koord_lat_grd, 5) + ",";
  json += "\"Lon_deg\":" + String(gps_koord_long_grd, 5) + ",";
  json += "\"HDG_deg\":" + String(gps_track_angle) + ",";
  json += "\"GS_kt\":" + String(gps_speed) + ",";
  json += "\"GPS_Alt_m\":" + String(gps_altitude) + ",";
  json += "\"Baro_Alt_m\":" + String(alt) + ",";
  // json += "\"Baro_Alt_ft\":" + String(alt_feet) + ",";
  json += "\"KalF_vSpeed\":" + String(vario) + ",";
  json += "\"KalF_Acc\":" + String(a_baro, 3) + ",";
  // json += "\"Envelope_Temp\":" + String(ruuvi_BTemp) + ",";
  json += "\"Atm_Temp\":" + String(ruuvi_Temp) + ",";
  json += "\"Atm_Hum\":" + String(ruuvi_Hum); // No trailing comma
  json += "}";
  return json;
}


void init_mqtt() {
  // Static IP configuration (must come before WiFi.begin):
  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP config failed");
  }
  // Connect to WiFi
  WiFi.mode(WIFI_MODE_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");
  // Wait up to 10 seconds
  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    Serial.print('.');
    delay(500);
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFailed to connect to Wi-Fi");
    return;
  }

  // Now we're connected, you can safely print the real IP
  IPAddress ip = WiFi.localIP();
  Serial.println( ip.toString());

  // Initialize MQTT
  mqttClient.setServer(mqtt_server, mqtt_port);
  // mqttReconnect();
}

// Periodic MQTT publishing (call this in loop())
// This function will publish the JSON data to the MQTT broker
// every mqtt_publish_interval milliseconds
void mqttLoop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected, reconnecting...");
    WiFi.reconnect();
    delay(5000);
    return;
  }
  if (!mqttClient.connected()) {
        mqttReconnect();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastMqttPublish >= mqtt_publish_interval) {
    String json = generateJsonData();
    if (mqttClient.publish(mqtt_topic, json.c_str())) {
      Serial.println("MQTT published to " + String(mqtt_topic));
    } else {
      Serial.println("MQTT publish failed");
    }
    lastMqttPublish = now;
  }
}