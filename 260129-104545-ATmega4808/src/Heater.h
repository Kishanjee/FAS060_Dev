#ifndef HEATER_H
#define HEATER_H

class HeaterClass
{
  public :
  HeaterClass();  
  void Heater_setup();
  void Heater_ticker_update();
  static void Heater_tigger();
  static void Heater_Emode();
  void HeaterCT();
 
};


extern HeaterClass Heater_object;
#endif