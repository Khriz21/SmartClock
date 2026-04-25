#ifndef LOCATION_CLIENT_H
#define LOCATION_CLIENT_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>

class LocationClient
{
private:
    HTTPClient _http;
    int32_t _offset;
    String _timezone;
    String _city;
    float _lat;
    float _lon;
public:
    LocationClient();

    void begin();
    
    int32_t getOffset();
    float getLat();
    float getLon();
    String getTimezone();
    String getCity();

};

#endif