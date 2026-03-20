#ifndef EXT_VAR_H
#define EXT_VAR_H

//Predefined libraries 
#define Nextion Serial1
#include <Arduino.h>
#include <Ticker.h>
#include <Wire.h>  //I2C Communication

// User defined libraries
#include "Nextion.h"
#include "Relay.h"
#include "Solenoid.h"
#include "FlowSwitch.h"
#include "Buzzer.h"
#include "Heater.h"
#include "Vacuum.h"
#include "TempSensor.h"
#include "Eeprom.h"
#include "RTC_Module.h"



//Nextion
//Pages List
enum pageList    // [Hex to Char]
{
  HomePage=1,
  SolventListPage=2,
  UserSelectPage=3, 
  PositionSelectPage=5,   
  InitialisePage=7,
  ProcessRunPage=8,
  DetailsPosSelectPage=9,
  ProcessSummary_t=10,
  ProcessSummary_t_ManualVac=11,
  PresetSolventListPage=15, 
  PresetSubSolventListPage=16, 
  PresetBackPage=17,
  PresetEditPage=23, 
  FavouritesListPage=19, 
  ProcessSummary_c=12,
  DataDisplayPage=21,  
  DataCalculationPage=22, 
  SettingPage=24,
  SensorSettingPage=25,        //flow sensor
  AutoVacdurationSettingPage=26,
  SolvRinseSettingPage=27,
  FactoryResetPage=29,
  TemperatureCalibrationPage=30,
  ComponentsTestingPage=32,
  RTankMsgPage=34

};

//Solvent List
enum NpSolventIDList    // [Hex to Char] //Based on solvent select ID
{
  PetEth60_80=2,
  PetEth40_60=3,
  n_Hexane=5,
  Acetone=4,
  Ethanol=9,
  Cloroform=8,
  Toluene=7,
  Custom=6 
};

enum PSolventIDList  // [Hex to Char] //Based on solvent select ID
{
  preset1 = 2,
  preset2 = 3,
  preset3 = 5,
  preset4 = 4,
  preset5 = 6,
};

enum FSolventList  // [Hex to Char] //Based on solvent select ID
{
  favourite1 = 5,
  favourite2 = 6,
  favourite3 = 7,
  favourite4 = 8,
  favourite5 = 9,
};

enum SettingIDList  // [Hex to Char] //Based on solvent select ID
{
  SensorOverrideSet = 1,
  AutoVacDurationSet = 2,
  RinseCycleSet = 4,
  // ComponentsTesting = 3,
  ProbeCalibSet = 3,
  FactoryResetSet = 5,
};


// extern pageList pageList_global;  // Declaration of the global enum variable
// extern NpSolventIDList NpSolventIDList_global;
// extern PSolventIDList PSolventIDList_global;
// extern pageList pageList_global = page;  // Assigning a value from the enum to a variable
extern uint8_t page;
extern bool posSelectFlag1,posSelectFlag2,posSelectFlag3,posSelectFlag4,posSelectFlag5,posSelectFlag6;
extern int8_t  boil_er,rinse_er,recover_er,energy_mode;          //5,5,3
extern int16_t boil_time,rinse_time,recover_time,temp_time,total_time;      //30,60,10 long
extern int16_t pctotal_time_1, pctotal_time_2;
extern uint8_t process_flag;
extern volatile unsigned int Process_energyMode;
extern unsigned int AutoVac_StartDuration;
extern bool Recieved_SensorFlag;
extern int16_t total_time, total_time_1, total_time_2;
extern uint16_t CycleCount;
extern bool showRecoveryMsg;
extern bool BuzCTFlag, VacCTFlag,HeatCTFlag;

//RTC
extern RTC_Class RTC_object;
extern Ticker RTC_update_timer;
extern char dateString[11];
extern char timeString[9];
#define RTCSettingPage 43
extern void UpdateRTC_display();

//Heater
extern bool ER;
extern bool heaterFlag;


//Solenoid
extern bool solenoid_flag;

//Flow Switch
extern bool t_flowcheckFlag,flowSensor_read;
extern unsigned int AutoVac_StartDuration_temp;

//Vacuum pump
extern bool ManualvacuumFlag;
extern bool vacuumTickFlag;
extern long AutoVacTime1, AutoVacTime2, AutoVacTime3;
// extern long BoilTimeAutoVac1, RecoverTimeAutoVac,AutoVacInterval;//unsigned int
extern uint16_t autoVacDuration,Recieved_AutoVacDuration1,Recieved_AutoVacDuration2,Recieved_AutoVacDuration3,Fixed_AutoVacDuration4,autoVacDuration1,autoVacDuration2,autoVacDuration3;

//Buzzer
// extern unsigned int Buzz_delay;
extern bool BuzzFlag;


//TempSensor
extern bool TempReadingEnable;
extern int8_t CalibPos1,CalibPos2,CalibPos3,CalibPos4,CalibPos5,CalibPos6;
extern bool signFlag1, signFlag2, signFlag3, signFlag4, signFlag5, signFlag6;  //Sign flag : 0=+,1=-
extern unsigned int fTemperature1, fTemperature2, fTemperature3, fTemperature4, fTemperature5, fTemperature6;


//EEPROM
extern bool eeprom_saveFlag,eeprom_savePresetFlag;
extern uint8_t solvent_no,subsolvent_no;
extern int ParameterArray[],AutoVacMemory[],AutoVacValues[],FavMemory1, FavMemory2, FavMemory3, FavMemory4, FavMemory5;
extern uint8_t NpPresetFavFlag;
extern const int SensorOverrideAddress, AutoVacAddress;
extern int FavMemory[], FavValues[];//,FavSolventArrayParaValues[][];
extern float DataCalDisplayArray[4][6];
extern uint8_t MaxFav;
extern int FavValue1, FavValue2, FavValue3, FavValue4, FavValue5;
extern int CycleCountMemory;
extern int SolventParameterFavArrayMain[5][6];
extern int RecoveryAcknowledgedMemory,LAST_FAV_INDEX_MEM;

#endif