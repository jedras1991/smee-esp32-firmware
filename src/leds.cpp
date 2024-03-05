#include "leds.h"

static const char *LOG_TAG = "frameLEDs";


frameLeds::frameLeds(){

        ESP_LOGI(LOG_TAG, "Frame Leds Object crated");


};

void frameLeds::begin(){


 BaseType_t rV = xTaskCreatePinnedToCore(ledTask, 
 "LedTask",
  1024 * 4, 
  this, 
  1, 
  &ledTaskHandle,
   ARDUINO_RUNNING_CORE);

  if (rV != pdPASS)
    {
        ESP_LOGI(LOG_TAG, "Task not created");
    }
    ESP_LOGI(LOG_TAG, "Task created");
}    


void frameLeds::ledTask(void *parameter){

frameLeds* obj = (frameLeds*)parameter;

obj->ledLoop();
}


void frameLeds::ledLoop(){
vTaskDelay(100);

while(1){
// ESP_LOGI(LOG_TAG,"Led loop running");
// vTaskDelay(100);


 for(int dot = 0; dot < NUM_LEDS_TOP_STRIP; dot++) { 
            top_strip[dot] = CRGB::DarkGoldenrod;
            FastLED.show();
            // clear this led for the next time around the loop
            top_strip[dot] = CRGB::Black;
            delay(30);
        }



} ;
   
}

void frameLeds::setupLEDS(void){
    
        FastLED.addLeds<NEOPIXEL, DATA_PIN_TOP_STRIP>(top_strip, NUM_LEDS_TOP_STRIP);
        FastLED.addLeds<NEOPIXEL, DATA_PIN_BOT_STRIP>(bot_strip, NUM_LEDS_BOT_STRIP);
        FastLED.addLeds<NEOPIXEL, DATA_PIN_LEFT_STRIP>(left_strip, NUM_LEDS_LEFT_STRIP);
        FastLED.addLeds<NEOPIXEL, DATA_PIN_RIGHT_STRIP>(right_strip, NUM_LEDS_RIGHT_STRIP);

}


void frameLeds::setTopBox(unsigned int x, CRGB color){
 for(auto led:top_box_row[x])
    top_strip[led] = color;

}

void frameLeds::setBotBox(unsigned int x, CRGB color){
 for(auto led:bot_box_row[x])
    bot_strip[led] = color;

}

void frameLeds::setLeftBox(unsigned int y, CRGB color){
 for(auto led:left_box_column[y])
    left_strip[led] = color;

}

void frameLeds::setRightBox(unsigned int y, CRGB color){
 for(auto led:right_box_column[y])
    right_strip[led] = color;

}