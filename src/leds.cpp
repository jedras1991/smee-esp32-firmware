#include "leds.h"

static const char *LOG_TAG = "frameLEDs";

frameLeds::frameLeds()

{

    ESP_LOGI(LOG_TAG, "Frame Leds Object crated");
};

void frameLeds::begin()
{



    led_command_queue = xQueueCreate(5, sizeof(led_queue_message));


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

void frameLeds::ledTask(void *parameter)
{

    frameLeds *obj = (frameLeds *)parameter;

    obj->ledLoop();
}

void frameLeds::ledLoop()
{
    vTaskDelay(100);

    while (1)
    {
        // ESP_LOGI(LOG_TAG,"Led loop running");
        // vTaskDelay(100);

        // for (int dot = 0; dot < NUM_BOXES_HOR; dot++)
        // {
        //     setChain(top_row,dot,CRGB::Indigo);
        //     FastLED.show();
        //     // clear this led for the next time around the loop
        //     setChain(top_row,dot,CRGB::Black);

        //     delay(300);
        // }


        led_queue_message led_queue_mess;
        if (xQueueReceive(led_command_queue, &led_queue_mess, 10) == pdTRUE)
            {
                setBox(led_queue_mess.x,led_queue_mess.y,CRGB::Red);
                       FastLED.show();
   vTaskDelay(3000);
                setBox(led_queue_mess.x,led_queue_mess.y,CRGB::Black);
       FastLED.show();
         
            }


    };
}

void frameLeds::setupLEDS(void)
{

    FastLED.addLeds<NEOPIXEL, DATA_PIN_TOP_STRIP>(top_strip, NUM_LEDS_TOP_STRIP);
    FastLED.addLeds<NEOPIXEL, DATA_PIN_BOT_STRIP>(bot_strip, NUM_LEDS_BOT_STRIP);
    FastLED.addLeds<NEOPIXEL, DATA_PIN_LEFT_STRIP>(left_strip, NUM_LEDS_LEFT_STRIP);
    FastLED.addLeds<NEOPIXEL, DATA_PIN_RIGHT_STRIP>(right_strip, NUM_LEDS_RIGHT_STRIP);
    FastLED.addLeds<NEOPIXEL, DATA_PIN_MID_STRIP>(mid_strip, NUM_LEDS_MID_STRIP);
}

void frameLeds::setChain(boxChain box, unsigned int p, CRGB color)
{

    for (auto led : box.box_chain[p])
        box.strip[led] = color;
}

void frameLeds::setBox(unsigned int x, unsigned int y, CRGB color)
{

    setChain(top_row, x, color);
    setChain(bot_row, x, color);
    setChain(left_col, y, color);
    setChain(right_col, y, color);
    setChain(mid_col, y, color);
}
