#ifndef WEATHER_CLIENT_H
#define WEATHER_CLIENT_H
#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "dataTypes.h"

class WeatherClient
{
private:
    double _lat;
    double _lon;
    const char* _apiKey;
    const char* _baseUrl = "http://api.openweathermap.org/data/2.5/weather?lat=%f&lon=%f&appid=%s&units=metric&lang=es";
    char _dynamicUrl[256];
    WeatherData _data;
public:
    void begin(double lat, double lon, const char* apiKey);
    void fetch();
    WeatherData getData();
};
#endif