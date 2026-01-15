#include <Arduino.h>
#include "leds.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include "wifi_credentials.h"
#include "BasicOTA.hpp"
#include "ArduinoJson.h"
#include "ESPRandom.h"
#include <Preferences.h>

static const char *LOG_TAG = "Main";

// WiFi
const char *ssid = WIFI_SSID;
const char *password = WIFI_PASSWORD;

// MQTT Broker
const char *mqtt_broker = BROKER_IP;
const char *search_topic = "smee/search";
const char *heartbeat_topic = "smee/heartbeat";

const int mqtt_port = 1883;

Preferences flash;
String uuidS = "";

WiFiClient espClient;
PubSubClient client(espClient);

frameLeds myFrameLeds;

BasicOTA OTA = BasicOTA(&myFrameLeds.ledTaskHandle);

void callback(char *topic, byte *payload, unsigned int length)
{
  std::string payload_s((char *)payload, (size_t)length);

  ESP_LOGI(LOG_TAG, "Message arrived in topic: %s", topic);

  ESP_LOGI(LOG_TAG, "Message is: %s", payload_s.c_str());

  if (strcmp(topic, search_topic) == 0)
  {
    JsonDocument doc;

    DeserializationError error = deserializeJson(doc, payload_s);

    if (error)
    {
      ESP_LOGE(LOG_TAG, "deserializeJson() failed: %s", error.c_str());
      return;
    }
    else
    {

      int x = doc["x"]; // -1
      int y = doc["y"]; // -1

      x = x - 1;
      y = y - 1;

      ESP_LOGI(LOG_TAG, "Position received: %i,%i", x, y);
        if(x==-2 and y==-2)
      {
        ESP_LOGE(LOG_TAG, "Showing error!");

      }
      else if (x < 0 || y < 0)
      {
        ESP_LOGE(LOG_TAG, "Invalid position!");
        return;
      }
     
      frameLeds::led_queue_message mess = {
          .x = x,
          .y = y};
      xQueueSend(myFrameLeds.led_command_queue, &mess, 1000 / portTICK_PERIOD_MS);
    }
  }
};

void reconnect()
{
  // Loop until we're reconnected
   long  act_time = millis();
   static long  dest_time = 0;

  if (!client.connected() && act_time >= dest_time)
  {
    ESP_LOGI(LOG_TAG, "Attempting MQTT connection...");
    // Attempt to connect

    if (client.connect(String("esp32-SMEE-client" + uuidS.substring(uuidS.length() - 4)).c_str()))
    {
      ESP_LOGI(LOG_TAG, "connected");
      // Once connected resubscribe
      client.subscribe(search_topic);
    }
    else
    {
      ESP_LOGI(LOG_TAG, "failed, rc=%i try again in 5 seconds", client.state());
      // Wait 5 seconds before retrying
      dest_time = act_time+5000;    }
  }
}

unsigned long act_time = millis();
unsigned long dest_time{0};

void sendHeartBeat()
{

  JsonDocument doc;

  doc["Heartbeat"]["device"] = "SMEE";
  doc["Heartbeat"]["uuid"] = uuidS;
  doc["Heartbeat"]["ip"] = WiFi.localIP().toString();


  std::string hb;
  serializeJson(doc, hb);

  client.publish("smee/heartbeat", hb.c_str());

  dest_time = act_time + 2000;
}

void setup()
{

  flash.begin("UUID", false);

  uuidS = flash.getString("uuid", "");
  if (uuidS.equals(""))

  {
    uint8_t uuid_array[16];
    ESPRandom::uuid4(uuid_array);
    uuidS = ESPRandom::uuidToString(uuid_array);
    flash.putString("uuid", uuidS);
  }

  flash.end();

  // Set software serial baud to 115200;
  Serial.begin(115200);

  // put your setup code here, to run once:
  myFrameLeds.begin();
  myFrameLeds.setupLEDS();

  // Connecting to a Wi-Fi network
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    ESP_LOGI(LOG_TAG, "Connecting to WiFi..");
  }

  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);

  OTA.begin();
  // OTA.task = myFrameLeds.ledTaskHandle;
}

void loop()
{
  // put your main code here, to run repeatedly:

  act_time = millis();

  if (!client.connected())
    reconnect();

  client.loop();
  OTA.handle();

  if (act_time >= dest_time)
    sendHeartBeat();

  vTaskDelay(1);
}
