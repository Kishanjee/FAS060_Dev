#include "Ext_Var.h"

//Vacuum Pins
#define VacuumPin  23   //PWM 23(PC4)

//Declralation
void Vacuum_setup();
//button display
void vacuumOn();
void vacuumOff();
//ticker auto vac
void vacuumTick();            //STRT VACUUM OFF
void vTickOn();               //ticker
void vTickOff();              //ticker


//Vacuum Variables
uint16_t autoVacDuration=0,Recieved_AutoVacDuration1=0,Recieved_AutoVacDuration2=0,Recieved_AutoVacDuration3=0,Fixed_AutoVacDuration4=25,autoVacDuration1=30, autoVacDuration2 = 15, autoVacDuration3 = 30;
bool vacuumTime_flag=0,vacuumTickFlag=0;
bool vacuum_status=1;
bool ManualvacuumFlag=0;
long AutoVacTime1 = 0,AutoVacTime2=0, AutoVacTime3=0;
// long BoilTimeAutoVac1 = 0, RecoverTimeAutoVac2 = 0; //unsigned int

Ticker vOnTimer(vTickOn,0,1,MILLIS); 
Ticker vOffTimer(vTickOff,autoVacDuration,1,MILLIS);   //Automatic Duration for 20 sec 20000/30000 :: ok pump will flow air
// autoVacDuration

VacuumClass::VacuumClass()                                                                                 
{}
//-----------------------------------------------------------SETUP----------------------------------------------------------

//DEFINATION
void VacuumClass::Vacuum_setup()
{
  pinMode(VacuumPin,OUTPUT);
  digitalWrite(VacuumPin,LOW);
}

//-----------------------------------------------------------------------TICKER FOR AUTOMATIC VACUUM-------------------------------------
void VacuumClass::vacuum_update()
{
  vOnTimer.update();
  vOffTimer.update();  
}

// --------------------------------------------------------------Automatic Vacuum------------------------------------------------------------------------
void VacuumClass::vacuumTick()         //whenever need to start ticker on this fun and ebable flag
{
  if(vacuumTickFlag==1)
   { 
    // autoVacDuration = Recieved_AutoVacDuration * 1000;  //Vacuum calculation ::NEWWWW
    vOnTimer.start();
    vacuumTickFlag=0;    
   }
  else if(vacuumTickFlag==0)      //else if will allow the function not go in next else if condition immediately
   {
     digitalWrite(VacuumPin,LOW);
     vOnTimer.stop();
     vOffTimer.stop();
   }
}

void vTickOn()
{    
  // Serial.println("Auto Vac On");                            
   digitalWrite(VacuumPin,HIGH); ManualvacuumFlag = 1;
   Nextion.print("p3.pic=41"); Nextion_object.NextionEndCommand();
   vOffTimer.start();                                     //vOffTimer.interval(20000);  //CHANGE PICTUREEEEE
   vOffTimer.interval(autoVacDuration);
   vOnTimer.stop();     
}

void vTickOff()
{
  // Serial.println("Auto Vac Off");
  digitalWrite(VacuumPin,LOW);  ManualvacuumFlag = 0;
  Nextion.print("p3.pic=42"); Nextion_object.NextionEndCommand();
  vOffTimer.stop();
}

//--------------------------------------------------------------------MANUAL VACUUM---------------------------------------------

void VacuumClass::vacuumOn()     //button display & action
{  
  digitalWrite(VacuumPin,HIGH); //Serial.println("M vac on");     
}

void VacuumClass::vacuumOff()     //button
{
 digitalWrite(VacuumPin,LOW); //Serial.println("M vac off");   //Serial.println("button vac display off"); }
}

 VacuumClass vacuum_object = VacuumClass();