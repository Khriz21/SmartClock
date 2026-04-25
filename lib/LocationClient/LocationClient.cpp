#include "LocationClient.h"

static const char* API_URL = "http://ip-api.com/json/?fields=status,message,country,countryCode,regionName,city,zip,lat,lon,timezone,offset,isp,org,as&lang=fr";

LocationClient::LocationClient()
{
    _offset = 0;
    _timezone = "UTC";
    _city = ""; 
}

void LocationClient::begin()
{
    _http.begin(API_URL);
    uint32_t httpCode = _http.GET();
    Serial.print("HTTP code:");
    Serial.println(httpCode);

    if (httpCode == HTTP_CODE_OK)
    {
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, _http.getStream());

        if (!error)
        {
            _timezone = doc["timezone"] | "UTC";
            _city = doc["city"] | "none";
            _offset = doc["offset"] | 0;
            _lat = doc["lat"];
            _lon = doc["lon"];
        }
        else
        {
            Serial.print("Error en deserializeJson: ");
            Serial.println(error.f_str());
        }
    }
    _http.end();
}

int32_t LocationClient::getOffset(){ return _offset; }
float LocationClient::getLat(){ return _lat; }
float LocationClient::getLon(){ return _lon; }
String LocationClient::getTimezone(){ return _timezone; }
String LocationClient::getCity(){ return _city; }
