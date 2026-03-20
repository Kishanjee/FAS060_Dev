#include "Ext_Var.h"
#include "RTC_Module.h" //20-03-2026

RTC_DS3231 rtc;
RTC_Class RTC_object;

uint8_t d,m,h,minute;
uint16_t y;

char dateString[11];
char timeString[9];

// ⭐ Correct ticker syntax for your library
Ticker RTC_update_timer(RTC_Ticker_Callback, 10000, 0, MILLIS);

RTC_Class::RTC_Class() {}

// Eeprom_object.ReadRTCfromEEPROM(d,m,y,h,min);

// void RTC_Class::RTC_setup()
// {
//     Eeprom_object.ReadRTCfromEEPROM(d,m,y,h,min);
//     // if (!rtc.begin())
//     // {
//     //     Serial.println("RTC NOT FOUND");
//     //     return;
//     // }

//     // if (rtc.lostPower())
//     // {
//     //     rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
//     // }
//     if(d != 0)   // means stored value exists
// {
//     rtc.adjust(DateTime(y,m,d,h,min,0));
// }
// else
// {
//     rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
// }

//     RTC_update_timer.start();
// }

void RTC_Class::RTC_setup()
{
//     RTC_object.RTC_update();
// RTC_object.SendRTC_toNextion();
    uint8_t d,m,h,minute;
    uint16_t y;

    if (!rtc.begin())
    {
        Serial.println("RTC NOT FOUND");
        return;
    }

    Eeprom_object.ReadRTCfromEEPROM(d,m,y,h,minute);

    if(d != 0)
    {
        rtc.adjust(DateTime(y,m,d,h,minute,0));
    }
    else
    {
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    RTC_update_timer.start();
}


void RTC_Class::RTC_update()
{
    DateTime now = rtc.now();

    sprintf(dateString, "%02d/%02d/%04d",
            now.day(),
            now.month(),
            now.year());

    sprintf(timeString, "%02d:%02d",
            now.hour(),
            now.minute());
            // now.second()
        // );
}

void RTC_Class::SendRTC_toNextion()
{
    Nextion.print("t_date.txt=\"");
    Nextion.print(dateString);
    Nextion.print("\"");
    Nextion_object.NextionEndCommand();

    Nextion.print("t_time.txt=\"");
    Nextion.print(timeString);
    Nextion.print("\"");
    Nextion_object.NextionEndCommand();
}

void RTC_Ticker_Callback()
{
    RTC_object.RTC_update();
    RTC_object.SendRTC_toNextion();
}

void RTC_Class::SetRTC(uint8_t d, uint8_t m, uint16_t y, uint8_t h, uint8_t minute)
{
    rtc.adjust(DateTime(y, m, d, h, minute, 0));

    Eeprom_object.SaveRTCtoEEPROM(d,m,y,h,minute);
}