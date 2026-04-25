#ifndef DATA_TYPES_H
#define DATA_TYPES_H
#include <Arduino.h>

struct TimeData {
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t day;
    uint8_t month;
    uint16_t year;
};

struct WeatherData {
    float temp;
    float minTemp;
    float maxTemp;
    float humidity;
    float windSpeed;
    uint32_t sunrise;
    uint32_t sunset;
    String description;
};

#endif