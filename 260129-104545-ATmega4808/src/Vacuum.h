#ifndef VACUUM_H
#define VACUUM_H
          
class VacuumClass
{
  public :
  VacuumClass();  
  void Vacuum_setup();
  void vacuumOn();                               //button
  void vacuumOff();                              //button  
  void vacuumTick();                             //ticker start
  void vacuum_update();
  void vacuumTest();
 
};

extern VacuumClass Vacuum_object;
#endif