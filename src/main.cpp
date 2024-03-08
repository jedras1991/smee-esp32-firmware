#include <Arduino.h>
#include "leds.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include "wifi_credentials.h"
#include "BasicOTA.hpp"
#include "ArduinoJson.h"


static const char *LOG_TAG = "Main";

// WiFi
const char *ssid = WIFI_SSID; 
const char *password = WIFI_PASSWORD;  

// MQTT Broker
const char *mqtt_broker = BROKER_IP;
const char *topic = "smee/search";
const int mqtt_port = 1883;

BasicOTA OTA;

WiFiClient espClient;
PubSubClient client(espClient);


frameLeds myFrameLeds;



void callback(char *topic, byte *payload, unsigned int length) {
    std::string payload_s((char *)payload,(size_t) length);
   
    ESP_LOGI(LOG_TAG,"Message arrived in topic: %s",topic);

    ESP_LOGI(LOG_TAG,"Message is: %s",payload_s.c_str());


JsonDocument doc;

DeserializationError error = deserializeJson(doc, payload_s);

if (error) {
  ESP_LOGE(LOG_TAG, "deserializeJson() failed: %s", error.c_str());
  return;
}
else{

int x = doc["x"]; // -1
int y = doc["y"]; // -1
   
    ESP_LOGI(LOG_TAG,"Position received: %i,%i",x,y);
    frameLeds::led_queue_message mess = {
      .x = x,
      .y = y
    };
        xQueueSend(myFrameLeds.led_command_queue, &mess, 1000 / portTICK_PERIOD_MS);
        
}
};

    


void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
     ESP_LOGI(LOG_TAG,"Attempting MQTT connection...");
    // Attempt to connect
    if (client.connect("esp32-SMEE-client")) {
        ESP_LOGI(LOG_TAG,"connected");
      // Once connected resubscribe
      client.subscribe(topic);
    } else {
        ESP_LOGI(LOG_TAG,"failed, rc=%i try again in 5 seconds",client.state());
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}





void setup() {
  // Set software serial baud to 115200;
Serial.begin(115200);

  // put your setup code here, to run once:
  myFrameLeds.begin();
  myFrameLeds.setupLEDS();
 
// Connecting to a Wi-Fi network
WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
    delay(500);
   ESP_LOGI(LOG_TAG,"Connecting to WiFi..");
}


 client.setServer(mqtt_broker, mqtt_port);
client.setCallback(callback);

OTA.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  if(!client.connected())
    reconnect();

  client.loop();
    OTA.handle();
  vTaskDelay(1);
}

