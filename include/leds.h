#include <Arduino.h>
#include "FastLED.h"
#include <vector>

#define LED_TASK_PRIORITY 1

class frameLeds
{

    static const unsigned int NUM_BOXES_HOR = 12;//49;
    static const unsigned int NUM_BOXES_VER = 15;

    static const unsigned int NUM_LEDS_TOP_STRIP = 24;
    static const unsigned int DATA_PIN_TOP_STRIP = 15;

    CRGB top_strip[NUM_LEDS_TOP_STRIP];
    std::vector<std::vector<unsigned int>> top_box_row{{0, 1}, {2, 3}, {4, 5}, {6, 7}, {8, 9}, {10, 11}, {12, 13}, {14, 15}, {16, 17}, {18, 19}, {20, 21}, {22, 23}};

    static const unsigned int NUM_LEDS_BOT_STRIP = 150;
    static const unsigned int DATA_PIN_BOT_STRIP = 13;
    CRGB bot_strip[NUM_LEDS_BOT_STRIP];
    std::vector<std::vector<unsigned int>> bot_box_row{{0, 1}, {2, 3}, {4, 5}, {6, 7}, {8, 9}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}};

    static const unsigned int NUM_LEDS_LEFT_STRIP = 150;
    static const unsigned int DATA_PIN_LEFT_STRIP = 14;
    CRGB left_strip[NUM_LEDS_LEFT_STRIP];
    std::vector<std::vector<unsigned int>> left_box_column{{0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0},
                                                           {0, 0}};

    static const unsigned int NUM_LEDS_RIGHT_STRIP = 150;
    static const unsigned int DATA_PIN_RIGHT_STRIP = 12;
    CRGB right_strip[NUM_LEDS_RIGHT_STRIP];
    std::vector<std::vector<unsigned int>> right_box_column{{0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0},
                                                            {0, 0}};

    static const unsigned int NUM_LEDS_MID_STRIP = 150;
    static const unsigned int DATA_PIN_MID_STRIP = 16;
    CRGB mid_strip[NUM_LEDS_MID_STRIP];
    std::vector<std::vector<unsigned int>> mid_box_column{{0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0},
                                                          {0, 0}};

    struct boxChain
    {
        CRGB *strip;
        std::vector<std::vector<unsigned int>> &box_chain;
        unsigned int data_pin;
        unsigned int num_leds;
    };

    boxChain top_row = {
        .strip = (CRGB *)&top_strip,
        .box_chain = top_box_row,
        .data_pin = DATA_PIN_TOP_STRIP,
        .num_leds = NUM_LEDS_TOP_STRIP

    };

    boxChain bot_row = {
        .strip = (CRGB *)&bot_strip,
        .box_chain = bot_box_row,
        .data_pin = DATA_PIN_BOT_STRIP,
        .num_leds = NUM_LEDS_BOT_STRIP

    };

    boxChain left_col = {
        .strip = (CRGB *)&left_strip,
        .box_chain = left_box_column,
        .data_pin = DATA_PIN_LEFT_STRIP,
        .num_leds = NUM_LEDS_LEFT_STRIP

    };

    boxChain right_col = {
        .strip = (CRGB *)&right_strip,
        .box_chain = right_box_column,
        .data_pin = DATA_PIN_LEFT_STRIP,
        .num_leds = NUM_LEDS_LEFT_STRIP

    };

    boxChain mid_col = {
        .strip = (CRGB *)&mid_strip,
        .box_chain = mid_box_column,
        .data_pin = DATA_PIN_MID_STRIP,
        .num_leds = NUM_LEDS_MID_STRIP

    };

    static void ledTask(void *parameter);
    void ledLoop();
    void setChain(boxChain box, unsigned int p, CRGB color);
    void setBox(unsigned int x, unsigned int y, CRGB color);






public:

QueueHandle_t led_command_queue;

 struct led_queue_message{
    int x;
    int y;
};


    frameLeds();
    xTaskHandle ledTaskHandle;

    void begin();
    void setupLEDS(void);

};