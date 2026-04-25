#ifndef DISPLAY_H
#define DISPLAY_H
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include "DataTypes.h"

class Display
{
private:
    static const uint8_t SCREEN_WIDTH = 128;
    static const uint8_t SCREEN_HEIGHT = 64;
    const int8_t DISPLAY_RESET;
    const int8_t SCREEN_ADDRESS;
    Adafruit_SSD1306 _display;

    const unsigned char* getWeatherIcon(const String& description);

public:
    Display(const int8_t displayReset = -1, const int8_t screenAdress = 0x3C);
    void begin();
    void render(const TimeData& time, const WeatherData& weather, const String location);
    void renderLoading(const char* message);
};

#endif
