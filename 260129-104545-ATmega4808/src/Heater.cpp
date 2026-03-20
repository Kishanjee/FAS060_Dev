//Include Library
#include "Ext_Var.h"

//Heater Pins
#define HeaterPin  25     //25 SSR Pin

//Declralation
void Heater_setup();
void Heater_ticker_update();
void Heater_tigger();
void Heater_Emode();
void heater_on();
void heater_off();
void HeaterCT();

//Heater Variables :: 10 sec duty cycle :: Updated aug : 10 er- instead 0+10000
int Toff[11]={0,9000, 8000, 7000, 6000,5000,4000,3000,2000,1500,1000};       //Duty Cycle Array 
int Ton[11]={0,1000, 2000, 3000, 4000,5000,6000,7000,8000,8500,9000};    //Duty Cycle Array 
int TON=0,TOFF=0;
bool ER=1;
bool heaterFlag=0;


//Ticker  : PWM
Ticker heater_on_timer(heater_on,TON,0,MILLIS);
Ticker heater_off_timer(heater_off,TOFF,0,MILLIS);


HeaterClass::HeaterClass() {}
//--------------------------------------------------------------------------------------------------

// DEFINATION
void HeaterClass::Heater_setup() 
{
  pinMode(HeaterPin, OUTPUT);
  digitalWrite(HeaterPin, LOW);
}

void HeaterClass::Heater_tigger()
{
  if(page == ProcessRunPage||ProcessSummary_t||SolvRinseSettingPage)
   {
     if(heaterFlag==1)
     { // Serial.println("Heater started!");
      heater_on_timer.start(); 
      heaterFlag=0;      
     }
     else if(heaterFlag==0 )         
     { // Serial.println("Heater Stopped!");
        digitalWrite(HeaterPin , LOW);          //extra care just in case heater is not turned off
        heater_on_timer.stop();
        heater_off_timer.stop();  
     }
   }
}

void HeaterClass::Heater_Emode()           //Function Used for changing Energy Modes
{
  // Serial.print("Energy Mode Change : "); Serial.println(Process_energyMode);
  if(!ER)                                           //if ER=0 activate
  {
    TON = Ton[Process_energyMode];
    TOFF= Toff[Process_energyMode];
    ER=1;                      //value reset FLAG
  }   
}

void heater_on()
{
  digitalWrite(HeaterPin,HIGH);   
  heater_on_timer.stop();
  heater_off_timer.interval(TON);
  heater_off_timer.start();
}

void heater_off()
{
  digitalWrite(HeaterPin,LOW); 
  heater_off_timer.stop();
  heater_on_timer.interval(TOFF);
  heater_on_timer.start();
}

void HeaterClass::Heater_ticker_update()
{
  heater_on_timer.update();
  heater_off_timer.update();
}

void HeaterClass::HeaterCT()
{
  if(HeatCTFlag==0){ digitalWrite(HeaterPin,LOW);} 
  else if(HeatCTFlag==1){ digitalWrite(HeaterPin,HIGH);}
}

HeaterClass Heater_object = HeaterClass();