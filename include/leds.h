#include <Arduino.h>
#include "FastLED.h"
#include <vector>

#define NUM_BOXES_HOR 50
#define NUM_BOXES_VER 15

#define NUM_LEDS_TOP_STRIP 150
#define DATA_PIN_TOP_STRIP 

CRGB top_strip[NUM_LEDS_TOP_STRIP];
std::vector<std::vector<unsigned int>> top_box_row{{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};
 


#define NUM_LEDS_BOT_STRIP 150
#define DATA_PIN_BOT_STRIP 6
CRGB bot_strip[NUM_LEDS_BOT_STRIP];
std::vector<std::vector<unsigned int>> bot_box_row{{0,1},{2,3},{4,5},{6,7},{8,9},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0},{0,0}};


#define NUM_LEDS_LEFT_STRIP 150
#define DATA_PIN_LEFT_STRIP 7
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
#define DATA_PIN_RIGHT_STRIP 8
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



void setupLEDS(void){
        FastLED.addLeds<NEOPIXEL, DATA_PIN_TOP_STRIP>(top_strip, NUM_LEDS_TOP_STRIP);
        FastLED.addLeds<NEOPIXEL, DATA_PIN_BOT_STRIP>(bot_strip, NUM_LEDS_BOT_STRIP);
        FastLED.addLeds<NEOPIXEL, DATA_PIN_LEFT_STRIP>(left_strip, NUM_LEDS_LEFT_STRIP);
        FastLED.addLeds<NEOPIXEL, DATA_PIN_RIGHT_STRIP>(right_strip, NUM_LEDS_RIGHT_STRIP);

}


void setTopBox(unsigned int x, CRGB color){
 for(auto led:top_box_row[x])
    top_strip[led] = color;

}

void setBotBox(unsigned int x, CRGB color){
 for(auto led:bot_box_row[x])
    bot_strip[led] = color;

}

void setLeftBox(unsigned int y, CRGB color){
 for(auto led:left_box_column[y])
    left_strip[led] = color;

}

void setRightBox(unsigned int y, CRGB color){
 for(auto led:right_box_column[y])
    right_strip[led] = color;

}



void indicateTop(unsigned int x){
   

}



void indicateHorizontal(unsigned int x){

    indciateTop(x);
    indicateBot(x);


}