//Include Library
#include "Ext_Var.h"

//Solenoid Pins
#define RelayPin  22 //22

//Declralation
void Relay_setup();
void Relay_PositionSelect();
void Relay_TurnOff();

//Relay Variables
#define RelayPin1 4 
#define RelayPin2 5 
#define RelayPin3 6 
#define RelayPin4 7 
#define RelayPin5 10
#define RelayPin6 11


RelayClass::RelayClass() {}
//--------------------------------------------------------------------------------------------------

// DEFINATION
void RelayClass::Relay_setup() 
{
  pinMode(RelayPin1, OUTPUT);
  pinMode(RelayPin2, OUTPUT);
  pinMode(RelayPin3, OUTPUT);
  pinMode(RelayPin4, OUTPUT);
  pinMode(RelayPin5, OUTPUT);
  pinMode(RelayPin6, OUTPUT);
  
  digitalWrite(RelayPin1, LOW);   
  digitalWrite(RelayPin2, LOW);   
  digitalWrite(RelayPin3, LOW);   
  digitalWrite(RelayPin4, LOW);   
  digitalWrite(RelayPin5, LOW);   
  digitalWrite(RelayPin6, LOW);   
}

void RelayClass::Relay_PositionSelect()  //Relay Position
{
  // Serial.println("Function posselect");
 if(posSelectFlag1==1) {  digitalWrite(RelayPin1,HIGH); } else if(posSelectFlag1==0){  digitalWrite(RelayPin1,  LOW); }
 if(posSelectFlag2==1) {  digitalWrite(RelayPin2,HIGH); } else if(posSelectFlag2==0){  digitalWrite(RelayPin2,  LOW); }
 if(posSelectFlag3==1) {  digitalWrite(RelayPin3,HIGH); } else if(posSelectFlag3==0){  digitalWrite(RelayPin3,  LOW); }
 if(posSelectFlag4==1) {  digitalWrite(RelayPin4,HIGH); } else if(posSelectFlag4==0){  digitalWrite(RelayPin4,  LOW); }
 if(posSelectFlag5==1) {  digitalWrite(RelayPin5,HIGH); } else if(posSelectFlag5==0){  digitalWrite(RelayPin5,  LOW); }
 if(posSelectFlag6==1) {  digitalWrite(RelayPin6,HIGH); } else if(posSelectFlag6==0){  digitalWrite(RelayPin6,  LOW); }
}

void RelayClass::Relay_TurnOff()
{
  // Serial.println("Relay Turn Off");
  digitalWrite(RelayPin1,LOW);  posSelectFlag1=0 ;
  digitalWrite(RelayPin2,LOW);  posSelectFlag2=0 ;
  digitalWrite(RelayPin3,LOW);  posSelectFlag3=0 ;
  digitalWrite(RelayPin4,LOW);  posSelectFlag4=0 ;
  digitalWrite(RelayPin5,LOW);  posSelectFlag5=0 ;
  digitalWrite(RelayPin6,LOW);  posSelectFlag6=0 ;  
  Relay_PositionSelect();
}

RelayClass Relay_object = RelayClass();