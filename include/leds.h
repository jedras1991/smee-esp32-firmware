#include <Arduino.h>
#include "FastLED.h"
#include <vector>



#define LED_TASK_PRIORITY 1



class frameLeds{
public:
frameLeds();
xTaskHandle ledTaskHandle;

static void ledTask(void *parameter);
void ledLoop();
void begin();

#define NUM_BOXES_HOR 50
#define NUM_BOXES_VER 15

#define NUM_LEDS_TOP_STRIP 24
#define DATA_PIN_TOP_STRIP 15

CRGB top_strip[NUM_LEDS_TOP_STRIP];
std::vector<std::vector<unsigned int>> top_box_row{{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};
 


#define NUM_LEDS_BOT_STRIP 150
#define DATA_PIN_BOT_STRIP 13
CRGB bot_strip[NUM_LEDS_BOT_STRIP];
std::vector<std::vector<unsigned int>> bot_box_row{{0,1},{2,3},{4,5},{6,7},{8,9},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};


#define NUM_LEDS_LEFT_STRIP 150
#define DATA_PIN_LEFT_STRIP 14
CRGB left_strip[NUM_LEDS_LEFT_STRIP];
std::vector<std::vector<unsigned int>> left_box_column{{0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0}};

#define NUM_LEDS_RIGHT_STRIP 150
#define DATA_PIN_RIGHT_STRIP 12
CRGB right_strip[NUM_LEDS_RIGHT_STRIP];
std::vector<std::vector<unsigned int>> right_box_column{{0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0},
                                                        {0,0}};



void setupLEDS(void);
void setTopBox(unsigned int x, CRGB color);

void setBotBox(unsigned int x, CRGB color);

void setLeftBox(unsigned int y, CRGB color);

void setRightBox(unsigned int y, CRGB color);


void indicateTop(unsigned int x);

void indicateBot(unsigned int x);

void indicateLeft(unsigned int y);

void indicateRight(unsigned int y);

void indicateHorizontal(unsigned int x);

void indicateVertical(unsigned int y);

void indicateBox(unsigned int x, unsigned int y);

};