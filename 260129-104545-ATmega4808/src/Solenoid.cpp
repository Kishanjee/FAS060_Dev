//Include Library
#include "Ext_Var.h"

//Solenoid Pins
#define SolenoidPin1 18  
#define SolenoidPin2 19  



//Declralation
void Solenoid_setup();
void Solenoid_waterFlow();

//SOLENOID Variables
bool solenoid_flag = 0;



SolenoidClass::SolenoidClass() {}
//--------------------------------------------------------------------------------------------------

// DEFINATION
void SolenoidClass::Solenoid_setup() 
{
  pinMode(SolenoidPin1, OUTPUT);
  pinMode(SolenoidPin2, OUTPUT);
  digitalWrite(SolenoidPin1, LOW);
  digitalWrite(SolenoidPin2, LOW);
}

void SolenoidClass::Solenoid_waterFlow()  //used only if-if coz->value of flag is not reset here
{
  if(solenoid_flag==1)   //either forecefully on or add safety condition when ir shuld on
  {
    // Serial.println("Solenoid On");  
    digitalWrite(SolenoidPin1,HIGH);
    digitalWrite(SolenoidPin2,HIGH);
  }
   if(solenoid_flag==0)
  {
    // Serial.println("Solenoid Off");  
    digitalWrite(SolenoidPin1,LOW);
    digitalWrite(SolenoidPin2,LOW);
  }
}

SolenoidClass Solenoid_object = SolenoidClass();