#include <Arduino.h>
#include "FastLED.h"
#include <vector>

#define LED_TASK_PRIORITY 1

class frameLeds
{

    bool litUp = false;
    unsigned long search_time {3*60*1000}; 
    unsigned long heartbeat_period {1*60*1000}; 


    static const unsigned int ERROR_ON_TIME_MS = 100;
    static const unsigned int ERROR_OFF_TIME_MS = 500;
    static const unsigned int ERROR_BLINK_COUNT = 3;


    static const unsigned int NUM_BOXES_HOR = 49;//49;
    static const unsigned int NUM_BOXES_VER = 15;

    static const unsigned int NUM_LEDS_TOP_STRIP = 116;
    static const unsigned int DATA_PIN_TOP_STRIP = 15;

    CRGB top_strip[NUM_LEDS_TOP_STRIP];
    std::vector<std::vector<unsigned int>> top_box_row{{0, 1}, {2, 3}, {5, 6}, {7,8}, {9, 10}, {12, 13}, {14, 15}, {17}, {19, 20}, {21, 22}, {24, 25}, {26, 27},{29},{31,32},{33,34},{36},{38,39},{40,41},{43,44},{45,46},{48},{50,51},{52,53},{55},{57,58},{60},{62,63},{64,65},{67},{69,70},{71,72},{74,75},{76,77},{79},{81,82},{83,84},{86,87},{88,89},{91},{93,94},{95,96},{98},{100,1001},{102,103},{105,106},{107,108},{110},{112,113},{114,115}};

    static const unsigned int NUM_LEDS_BOT_STRIP = 150;
    static const unsigned int DATA_PIN_BOT_STRIP = 13;
    CRGB bot_strip[NUM_LEDS_BOT_STRIP];
    std::vector<std::vector<unsigned int>> bot_box_row{{0, 1}, {2, 3}, {4, 5}, {6, 7}, {8, 9}, {10, 11}, {12, 13}, {14, 15}, {16, 17}, {18, 19}, {20, 21}, {22, 23},{24,25},{26,27},{28,29},{30,31},{32,33},{34,35},{36,37},{38,39},{40,41},{42,43},{44,45},{46,47},{48,49},{50,51},{52,53},{54,55},{56,57},{58,59},{60,61},{62,63},{64,65},{66,67},{68,69},{70,71},{72,73},{74,75},{76,77},{78,79},{80,81},{82,83},{84,85},{86,87},{88,89},{90,91},{92,93},{94,95},{96,97},{98,99}};

    static const unsigned int NUM_LEDS_LEFT_STRIP = 40;
    static const unsigned int DATA_PIN_LEFT_STRIP = 19;
    CRGB left_strip[NUM_LEDS_LEFT_STRIP];
    std::vector<std::vector<unsigned int>> left_box_column{{0, 1},
                                                           {2,3,4},
                                                           {5,6},
                                                           {8,9},
                                                           {10,11,12},
                                                           {13,14,15},
                                                           {16,17},
                                                           {19,20},
                                                           {21,22,23},
                                                           {24,25,26},
                                                           {27,28},
                                                           {30,31},
                                                           {33,34},
                                                           {35,36},
                                                           {38,39}};

    static const unsigned int NUM_LEDS_RIGHT_STRIP = 41;
    static const unsigned int DATA_PIN_RIGHT_STRIP = 17;
    CRGB right_strip[NUM_LEDS_RIGHT_STRIP];
    std::vector<std::vector<unsigned int>> right_box_column{{0, 1},
                                                            {2, 3,4},
                                                            {5,6,7},
                                                            {8,9},
                                                            {11,12},
                                                            {13,14},
                                                            {15,16,17},
                                                            {18,19,20},
                                                            {21,22},
                                                            {24,25},
                                                            {26,27,28},
                                                            {29,30,31},
                                                            {32,33},
                                                            {35,36},
                                                            {37,38,39}};

    static const unsigned int NUM_LEDS_MID_STRIP = 20;
    static const unsigned int DATA_PIN_MID_STRIP = 16;
    CRGB mid_strip[NUM_LEDS_MID_STRIP];
    std::vector<std::vector<unsigned int>> mid_box_column{{0},
                                                          {1},
                                                          {3},
                                                          {4},
                                                          {5, 6},
                                                          {7},
                                                          {8},
                                                          {9,10},
                                                          {11},
                                                          {12},
                                                          {13,14},
                                                          {15},
                                                          {16},
                                                          {18},
                                                          {19}};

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
        .data_pin = DATA_PIN_RIGHT_STRIP,
        .num_leds = NUM_LEDS_RIGHT_STRIP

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
    xTaskHandle ledTaskHandle = NULL;

    void begin();
    void setupLEDS(void);

};