#include <Arduino.h>
#include <WiFi.h>
#include <Adafruit_SSD1306.h>

#include "Config.h"
#include "WeatherClient.h"
#include "LocationClient.h"
#include "TimeClient.h"
#include "Display.h"

TimeClient ntpClock;
LocationClient location;
WeatherClient weater;
Display display;

const unsigned long dt = 1000;
unsigned long prevTime = 0;


void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
  }
  
  location.begin();
  ntpClock.begin(location.getOffset());
  weater.begin(location.getLat(), location.getLon(),API_KEY); 
  weater.fetch();
  display.begin();

}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - prevTime >= dt)
  {
    prevTime = currentTime;
    display.render(ntpClock.getTime(), weater.getData(),location.getCity());
  }

}