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
                                            1024 * 8,
                                            this,
                                            1,
                                            &ledTaskHandle,
                                            ARDUINO_RUNNING_CORE);

    if (rV != pdPASS)
    {
        ESP_LOGI(LOG_TAG, "Task not created");
    }
    ESP_LOGI(LOG_TAG, "Task created");
    ESP_LOGI(LOG_TAG, "Task handle is: %s ", ledTaskHandle == NULL ? "NULL" : "NOT NULL");
}

void frameLeds::ledTask(void *parameter)
{

    frameLeds *obj = (frameLeds *)parameter;

    obj->ledLoop();
}

void frameLeds::ledLoop()
{

    for (auto &vec : right_box_column)
    {
        for (auto &i : vec)
        {
            i += 1;
            ESP_LOGD(LOG_TAG, "Index: %i", i);
        }
    }

    vTaskDelay(100);
    for (int i = 0; i < NUM_BOXES_HOR; i++)
    {
        for (int j = 0; j < NUM_BOXES_VER; j++)
            setBox(i, j, CRGB::Black);
    }
    FastLED.show();

    unsigned long dest_time{0};
    unsigned long heatrbeat_dest_time {0};
    int last_x, last_y;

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

        unsigned long act_time = millis();
        led_queue_message led_queue_mess;
        if (xQueueReceive(led_command_queue, &led_queue_mess, 10) == pdTRUE)
        {
            if (led_queue_mess.x == 100 && led_queue_mess.y == 100) //Lught UP!
            {
                for (int i = 0; i < NUM_BOXES_HOR; i++)
                {
                    for (int j = 0; j < NUM_BOXES_VER; j++)
                        setBox(i, j, CRGB::White);
                }
                FastLED.show();
                litUp = true;
            }
            else if (led_queue_mess.x == -2 and led_queue_mess.y == -2) // Xb=-1 Yb=-1 -> element not found ->error
            {

                for (int k = 0; k < ERROR_BLINK_COUNT; k++)
                {

                    for (int i = 0; i < NUM_BOXES_HOR; i++)
                    {
                        for (int j = 0; j < NUM_BOXES_VER; j++)
                            setBox(i, j, CRGB::Red);
                    }
                    FastLED.show();

                    vTaskDelay(ERROR_ON_TIME_MS);

                    for (int i = 0; i < NUM_BOXES_HOR; i++)
                    {
                        for (int j = 0; j < NUM_BOXES_VER; j++)
                            setBox(i, j, CRGB::Black);
                    }
                    FastLED.show();
                    vTaskDelay(ERROR_OFF_TIME_MS);
                }
            }
            else //show nornal box
            {
                for (int i = 0; i < NUM_BOXES_HOR; i++)
                {
                    for (int j = 0; j < NUM_BOXES_VER; j++)
                        setBox(i, j, CRGB::Black);
                }
                FastLED.show();
                CRGB color;
                int id = led_queue_mess.y % 3;

                switch (id)
                {
                case 0:
                    color = CRGB(255, 0, 76);
                    break;
                case 1:
                    color = CRGB(255, 64, 0);
                    break;
                case 2:
                    color = CRGB(109, 247, 59);
                    break;
                default:
                    color = CRGB::Red;
                }

                setBox(led_queue_mess.x, led_queue_mess.y, color);
                FastLED.show();
                dest_time = act_time + search_time;
                litUp = true;

                last_x = led_queue_mess.x;
                last_y = led_queue_mess.y;
            }
        }

        if ((!litUp)  && (act_time>=heatrbeat_dest_time))
        {   heatrbeat_dest_time = act_time + heartbeat_period;
            ESP_LOGI(LOG_TAG, "Showing heartbeat!");
          
            for(int i=0; i< top_row.box_chain.size();i++) // uzyc iteratora
            {
            
            setChain(top_row,i,CRGB::LawnGreen);
                    FastLED.show();

            vTaskDelay(10);
            setChain(top_row,i,CRGB::Black);
                    FastLED.show();

            }
            

        }


        if (act_time >= dest_time)
        {
            setBox(last_x, last_y, CRGB::Black);
            FastLED.show();
                            litUp = false;

        }
        vTaskDelay(10);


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
    if (p > (box.box_chain.size() - 1) || p < 0)
        return;
    for (auto led : box.box_chain.at(p))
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
