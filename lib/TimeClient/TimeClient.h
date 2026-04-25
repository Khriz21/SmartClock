#ifndef TIME_CLIENT_H
#define TIME_CLIENT_H

#include <Arduino.h>
#include <time.h>
#include "DataTypes.h"

class TimeClient
{
public:
    void begin(int32_t offset);
    TimeData getTime();
};
#endif