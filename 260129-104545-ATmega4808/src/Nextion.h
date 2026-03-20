#ifndef NEXTION_H
#define NEXTION_H

//OUTPUT :: Display 7 inch Touch screen HMI Display uses UART Protocol

class NextionClass
{
  public :
 
  NextionClass();
  void Nextion_setup();
  void NextionEndCommand();
  void Nextion_Communication();
  void NextionParameterUpdate();
  void FavNextionParameterUpdate();
  void Nextion_Boiling();
  void Nextion_Rinsing();
  void Nextion_Recovery();
  // void Nextion_ISR_Timing();
  void NextionReset();
  void NextionTicker_Update();
  void Nextion_ProcessSwitch();
  
};

 extern NextionClass Nextion_object;          //Object for user defined class

#endif