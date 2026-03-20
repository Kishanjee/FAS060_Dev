#include <Arduino.h>
#include "Ext_Var.h"

//-----------------Memory Location------------------------
//Settings : 1.sensor override=1000, 2.Vacuum Pump Duration=1002
//8 * 6 Solvents    : 2-96
//8 * 6 * 5 Presets Solvents : 98-576
//5->Favourites : 806-814 
//Setting :
//Auto VAC: 800-802
//Cycle count:  804 
//Temp Prob : 578 - 589 //1 byte (error+sign)
//Data : 818-910 :: OLD
//DATA : 916-1008                         //NEW
//CurrentColIndexAdd :     915 //prvs-870
//------------------------------------------------------------

//Pin Defination
#define EEPROM_I2C_ADDRESS 0x50
// #define SensorOverrideAddress=1000;  //Settings
// #define AutoVacAddress=1002;    //Settings
#define CurrentColIndexAdd 910   //915   //870  // EEPROM address for last overwritten row FOR DATA MENU
#define DataStartAddress 916  //818
#define DataROWS 4
#define DataCOLS 6
#define TotalDataRC 24

//RTC
#define RTC_DAY_ADDR     1010
#define RTC_MONTH_ADDR   1012
#define RTC_YEAR_ADDR    1014
#define RTC_HOUR_ADDR    1016
#define RTC_MIN_ADDR     1018

int RecoveryAcknowledgedMemory = 875,LAST_FAV_INDEX_MEM = 816;
int lastOverwrittenRow = 0;  // Initialize to the first row
int VacSetMemory1 = 800, VacSetMemory2 = 801, VacSetMemory3 = 802;  //memo location
int FavMemory1 = 806, FavMemory2 = 808, FavMemory3 = 810, FavMemory4 = 812, FavMemory5 = 814;  //memo location
int CycleCountMemory = 804; //RecoveryAcknowledgedMemory = 875
int TempCalibSignMemory1 = 578, TempCalibSignMemory2 = 580, TempCalibSignMemory3 = 582, TempCalibSignMemory4 = 584, TempCalibSignMemory5 = 586, TempCalibSignMemory6 = 588;
int TempCalibMemory1 = 579,     TempCalibMemory2 = 581,     TempCalibMemory3 = 583,     TempCalibMemory4 = 585,     TempCalibMemory5 = 587,     TempCalibMemory6 = 589;


//Declration
void Eeprom_Setup();
void Eeprom_initialise();
void Eeprom_NpSolventRead(uint8_t);
void Eeprom_NpSolventWrite(uint8_t);
void Eeprom_PresetSolventRead(uint8_t);
void Eeprom_PresetSolventWrite(uint8_t);
void Eeprom_PresetSolventReadCollective(uint8_t subsolvent_no);
int readEEPROM(int,unsigned int);
int writeEEPROM(int, unsigned int,int);
int EepromSettings_Read(unsigned int);
int EepromSettings_Write(unsigned int, int);
int EepromFavs_Read(unsigned int);
int EepromFavs_Write(unsigned int, int);
void EepromSet_CalibTempRead();
void EepromSet_CalibTempWrite();
//new
//DATA
void DataMenu_ResetEepromWrite();
void DataMenu_EepromWrite(uint32_t FinalDataToStore[24]);
void DataMenu_EepromRead();

// int EepromData_Write(unsigned int, int);
// int EepromData_Read(unsigned int);
void EepromData_Write(unsigned int, long);
long EepromData_Read(unsigned int);

//Fav
void Eeprom_FavouriteSolventRead(int FavValues[5]);
// void Eeprom_DataDisplay();
void FactoryReset();


//Variables
uint8_t solvent_no = 0, subsolvent_no=0;   // { "0-Pet Eth 60", "1-Pet Eth 40", "2-n-Hexane", "3-Acetone", "4-Ethanol", "5-Chloroform", "6-Toluene", "7-Custom" }
bool eeprom_saveFlag = 0,eeprom_savePresetFlag=0;  // 0 - not save to eeprom & if 1 - save to eeprom
uint16_t MemorySizeRowNP = 4, MemorySizeRowP = 20, MemorySizeColumn = 6;
uint8_t NpPresetFavFlag=0;  //0->NP,1->Preset,Fav->2
int FavValue1 = 0, FavValue2 = 0, FavValue3 = 0, FavValue4 = 0, FavValue5 = 0;


//Array
// int SolventParameterNPArray[8][6];
int ParameterArray[6];// boil_er, boil_time, rinse_er, rinse_time, recover_er, recover_time
int SolventParameterNPArrayMain[4][6];  //8 solvent values array with 6 parameters :: IG NOT USED
int SolventParameterPresetArray[20][6];  //8 solvent values array with 6 parameters :: IG NOT USED
int SolventParameterMemoryNPArray[4][6] =       //Maintain this location array same in eeprom write code also
{
  {2, 4, 6, 8, 10, 12},      // Solvent 1                               //[solvent][parameter]
  {14, 16, 18, 20, 22, 24},  // Solvent 2
  {26, 28, 30, 32, 34, 36},  // Solvent 3
  {38, 40, 42, 44, 46, 48},  // Solvent 4
  // {50, 52, 54, 56, 58, 60},  // Solvent 5
  // {62, 64, 66, 68, 70, 72},  // Solvent 6
  // {74, 76, 78, 80, 82, 84},  // Solvent 7
  // {86, 88, 90, 92, 94, 96}   // Solvent 8
};
int SolventParameterMemoryPresetArray[40][6] =                        //[subsolvent][parameter]
{
  { 98, 100, 102, 104, 106, 108 },   // Solvent 1.1
  { 110, 112, 114, 116, 118, 120 },  // Solvent 1.2
  { 122, 124, 126, 128, 130, 132 },  // Solvent 1.3
  { 134, 136, 138, 140, 142, 144 },  // Solvent 1.4
  { 146, 148, 150, 152, 154, 156 },  // Solvent 1.5
  { 158, 160, 162, 164, 166, 168 },  // Solvent 2.1
  { 170, 172, 174, 176, 178, 180 },  // Solvent 2.2
  { 182, 184, 186, 188, 190, 192 },  // Solvent 2.3
  { 194, 196, 198, 200, 202, 204 },  // Solvent 2.4
  { 206, 208, 210, 212, 214, 216 },  // Solvent 2.5
  { 218, 220, 222, 224, 226, 228 },  // Solvent 3.1
  { 230, 232, 234, 236, 238, 240 },  // Solvent 3.2
  { 242, 244, 246, 248, 250, 252 },  // Solvent 3.3
  { 254, 256, 258, 260, 262, 264 },  // Solvent 3.4
  { 266, 268, 270, 272, 274, 276 },  // Solvent 3.5
  { 278, 280, 282, 284, 286, 288 },  // Solvent 4.1
  { 290, 292, 294, 296, 298, 300 },  // Solvent 4.2
  { 302, 304, 306, 308, 310, 312 },  // Solvent 4.3
  { 314, 316, 318, 320, 322, 324 },  // Solvent 4.4
  { 326, 328, 330, 332, 334, 336 },  // Solvent 4.5
  // { 338, 340, 342, 344, 346, 348 },  // Solvent 5.1  //kishan changed
  // { 350, 352, 354, 356, 358, 360 },  // Solvent 5.2
  // { 362, 364, 366, 368, 370, 372 },  // Solvent 5.3
  // { 374, 376, 378, 380, 382, 384 },  // Solvent 5.4
  // { 386, 388, 390, 392, 394, 396 },  // Solvent 5.5
  // { 398, 400, 402, 404, 406, 408 },  // Solvent 6.1
  // { 410, 412, 414, 416, 418, 420 },  // Solvent 6.2
  // { 422, 424, 426, 428, 430, 432 },  // Solvent 6.3
  // { 434, 436, 438, 440, 442, 444 },  // Solvent 6.4
  // { 446, 448, 450, 452, 454, 456 },  // Solvent 6.5
  // { 458, 460, 462, 464, 466, 468 },  // Solvent 7.1
  // { 470, 472, 474, 476, 478, 480 },  // Solvent 7.2
  // { 482, 484, 486, 488, 490, 492 },  // Solvent 7.3
  // { 494, 496, 498, 500, 502, 504 },  // Solvent 7.4
  // { 506, 508, 510, 512, 514, 516 },  // Solvent 7.5
  // { 518, 520, 522, 524, 526, 528 },  // Solvent 8.1
  // { 530, 532, 534, 536, 538, 540 },  // Solvent 8.2
  // { 542, 544, 546, 548, 550, 552 },  // Solvent 8.3
  // { 554, 556, 558, 560, 562, 564 },  // Solvent 8.4
  // { 566, 568, 570, 572, 574, 576 }   // Solvent 8.5
};
//New
int SolventParameterFavArrayMain[5][6];
// bool autoVacSetFlag=0;

//LATER ADD IN EEPROM CODE TOO  //done
int AutoVacMemory[3] = { VacSetMemory1, VacSetMemory2, VacSetMemory3 };
int AutoVacValues[3]; // = { 25, 15, 30 };  //default values
//FAVOURITES ARRAY
uint8_t MaxFav = 5;
int FavMemory[5] = {FavMemory1,FavMemory2,FavMemory3,FavMemory4,FavMemory5};
int FavValues[5] = {};  //FavValue1, FavValue2, FavValue3, FavValue4, FavValue5
uint8_t CurrentColIndexVal=0;

// //Temp Probe Calib
// int TempCalibMemory[6] = {  }; //TempCalibMemory1, TempCalibMemory2, TempCalibMemory3, TempCalibMemory4, TempCalibMemory5
// int TempCalibValues[6] = {};  //TempCalibValue1, TempCalibValue2, TempCalibValue3, TempCalibValue4, TempCalibValue5

//FACTORY RESET
int SolventParameterNPArrayMainFacRst[4][6] = 
{
    {4, 30, 4, 60, 2, 10 },    // Solvent 1
    {5, 5, 5, 5, 5, 5 },       // Solvent 2
    {5, 5, 5, 5, 5, 5 },       // Solvent 3
    {5, 5, 5, 5, 5, 5 },       // Solvent 4
    // {5, 5, 5, 5, 5, 5 },       // Solvent 5   //kishan changed
    // {5, 5, 5, 5, 5, 5 },       // Solvent 6
    // {5, 5, 5, 5, 5, 5 },       // Solvent 7
    // {5, 5, 5, 5, 5, 5 }        // Solvent 8
};
int SolventParameterPresetArrayFacRst[20][6] = 
{
  { 4, 30, 4, 60, 2, 10 },  // Solvent 1.1
  { 4, 30, 4, 60, 2, 10 },  // Solvent 1.2
  { 4, 30, 4, 60, 2, 10 },  // Solvent 1.3
  { 4, 30, 4, 60, 2, 10 },  // Solvent 1.4
  { 4, 30, 4, 60, 2, 10 },  // Solvent 1.5
  { 4, 30, 4, 60, 2, 10 },  // Solvent 2.1
  { 4, 30, 4, 60, 2, 10 },  // Solvent 2.2
  { 4, 30, 4, 60, 2, 10 },  // Solvent 2.3
  { 4, 30, 4, 60, 2, 10 },  // Solvent 2.4
  { 4, 30, 4, 60, 2, 10 },  // Solvent 2.5
  { 4, 30, 4, 60, 2, 10 },  // Solvent 3.1
  { 4, 30, 4, 60, 2, 10 },  // Solvent 3.2
  { 4, 30, 4, 60, 2, 10 },  // Solvent 3.3
  { 4, 30, 4, 60, 2, 10 },  // Solvent 3.4
  { 4, 30, 4, 60, 2, 10 },  // Solvent 3.5
  { 4, 30, 4, 60, 2, 10 },  // Solvent 4.1
  { 4, 30, 4, 60, 2, 10 },  // Solvent 4.2
  { 4, 30, 4, 60, 2, 10 },  // Solvent 4.3
  { 4, 30, 4, 60, 2, 10 },  // Solvent 4.4
  { 4, 30, 4, 60, 2, 10 },  // Solvent 4.5
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 5.1   //kishan changed
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 5.2
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 5.3
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 5.4
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 5.5
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 6.1
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 6.2
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 6.3
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 6.4
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 6.5
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 7.1
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 7.2
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 7.3
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 7.4
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 7.5
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 8.1
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 8.2
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 8.3
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 8.4
  // { 4, 30, 4, 60, 2, 10 }   // Solvent 8.5
};
int FavValuesFacRst[5] = {};
//Data Menu
int DataMemoryLocations[24] = 
{
  916, 920, 924, 928, 932, 936,   // Row 1 (W11–W16)
  940, 944, 948, 952, 956, 960,   // Row 2 (W21–W26)
  964, 968, 972, 976, 980, 984,   // Row 3 (W31–W36)
  988, 992, 996, 1000, 1004, 1008 // Row 4 (W41–W46)
};
float DataCalDisplayArray[4][6]={};
int fatSampleValues[6][4];  // Array to temporarily hold the read values
int currentWriteIndex[4] = {0, 0, 0, 0}; // Tracks the next writable column for each row
//new
uint32_t FinalDataToStore[24];//global


//---------------------------------------------------------------------------------------------
EepromClass::EepromClass() {}

//--------------------------------------------------------------------------------------------------------------------------------------------
//DEFINATION
void EepromClass::Eeprom_Setup() 
{
  Wire.begin();  // Initialize I2C communication
  Eeprom_object.Eeprom_initialise(); //Read 8 solvents eeprom value and store in SolventParameterMemoryNPArray[][] array && Read 8 solvents eeprom value from preset and store in array   
}

void EepromClass::Eeprom_initialise() 
{
  //New Process Read
   for (static int i = 0; i < MemorySizeRowNP; i++)
    {
      for ( int j = 0; j < MemorySizeColumn; j++)
      {
        SolventParameterNPArrayMain[i][j] = readEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryNPArray[i][j]);
        delay(5);  // Delay between write operations
        // Serial.print("EEPROM Stored Read NP : "); Serial.println(SolventParameterNPArrayMain[i][j]);
      }
    }
  //Preset Read
    for (static int i = 0; i < MemorySizeRowP; i++)
    {
      for (static int j = 0; j < MemorySizeColumn; j++)
      {
        SolventParameterPresetArray[i][j] = readEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryPresetArray[i][j]);
        delay(5);  // Delay between write operations
        // Serial.print("EEPROM Stored Read P : "); Serial.println(SolventParameterPresetArray[i][j]);
      }
    }
  //Favourites Read
    for(int i = 0; i < MaxFav; i++)
     {
       FavValues[i] = Eeprom_object.EepromFavs_Read(FavMemory[i]);
      //  Serial.print(FavMemory[i]); Serial.print(" : "); Serial.println(FavValues[i]);
      //  delay(5);  // Delay between write operations
     }
  //Settings Read
     for(int i = 0; i < 3; i++)   //Auto vac values
      {
      //  AutoVacValues[i] 
       AutoVacValues[i] = EepromSettings_Read(AutoVacMemory[i]); //EepromSettings_Read(AutoVacMemory[i]);//(AutoVacMemory[i]); //Eeprom_object.EepromSettings_Read
      //  Serial.println(AutoVacValues[i]);
       delay(5);  // Delay between write operations
       // Serial.print("EEPROM Stored Read P : "); Serial.println(SolventParameterPresetArray[i][j]);
      }
      for(int i=0; i < 1; i++)  //Cycle count
       {
          CycleCount = Eeprom_object.EepromSettings_Read(CycleCountMemory);
          delay(5);
       }
     
    //Temperature Calibration
      EepromSet_CalibTempRead();
   //Data Menu
   //Data Read
   // Read lastOverwrittenRow from EEPROM
    lastOverwrittenRow = readEEPROM(EEPROM_I2C_ADDRESS, CurrentColIndexAdd);  //// Serial.print("Last overwritten row read from EEPROM: "); Serial.println(lastOverwrittenRow);   
  //Data Menu
   for(int i = 0; i < TotalDataRC; i++)
    {
    int address = DataMemoryLocations[i];        // Correct address for this index
    FinalDataToStore[i] = EepromData_Read(address); // Read stored 4-byte value

    // Serial.print("EEPROM Read [");Serial.print(i);Serial.print("] = ");
    // Serial.println(FinalDataToStore[i]);
    delay(5); // EEPROM safety
   }

  // //Automatic Vacuum pump duration
  //  for (int i = 0; i < 3; i++) 
  //   {
  //    AutoVacValues[i] = readEEPROM(EEPROM_I2C_ADDRESS, AutoVacMemory[i]);
  //    Serial.println(AutoVacValues[i]);
  //   }
 // Serial.println("EEPROM read Finished");
}

void EepromClass::EepromSet_CalibTempRead()  //fetch/Read eeprom data & give to fetch function
{
  //Read & Fetch From EERPOM :: CalibPos & signFlag
   signFlag1 = Eeprom_object.EepromSettings_Read(TempCalibSignMemory1);
   CalibPos1 = Eeprom_object.EepromSettings_Read(TempCalibMemory1);
   signFlag2 = Eeprom_object.EepromSettings_Read(TempCalibSignMemory2);
   CalibPos2 = Eeprom_object.EepromSettings_Read(TempCalibMemory2);
   signFlag3 = Eeprom_object.EepromSettings_Read(TempCalibSignMemory3);
   CalibPos3 = Eeprom_object.EepromSettings_Read(TempCalibMemory3);
   signFlag4 = Eeprom_object.EepromSettings_Read(TempCalibSignMemory4);
   CalibPos4 = Eeprom_object.EepromSettings_Read(TempCalibMemory4);
   signFlag5 = Eeprom_object.EepromSettings_Read(TempCalibSignMemory5);
   CalibPos5 = Eeprom_object.EepromSettings_Read(TempCalibMemory5);
   signFlag6 = Eeprom_object.EepromSettings_Read(TempCalibSignMemory6);
   CalibPos6 = Eeprom_object.EepromSettings_Read(TempCalibMemory6);
}

void EepromClass::EepromSet_CalibTempWrite()  //Write eeprom data & give to fetch function
{
  //Write :: CalibPos & signFlag values
   Eeprom_object.EepromSettings_Write(TempCalibSignMemory1, signFlag1);
   Eeprom_object.EepromSettings_Write(TempCalibMemory1, CalibPos1);
   Eeprom_object.EepromSettings_Write(TempCalibSignMemory2, signFlag2);
   Eeprom_object.EepromSettings_Write(TempCalibMemory2, CalibPos2);
   Eeprom_object.EepromSettings_Write(TempCalibSignMemory3, signFlag3);
   Eeprom_object.EepromSettings_Write(TempCalibMemory3, CalibPos3);
   Eeprom_object.EepromSettings_Write(TempCalibSignMemory4, signFlag4);
   Eeprom_object.EepromSettings_Write(TempCalibMemory4, CalibPos4);
   Eeprom_object.EepromSettings_Write(TempCalibSignMemory5, signFlag5);
   Eeprom_object.EepromSettings_Write(TempCalibMemory5, CalibPos5);
   Eeprom_object.EepromSettings_Write(TempCalibSignMemory6, signFlag6);
   Eeprom_object.EepromSettings_Write(TempCalibMemory6, CalibPos6);
}
//-------------------------------------------------------------------------------------New Process EEPROM Read & Write-----------------------------------------------------------------------------
//For New Process ::  NP memory location : 2->96 Reading & Writing
void EepromClass::Eeprom_NpSolventRead(uint8_t solvent_no) //waise no need of parameter
{
 //Reading & storing values from eeprom & storing to ParameterArray[] array
  // NpPresetFavFlag=0;  //Swiching between pages //HEREEEEEEEEEE//
  uint16_t startAddress = solvent_no - 1; 
  for(uint16_t i = startAddress ; i == startAddress; i++) //Only once goes in
   { // Serial.println("i started for 1st time ");
    for (uint8_t j = 0; j < MemorySizeColumn; j++) 
     {      
      //Reading from memory location / array :: // Serial.print("i : "); Serial.println(i);  Serial.print("j : "); Serial.println(j); Serial.println("-------");
       ParameterArray [j] = readEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryNPArray[i][j]);  //Read from Memory Locations
      //  Serial.print("EEPROM Read : "); Serial.println(ParameterArray[j]); 
       delay(5);  // Delay between Read operations 
     }
  } 
  //Stores to parameter array into variables
   boil_er = ParameterArray[0];
   boil_time = ParameterArray[1];
   rinse_er = ParameterArray[2];
   rinse_time = ParameterArray[3];
   recover_er = ParameterArray[4];
   recover_time = ParameterArray[5];
  //Time distribution for backcounting  [Process Bar calculation also do here]
   total_time = boil_time + rinse_time + recover_time;
   total_time_1 = total_time/60;  
   total_time_2 = total_time%60;  
  //  Serial.println(boil_er); Serial.println(boil_time); Serial.println(rinse_er);Serial.println(rinse_time);Serial.println(recover_er);Serial.println(recover_time);Serial.print(total_time_1);Serial.println(total_time_2);
  // Print those 6+2 parameters which are just now read to Nextion display
  Nextion_object.NextionParameterUpdate();
}

void EepromClass::Eeprom_NpSolventWrite(uint8_t solvent_no) 
{     
  //Writing & storing values to eeprom & storing to ParameterArray[] array
  uint16_t startAddress = solvent_no - 1; 
  for(uint16_t i = startAddress ; i == startAddress; i++) //Only once goes in
   { // Serial.println("i started for 1st time ");
    for (uint8_t j = 0; j < MemorySizeColumn; j++) 
     {      
       writeEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryNPArray[i][j],ParameterArray[j]);  //Read from Memory Locations
      //  Serial.print("EEPROM Write : "); Serial.println(ParameterArray[j]); 
       delay(5);  // Delay between Read operations 
     }
  } 
  delay(100);
  Nextion.print("page 3");  Nextion_object.NextionEndCommand(); page = UserSelectPage;  
}
//-------------------------------------------------------------------------------------PRESET EEPROM Read & Write-----------------------------------------------------------------------------
//For New Process -PRESET::  NP memory location : 98->576   Reading & Writing
void EepromClass::Eeprom_PresetSolventRead(uint8_t subsolvent_no) //waise no need of parameter
{ 
 if(NpPresetFavFlag == 1 )                            //Preset  
  { // Serial.println("For Preset List Edit");
  //Reading & storing values from eeprom & storing to ParameterArray[] array
   // Serial.println(subsolvent_no);
   uint16_t startAddress = subsolvent_no - 1; 
   for(uint16_t i = startAddress; i == startAddress; i++) //Only once goes in
    {  //Serial.println("i started for 1st time ");
     for(uint8_t j = 0; j < MemorySizeColumn; j++) 
      {                
       //Reading from memory location / array :: // Serial.print("i : "); Serial.println(i);  Serial.print("j : "); Serial.println(j); Serial.println("-------");
        ParameterArray [j] = readEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryPresetArray[i][j]);  //Read from Memory Locations
       //  Serial.print("Preset Read ParameterArray : "); Serial.println(ParameterArray[j]); 
       //  Serial.print("Preset Read SolventParameterMemoryPresetArray : "); Serial.println(SolventParameterMemoryPresetArray[i][j]); 
        delay(5);  // Delay between Read operations 
      }
   } 
   //Stores to parameter array into variables
     boil_er = ParameterArray[0];
     boil_time = ParameterArray[1];
     rinse_er = ParameterArray[2];
     rinse_time = ParameterArray[3];
     recover_er = ParameterArray[4];
     recover_time = ParameterArray[5];
   //Time distribution for backcounting  [Process Bar calculation also do here]
     total_time = boil_time + rinse_time + recover_time;
     total_time_1 = total_time/60;                      
     total_time_2 = total_time%60;  
     //  Serial.println(boil_er); Serial.println(boil_time); Serial.println(rinse_er);Serial.println(rinse_time);Serial.println(recover_er);Serial.println(recover_time);Serial.print(total_time_1);Serial.println(total_time_2);
   // Print those 6+2 parameters which are just now read to Nextion display
      Nextion_object.NextionParameterUpdate();
   }
 else if(NpPresetFavFlag == 2 )                            //Favourite 
  { //Serial.println("For Fav List Edit");
  //Reading & storing values from eeprom & storing to ParameterArray[] array
   // Serial.println(subsolvent_no);
   uint16_t startAddress = subsolvent_no - 1; 
   for(uint16_t i = startAddress; i == startAddress; i++) //Only once goes in
    {  //Serial.println("i started for 1st time ");
     for(uint8_t j = 0; j < MemorySizeColumn; j++) 
      {                
       //Reading from memory location / array :: // Serial.print("i : "); Serial.println(i);  Serial.print("j : "); Serial.println(j); Serial.println("-------");
        ParameterArray [j] = readEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryPresetArray[i][j]);  //Read from Memory Locations
       //  Serial.print("Preset Read ParameterArray : "); Serial.println(ParameterArray[j]); 
       //  Serial.print("Preset Read SolventParameterMemoryPresetArray : "); Serial.println(SolventParameterMemoryPresetArray[i][j]); 
        delay(5);  // Delay between Read operations 
      }
   } 
   //Stores to parameter array into variables
     boil_er = ParameterArray[0];
     boil_time = ParameterArray[1];
     rinse_er = ParameterArray[2];
     rinse_time = ParameterArray[3];
     recover_er = ParameterArray[4];
     recover_time = ParameterArray[5];
   //Time distribution for backcounting  [Process Bar calculation also do here]
     total_time = boil_time + rinse_time + recover_time;
     total_time_1 = total_time/60;                      
     total_time_2 = total_time%60;  
     //  Serial.println(boil_er); Serial.println(boil_time); Serial.println(rinse_er);Serial.println(rinse_time);Serial.println(recover_er);Serial.println(recover_time);Serial.print(total_time_1);Serial.println(total_time_2);
   //Print those 6+2 parameters which are just now read to Nextion display
      Nextion_object.FavNextionParameterUpdate();
   }
}

void EepromClass::Eeprom_PresetSolventWrite(uint8_t subsolvent_no) 
{     
  //Writing & storing values to eeprom & storing to ParameterArray[] array
  uint16_t startAddress = subsolvent_no - 1; 
  for(uint16_t i = startAddress ; i == startAddress; i++) //Only once goes in
   { // Serial.println("i started for 1st time ");
    for (uint8_t j = 0; j < MemorySizeColumn; j++) 
     {      
       writeEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryPresetArray[i][j],ParameterArray[j]);  //Read from Memory Locations
      //  Serial.print("EEPROM Write : "); Serial.println(SolventParameterMemoryPresetArray[i][j]); 
       delay(5);  // Delay between Read operations 
     }
  } 
  delay(100);
  Nextion.print("page 17");  Nextion_object.NextionEndCommand(); page = PresetEditPage;  
}
//--------------------------------------------Preset Read Menu---------------------------
void EepromClass::Eeprom_PresetSolventReadCollective(uint8_t solvent_no) //Assigns all values of preset parameters
{ 
  if (NpPresetFavFlag == 1) // Preset 
   { //Serial.println("For Preset parameters display");
   // Temporary storage for 5 rows of data
      int TempSolventParameterArray[5][6]; //for storing 6x30 parameters locally to array for display //1
      int rowIndex = (solvent_no - 1) * 5; //Start address of each acc to solvent no
    // Read 5 rows starting from the given solvent_no
     for (int i = 0; i < 1; i++) //(int i = 0; i == rowIndex; i++) 
      { 
        for (int j = 0; j < 30; j++) 
        {
         TempSolventParameterArray[i][j] = readEEPROM(EEPROM_I2C_ADDRESS, SolventParameterMemoryPresetArray[rowIndex][j]);
        //  Serial.print("SolventParameterMemoryPresetArray : ");Serial.println(SolventParameterMemoryPresetArray[rowIndex][j]);
        //  Serial.print("TempSolventParameterArray : ");Serial.println(TempSolventParameterArray[i][j]);
         delay(5);
        }
      }
   //Assign values to display on Nextion (n1 - n30)
     int nIndex = 1; // Start from n1-n30
     for (int i = 0; i < 5; i++) 
     { //Serial.println("---------------");
      for (int j = 0; j < 6; j++) 
       {
           String nextionCmd = "n" + String(nIndex) + ".val=" + String(TempSolventParameterArray[i][j]);
          //  Serial.println(nextionCmd);
           Nextion.print(nextionCmd); Nextion_object.NextionEndCommand();
           nIndex++; // Increment to move to next display variable
       }
     }
    // Serial.println("Preset Solvent Parameters loaded and displayed on Nextion.");
   }
}
//--------------------------------------------Favourite Read Menu---------------------------
void EepromClass::Eeprom_FavouriteSolventRead(int FavValues[5]) //Get input as Fav list array and o/p as stores eepromRead values of Fav list parameters sequentially in SolventParameterFavArrayMain[5][6]
{  
  if(NpPresetFavFlag == 2)  // Favourites 
   { 
    uint8_t subsolvent_noIndex;  //= FavValues[i]; Serial.println(subsolvent_noIndex);
    for(uint8_t i = 0; i < MaxFav; i++)  //5 times
     { 
      if(FavValues[i]>0)  //If the List is containing Solvent (is non-0)
        { //Serial.println("yes solvent");
          subsolvent_noIndex = FavValues[i] - 1;
          for(uint8_t j = 0; j < 6; j++)
           {
             SolventParameterFavArrayMain[i][j] = readEEPROM(EEPROM_I2C_ADDRESS,SolventParameterMemoryPresetArray[subsolvent_noIndex][j]); 
             delay(5);  // Delay for stable read operations
            //Serial.println(SolventParameterMemoryPresetArray[subsolvent_noIndex][j]);
            // Serial.println(SolventParameterFavArrayMain[i][j]); //Serial.print("SolventParameterFavArrayMain : ");
            }
        }
      else                //If the List is not containing Solvent (0)
       {  //Serial.println("no solvent");
        for(uint8_t j = 0; j < 6; j++)
         {
           SolventParameterFavArrayMain[i][j] = 0;
          //  Serial.println(SolventParameterFavArrayMain[i][j]);
         }
       }   
     }
    //Print those 5x6 parameters which are just now read to Nextion display
      Nextion_object.NextionParameterUpdate();
   }
}
//-----------------------------------------------Data Menu-------------------------------------------------------------------------------------------------------------------------
/*OLD
void EepromClass::DataMenu_EepromWrite(long SaveValss[6])
{ //Serial.println("eeprom write started ");
  CurrentColIndexVal = EepromSettings_Read(CurrentColIndexAdd);  
  // --- Write 6 values into current active set ---
  for (int j = 0; j < 6; j++)
  {
   EepromData_Write(DataMemoryLocations[CurrentColIndexVal][j], SaveValss[j]);
  //  Serial.print("EepromData_Write : ");  Serial.println(SaveValss[j]);
  }
  // --- Move to next set for next use ---
  CurrentColIndexVal++;
  if(CurrentColIndexVal >= 4) CurrentColIndexVal = 0;
  EepromSettings_Write(CurrentColIndexAdd, CurrentColIndexVal);
  delay(500);

  // Serial.print("CurrentColIndexVal write: ");  Serial.println(CurrentColIndexVal);
  //Serial.println("eeprom write finsished ");

  // --- Refresh display page ---
  Nextion.print("page 22"); Nextion_object.NextionEndCommand();  page = DataCalculationPage;
} 

void EepromClass::DataMenu_EepromRead()
{ /*
   CurrentColIndexVal = EepromSettings_Read(CurrentColIndexAdd);
  //  Serial.print("CurrentColIndexVal Read: "); Serial.println(CurrentColIndexVal);
   // --- Check if all data empty (first time) ---
   bool firstRun = true;
   for (int i = 0; i < 4 && firstRun; i++) 
   {
      for (int j = 0; j < 6; j++) 
       {
           if (EepromData_Read(DataMemoryLocations[i][j]) != 0) 
           {
            firstRun = false;
            break;
           }
       }
   }
   int highlightIndex = firstRun ? 0 : ((CurrentColIndexVal == 0) ? 3 : (CurrentColIndexVal - 1));
   // --- Highlight rows ---
   for (int i = 0; i < 4; i++)
    {
      String colorCommand;
      if (i == highlightIndex) colorCommand = "ts" + String(i) + ".pco=46486";  // grey
      else colorCommand = "ts" + String(i) + ".pco=65535";                      // white
      Nextion.print(colorCommand); Nextion_object.NextionEndCommand();
    }
   // --- Display values for all sets ---
   for(int i = 0; i < 4; i++) // 4 rows
   {
      for(int j = 0; j < 6; j++) // 6 columns
       {
           int memoryLocation = DataMemoryLocations[i][j];
           long readValue = EepromData_Read(memoryLocation); 
           float displayValue = readValue / 1000.0;
          //  Serial.print("displayValue Read: "); Serial.println(displayValue);
           DataCalDisplayArray[i][j] = displayValue;
         // Check for the known uninitialized value (0xFFFF from an unwritten memory block)
          // if(readValue == -1 || readValue == -65536 || (readValue > 100000) || (readValue < 0)) //-100000
          //   {
          //     // Serial.println("Initializing unwritten EEPROM location.");
          //     readValue = 0; // Initialize to 0
          //     EepromData_Write(memoryLocation, readValue);
          //   }
           int position = (i * 6) + j + 7;
           String command = "t" + String(position) + ".txt=\"" + String(displayValue, 3) + "\"";
           Nextion.print(command); Nextion_object.NextionEndCommand();
       }
   } 
} */

//rtc read and write
// void EepromClass::SaveRTCtoEEPROM(uint8_t d, uint8_t m, uint16_t y, uint8_t h, uint8_t min)
// {
//     Eeprom_object.EepromSettings_Write(RTC_DAY_ADDR, d);
//     Eeprom_object.EepromSettings_Write(RTC_MONTH_ADDR, m);
//     Eeprom_object.EepromSettings_Write(RTC_YEAR_ADDR, y);
//     Eeprom_object.EepromSettings_Write(RTC_HOUR_ADDR, h);
//     Eeprom_object.EepromSettings_Write(RTC_MIN_ADDR, min);
// }

void EepromClass::SaveRTCtoEEPROM(uint8_t d, uint8_t m, uint16_t y, uint8_t h, uint8_t minute)
{
    EepromSettings_Write(RTC_DAY_ADDR, d);
    EepromSettings_Write(RTC_MONTH_ADDR, m);

    EepromSettings_Write(RTC_YEAR_ADDR, y & 0xFF);        // low byte
    EepromSettings_Write(RTC_YEAR_ADDR + 1, y >> 8);      // high byte

    EepromSettings_Write(RTC_HOUR_ADDR, h);
    EepromSettings_Write(RTC_MIN_ADDR, minute);
}

void EepromClass::ReadRTCfromEEPROM(uint8_t &d, uint8_t &m, uint16_t &y, uint8_t &h, uint8_t &minute)
{
    d = EepromSettings_Read(RTC_DAY_ADDR);
    m = EepromSettings_Read(RTC_MONTH_ADDR);

    uint8_t yl = EepromSettings_Read(RTC_YEAR_ADDR);
    uint8_t yh = EepromSettings_Read(RTC_YEAR_ADDR + 1);
    y = yl | (yh << 8);

    h = EepromSettings_Read(RTC_HOUR_ADDR);
    minute = EepromSettings_Read(RTC_MIN_ADDR);
}

// void EepromClass::ReadRTCfromEEPROM(uint8_t &d, uint8_t &m, uint16_t &y, uint8_t &h, uint8_t &min)
// {
//     d = Eeprom_object.EepromSettings_Read(RTC_DAY_ADDR);
//     m = Eeprom_object.EepromSettings_Read(RTC_MONTH_ADDR);
//     y = Eeprom_object.EepromSettings_Read(RTC_YEAR_ADDR);
//     h = Eeprom_object.EepromSettings_Read(RTC_HOUR_ADDR);
//     min = Eeprom_object.EepromSettings_Read(RTC_MIN_ADDR);
// }

void EepromClass::DataMenu_ResetEepromWrite() //instead of 2d array made 1d array
{
  for (uint8_t i = 0; i < TotalDataRC; i++)
   {
    // Serial.print("data "); Serial.print(i); Serial.print(" : "); Serial.println(data[i]);
    EepromData_Write(DataMemoryLocations[i], 0);
   }
   Nextion.print("b2.pco=0");  Nextion_object.NextionEndCommand();  //button text change to black again
}

void EepromClass::DataMenu_EepromWrite(uint32_t data[]) //instead of 2d array made 1d array
{
  for (uint8_t i = 0; i < TotalDataRC; i++)
   {
    // Serial.print("data "); Serial.print(i); Serial.print(" : "); Serial.println(data[i]);
    EepromData_Write(DataMemoryLocations[i], data[i]);
   }
   Nextion.print("b2.pco=0");  Nextion_object.NextionEndCommand();  //button text change to black again

  //  Serial.print("data : "); Serial.println(EepromData_Read(DataMemoryLocations[3]));
}

void EepromClass::DataMenu_EepromRead() //  Nextion.print("f1.txt=\"" + String(EepromData_Read(DataMemoryLocations[3])) + "\""); Nextion_object.NextionEndCommand();   
{
  // Row 1
  Nextion.print("x11.val=" + String(EepromData_Read(DataMemoryLocations[0]))); Nextion_object.NextionEndCommand();
  Nextion.print("x12.val=" + String(EepromData_Read(DataMemoryLocations[1]))); Nextion_object.NextionEndCommand();
  Nextion.print("x13.val=" + String(EepromData_Read(DataMemoryLocations[2]))); Nextion_object.NextionEndCommand();
  
  // FAT 1  ---- format to 0.000
  {
    float fat1 = EepromData_Read(DataMemoryLocations[3]) / 10000.0;
    Nextion.print("f1.txt=\"" + String(fat1, 3) + "\"");   // 3 decimal places
    Nextion_object.NextionEndCommand();
  }
  
  // Row 2
  Nextion.print("x21.val=" + String(EepromData_Read(DataMemoryLocations[4]))); Nextion_object.NextionEndCommand();
  Nextion.print("x22.val=" + String(EepromData_Read(DataMemoryLocations[5]))); Nextion_object.NextionEndCommand();
  Nextion.print("x23.val=" + String(EepromData_Read(DataMemoryLocations[6]))); Nextion_object.NextionEndCommand();
  
  // FAT 2
  {
    float fat2 = EepromData_Read(DataMemoryLocations[7]) / 10000.0;
    Nextion.print("f2.txt=\"" + String(fat2, 3) + "\"");
    Nextion_object.NextionEndCommand();
  }
  
  // Row 3
  Nextion.print("x31.val=" + String(EepromData_Read(DataMemoryLocations[8]))); Nextion_object.NextionEndCommand();
  Nextion.print("x32.val=" + String(EepromData_Read(DataMemoryLocations[9]))); Nextion_object.NextionEndCommand();
  Nextion.print("x33.val=" + String(EepromData_Read(DataMemoryLocations[10]))); Nextion_object.NextionEndCommand();
  
  // FAT 3
  {
    float fat3 = EepromData_Read(DataMemoryLocations[11]) / 10000.0;
    Nextion.print("f3.txt=\"" + String(fat3, 3) + "\"");
    Nextion_object.NextionEndCommand();
  }
  
  // Row 4
  Nextion.print("x41.val=" + String(EepromData_Read(DataMemoryLocations[12]))); Nextion_object.NextionEndCommand();
  Nextion.print("x42.val=" + String(EepromData_Read(DataMemoryLocations[13]))); Nextion_object.NextionEndCommand();
  Nextion.print("x43.val=" + String(EepromData_Read(DataMemoryLocations[14]))); Nextion_object.NextionEndCommand();
  
  // FAT 4
  {
    float fat4 = EepromData_Read(DataMemoryLocations[15]) / 10000.0;
    Nextion.print("f4.txt=\"" + String(fat4, 3) + "\"");
    Nextion_object.NextionEndCommand();
  }
  
  // Row 5
  Nextion.print("x51.val=" + String(EepromData_Read(DataMemoryLocations[16]))); Nextion_object.NextionEndCommand();
  Nextion.print("x52.val=" + String(EepromData_Read(DataMemoryLocations[17]))); Nextion_object.NextionEndCommand();
  Nextion.print("x53.val=" + String(EepromData_Read(DataMemoryLocations[18]))); Nextion_object.NextionEndCommand();
  
  // FAT 5
  {
    float fat5 = EepromData_Read(DataMemoryLocations[19]) / 10000.0;
    Nextion.print("f5.txt=\"" + String(fat5, 3) + "\"");
    Nextion_object.NextionEndCommand();
  }

  // Row 6
  Nextion.print("x61.val=" + String(EepromData_Read(DataMemoryLocations[20]))); Nextion_object.NextionEndCommand();
  Nextion.print("x62.val=" + String(EepromData_Read(DataMemoryLocations[21]))); Nextion_object.NextionEndCommand();
  Nextion.print("x63.val=" + String(EepromData_Read(DataMemoryLocations[22]))); Nextion_object.NextionEndCommand();
  
  // FAT 6
  {
    float fat6 = EepromData_Read(DataMemoryLocations[23]) / 10000.0;
    Nextion.print("f6.txt=\"" + String(fat6, 3) + "\"");
    Nextion_object.NextionEndCommand();
 }
}
//---------------------------Data 4 byte-----------------------------------------------
void EepromClass::EepromData_Write(unsigned int eeaddress, long data)
{
  Wire.beginTransmission(EEPROM_I2C_ADDRESS);
  Wire.write((eeaddress >> 8) & 0xFF);  // MSB of address
  Wire.write(eeaddress & 0xFF);         // LSB of address

  // Write 4 bytes (LSB first)
  Wire.write((byte)(data & 0xFF));         // Byte 0
  Wire.write((byte)((data >> 8) & 0xFF));  // Byte 1
  Wire.write((byte)((data >> 16) & 0xFF)); // Byte 2
  Wire.write((byte)((data >> 24) & 0xFF)); // Byte 3

  Wire.endTransmission();
  delay(20); // EEPROM write cycle time 10
}

long EepromClass::EepromData_Read(unsigned int eeaddress)
{
  long data = 0;
  Wire.beginTransmission(EEPROM_I2C_ADDRESS);
  Wire.write((eeaddress >> 8) & 0xFF);   // MSB of address
  Wire.write(eeaddress & 0xFF);          // LSB of address
  Wire.endTransmission();
  Wire.requestFrom(EEPROM_I2C_ADDRESS, 4);    // Request 4 bytes

  if (Wire.available() >= 4)
  {
    data = ((long)Wire.read());          // Byte 0 (LSB)
    data |= ((long)Wire.read() << 8);    // Byte 1
    data |= ((long)Wire.read() << 16);   // Byte 2
    data |= ((long)Wire.read() << 24);   // Byte 3 (MSB)
  }
  return data;
}

// */
/*
//---------------------------Data 2 byte-----------------------------------------------
void EepromClass::EepromData_Write(unsigned int eeaddress,int data)
{
 Wire.beginTransmission(EEPROM_I2C_ADDRESS);
 Wire.write((eeaddress >> 8) & 0xFF);  // MSB
 Wire.write(eeaddress & 0xFF);         // LSB
 Wire.write((data >> 8) & 0xFF);       // MSB of data
 Wire.write(data & 0xFF);              // LSB of data
 Wire.endTransmission();
 delay(25);
}

int EepromClass::EepromData_Read(unsigned int eeaddress) 
{
    int result = 0;
    Wire.beginTransmission(EEPROM_I2C_ADDRESS);
    Wire.write((eeaddress >> 8) & 0xFF);   // MSB
    Wire.write(eeaddress & 0xFF);          // LSB
    Wire.endTransmission();

    Wire.requestFrom(EEPROM_I2C_ADDRESS, 2);    // Request 2 bytes
    if (Wire.available() >= 2) {
        byte msb = Wire.read();
        byte lsb = Wire.read();
        result = (msb << 8) | lsb; // Combine MSB and LSB into a single integer
    }
    return result;
} */

//---------------------------------------------------------------------------------------Main EEPROM Read & Write---------------------------------------------------------------------
int writeEEPROM(int deviceaddress, unsigned int eeaddress, int data) //Main Write
{
  int dat[2];
  dat[0] = data / 10;
  dat[1] = data % 10;
  Wire.beginTransmission(deviceaddress);
  Wire.write((eeaddress >> 8) & 0xFF);  // MSB
  Wire.write(eeaddress & 0xFF);         // LSB
  Wire.write(dat[0]);
  Wire.write(dat[1]);
  uint8_t status = Wire.endTransmission();  // Capture return status for error checking
  if (status != 0) {
    // I2C communication error detected - log for debugging
    // Serial.print("I2C Write Error at address 0x"); Serial.print(eeaddress, HEX); Serial.print(" Status: "); Serial.println(status);
  }
  delay(25);  // EEPROM write cycle time
  return status;  // Return I2C status for error handling
}

int readEEPROM(int deviceaddress, unsigned int eeaddress) //Main Read
{
  int rdata[2] = {0, 0};  // Initialize to prevent undefined values
  uint8_t status = 0;
  
  status = Wire.endTransmission();  // Check if address write was successful
  Wire.beginTransmission(deviceaddress);
  Wire.write((eeaddress >> 8) & 0xFF);   // MSB
  Wire.write(eeaddress & 0xFF);          // LSB
  status = Wire.endTransmission();
  
  if (status != 0) {
    // I2C address transmission error
    // Serial.print("I2C Read Error at address 0x"); Serial.print(eeaddress, HEX); Serial.print(" Status: "); Serial.println(status);
    return 0;  // Return 0 on error
  }
  
  delay(5);  // Give EEPROM time to prepare data for reading
  Wire.requestFrom(deviceaddress, 2);    // Request 2 bytes
  
  if (Wire.available() >= 2) 
  {
    rdata[0] = Wire.read();
    rdata[1] = Wire.read();
  }
  int result = rdata[0] * 10 + rdata[1]; // Combine the two bytes into an integer
  return result;
}
//-------------------1 byte data------------Settings(AutoVac,TempCalib)-------------------------------------Settings Menu--------------------------------------------------------------------------------
int EepromClass::EepromSettings_Write(unsigned int eeaddress,int data)
{
  // Serial.println(data);
  Wire.beginTransmission(EEPROM_I2C_ADDRESS);
  Wire.write((eeaddress >> 8) & 0xFF);  // MSB
  Wire.write(eeaddress & 0xFF);         // LSB
  Wire.write(data);
  Wire.endTransmission();
  delay(25);
  // Serial.println("data Write: ");Serial.println(data);
}

int EepromClass::EepromSettings_Read(unsigned int eeaddress)
{
  uint16_t result;
  Wire.beginTransmission(EEPROM_I2C_ADDRESS);
  Wire.write((eeaddress >> 8) & 0xFF);   // MSB
  Wire.write(eeaddress & 0xFF);          // LSB
  Wire.endTransmission();
  
  Wire.requestFrom(EEPROM_I2C_ADDRESS, 1);   
   if (Wire.available() >= 1) 
   { 
     result = Wire.read();
   }
  //  Serial.print("data Read : ");Serial.println(result);
   return result;
}
//-----------------------------2 bytes data--------------------------------------------------------Favourites Menu--------------------------------------------------------------------------------
int EepromClass::EepromFavs_Write(unsigned int eeaddress,int data)
{
  int dat[2];
  dat[0] = data / 10;
  dat[1] = data % 10;
  Wire.beginTransmission(EEPROM_I2C_ADDRESS);
  Wire.write((eeaddress >> 8) & 0xFF);  // MSB
  Wire.write(eeaddress & 0xFF);         // LSB
  Wire.write(dat[0]);
  Wire.write(dat[1]);
  Wire.endTransmission();
  delay(25);
 
}

int EepromClass::EepromFavs_Read(unsigned int eeaddress)
{
  int rdata[2];
  Wire.beginTransmission(EEPROM_I2C_ADDRESS);
  Wire.write((eeaddress >> 8) & 0xFF);   // MSB
  Wire.write(eeaddress & 0xFF);          // LSB
  Wire.endTransmission();
  
  Wire.requestFrom(EEPROM_I2C_ADDRESS, 2);    // Request 2 bytes
  if (Wire.available() >= 2) 
  {
    rdata[0] = Wire.read();
    rdata[1] = Wire.read();
  }
  int result = rdata[0] * 10 + rdata[1]; // Combine the two bytes into an integer
  // Serial.println(result);
  return result;
}
//-------------------------------------------------------------------------------------------
void EepromClass::FactoryReset()
{
  // Buzzer beep
  BuzzFlag = 1;
  Buzzer_object.Buzzer_TickBeep(2500, 500, 1);

  // ---------------------------
  // RESET NEW PROCESS (NP) PARAMETERS WITH DEFAULT VALUES
  // ---------------------------
  for (int i = 0; i < MemorySizeRowNP; i++)
  {
    for (int j = 0; j < MemorySizeColumn; j++)
    {
      EepromFavs_Write(SolventParameterMemoryNPArray[i][j], SolventParameterNPArrayMainFacRst[i][j]); //kishan changed EepromFavs_Write(SolventParameterMemoryNPArray[i][j], 0);  // ❌ Writing zeros
      delay(5);
    }
  }

  // ---------------------------
  // RESET PRESET PARAMETERS WITH DEFAULT VALUES
  // ---------------------------
  for (int i = 0; i < MemorySizeRowP; i++)
  {
    for (int j = 0; j < MemorySizeColumn; j++)
    {
      EepromFavs_Write(SolventParameterMemoryPresetArray[i][j], SolventParameterPresetArrayFacRst[i][j]); // kishan EepromFavs_Write(SolventParameterMemoryPresetArray[i][j], 0);  // ❌ Writing zeros
      delay(5);
    }
  }

  // ---------------------------
  // RESET FAVORITES
  // ---------------------------
  for (int i = 0; i < MaxFav; i++)
  {
    EepromFavs_Write(FavMemory[i], 0);
    delay(5);
  }

  // ---------------------------
  // RESET SETTINGS
  // ---------------------------
  Recieved_SensorFlag = 1;  // sensor flag not stored

  // AutoVac timers → 0
  autoVacDuration1 = 0;
  autoVacDuration2 = 0;
  autoVacDuration3 = 0;
  EepromSettings_Write(VacSetMemory1, 0);
  EepromSettings_Write(VacSetMemory2, 0);
  EepromSettings_Write(VacSetMemory3, 0);

  // Cycle count → 0
  CycleCount = 0;
  EepromSettings_Write(CycleCountMemory, 0);

  // Recovery acknowledgement reset
  writeEEPROM(EEPROM_I2C_ADDRESS, RecoveryAcknowledgedMemory, 0);

  // Favorite list last index reset
  writeEEPROM(EEPROM_I2C_ADDRESS, LAST_FAV_INDEX_MEM, 0);

  // ---------------------------
  // RESET DATA CALCULATION EEPROM (24 values)
  // ---------------------------
  for (int i = 0; i < TotalDataRC; i++)
  {
    EepromData_Write(DataMemoryLocations[i], 0);
    delay(5);
  }

  // ---------------------------
  // PAGE CHANGE TO SETTINGS MENU
  // ---------------------------
  delay(500);  // Allow time for EEPROM writes to complete
//   BuzCTFlag = 0;
// BuzzFlag = 0;
// // digitalWrite(BuzzerPin, LOW);
  Nextion.print("page 23");  Nextion_object.NextionEndCommand(); //kishan changed Nextion.print("page 24");  Nextion_object.NextionEndCommand();
  page = SettingPage;
}

EepromClass Eeprom_object = EepromClass();