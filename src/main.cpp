#include <Arduino.h>
#include "leds.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include "wifi_credentials.h"
// WiFi
const char *ssid = WIFI_SSID; // Enter your WiFi name
const char *password = WIFI_PASSWORD;  // Enter WiFi password

// MQTT Broker
const char *mqtt_broker = "10.0.0.164";
const char *topic = "SMEE/indicate";
const char *mqtt_username = "emqx";
const char *mqtt_password = "public";
const int mqtt_port = 1883;


WiFiClient espClient;
PubSubClient client(espClient);


frameLeds myFrameLeds;

void setup() {
  // Set software serial baud to 115200;

  // put your setup code here, to run once:
  myFrameLeds.begin();
  myFrameLeds.setupLEDS();
 
Serial.begin(115200);
// Connecting to a Wi-Fi network
WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi..");
}


 client.setServer(mqtt_broker, mqtt_port);
client.setCallback(callback);
while (!client.connected()) {
    String client_id = "esp32-SMEE-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public MQTT broker\n", client_id.c_str());
    if (client.connect(client_id.c_str()) {
        Serial.println("MQTT broker connected");
    } else {
        Serial.print("failed with state ");
        Serial.print(client.state());
        delay(2000);
    }
}

}

void loop() {
  // put your main code here, to run repeatedly:
}

