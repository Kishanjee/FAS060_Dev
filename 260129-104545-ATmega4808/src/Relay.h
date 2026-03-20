#ifndef REALY_H
#define REALY_H

class RelayClass
{
  public :
  RelayClass();  
  void Relay_setup();
  void Relay_PositionSelect();
  void Relay_TurnOff();
 
};

extern RelayClass Relay_object;
#endif