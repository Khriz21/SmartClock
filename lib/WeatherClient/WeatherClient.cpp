#include "WeatherClient.h"

void WeatherClient::begin(double lat, double lon, const char *apiKey)
{
    _lat = lat;
    _lon = lon;
    _apiKey = apiKey;

    snprintf(_dynamicUrl, sizeof(_dynamicUrl), _baseUrl, _lat, _lon, _apiKey);
    fetch();
}

void WeatherClient::fetch()
{
    HTTPClient http;
    http.begin(String(_dynamicUrl));
    uint32_t httpCode = http.GET();
    JsonDocument doc;
    if (httpCode == HTTP_CODE_OK)
    {
        
        DeserializationError error = deserializeJson(doc, http.getStream());
        if (!error)
        {
            _data.temp = doc["main"]["temp"] | 0.0;
            _data.minTemp = doc["main"]["temp_min"] | 0.0;
            _data.maxTemp = doc["main"]["temp_max"] | 0.0;
            _data.humidity = doc["main"]["humidity"] | 0.0;
            _data.description = doc["weather"][0]["description"] | "n/a";
            _data.windSpeed = doc["wind"]["speed"] | 0.0;
            _data.sunrise = doc["sys"]["sunrise"] | 0;
            _data.sunset = doc["sys"]["sunset"] | 0;
        }else{
            Serial.print("Error in deserializeJson: ");
            Serial.println(error.f_str());
        }
        
    }
    else
    {
        _data.temp = 0.0;
        _data.minTemp = 0.0;
        _data.maxTemp = 0.0;
        _data.humidity = 0.0;
        _data.description = "n/a";
        _data.windSpeed = 0.0;
        _data.sunrise = 0;
        _data.sunset = 0;

        Serial.println("The data could not be obtained");
    }
    http.end();
}

WeatherData WeatherClient::getData() { return _data; }