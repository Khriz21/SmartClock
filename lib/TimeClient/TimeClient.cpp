#include "TimeClient.h"

const char* NTP_SERVER = "pool.ntp.org";

void TimeClient::begin(int32_t offset)
{   
    configTime(offset, 0, NTP_SERVER);
}

TimeData TimeClient::getTime()
{
    struct tm timeinfo;
    TimeData data;
    if (!getLocalTime(&timeinfo))
    {
        Serial.println("Error: Time could not be obtained");
        return {0, 0, 0, 0, 0, 0};
    }

    data.hour = timeinfo.tm_hour;
    data.minute = timeinfo.tm_min;
    data.second = timeinfo.tm_sec;
    data.day = timeinfo.tm_mday;
    data.month = timeinfo.tm_mon + 1;
    data.year = timeinfo.tm_year + 1900;

    return data;
}

