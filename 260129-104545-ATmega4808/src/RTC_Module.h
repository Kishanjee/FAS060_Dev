#ifndef RTC_MODULE_H
#define RTC_MODULE_H

#include <Arduino.h>
#include <RTClib.h>

class RTC_Class
{
public:
    RTC_Class();

    void RTC_setup();
    void RTC_update();
    void SendRTC_toNextion();
    void SetRTC(uint8_t d, uint8_t m, uint16_t y, uint8_t h, uint8_t minute);
};

extern RTC_Class RTC_object;

void RTC_Ticker_Callback();

#endif