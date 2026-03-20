//FAS060 EEPROM Code [AT24CM02] ::  V.1.1 | V.1.2 | V.1.3-1 |  V.1.3-2| V1.3-5 || V1.3-5.3
//--------------Comments on UPDATES!
//09 Jan 26 : 
//20 Nov - data cal & display logic change thus changed the loc!
//10 Oct 25 [latest] - memory loc upgrade - jst need to see fav/pre/np memory
//Jan - Feb 2025 
//Dec - Data Menu Initilised to 0 [Completed!]
//Sept - Dec 2024
// -------------------------------------
//8 * 6 Solvents    : 2-96
//8  * 5 * 6 Presets : 98-576
//5 * 6 Favourites : 806-814 
//Auto Vac = 872,874,876
//cycle count = 804
//Temp Calib : 578-589
//Data Calculation : 916-1008                 || old-916-1008,910          818-910  ,915           // 818 - 865, 870   //for 6 values & 4 columns
//------------------------------------------------------------------------------------------------------------------------
// (2Mb)256KB (kilobytes) :     Memory Location     : Total Locations
// Blank                  :         0               :        1
// New Process            :       1 - 48            :       48
// Preset                 :       98-576            :      8*5*6
// Favourites             :    806-814 , 816        :       5*6
// Settings               :   578-589,804,800-802   :                                                     || 800 - 802
// Data                   :       916-1008          :       24 || 
// RecoveryTank           :          885            :        1
// Others                 :                         :        
//------------------------------------------------------------------------------------------------------------------------
// { [0][0], [0][1], [0][2], [0][3], [0][4], [0][5] },  // Solvent 1
// { [1][0], [1][1], [1][2], [1][3], [1][4], [1][5] },  // Solvent 2
// { [2][0], [2][1], [2][2], [2][3], [2][4], [2][5] },  // Solvent 3
// { [3][0], [3][1], [3][2], [3][3], [3][4], [3][5] },  // Solvent 4
// { [4][0], [4][1], [4][2], [4][3], [4][4], [4][5] },  // Solvent 5
// { [5][0], [5][1], [5][2], [5][3], [5][4], [5][5] },  // Solvent 6
// { [6][0], [6][1], [6][2], [6][3], [6][4], [6][5] },  // Solvent 7
// { [7][0], [7][1], [7][2], [7][3], [7][4], [7][5] }   // Solvent 8
//---------------------------------------------------------------------------------------------------------------------------
#include <Wire.h>

#define I2cEepromDevice 0x50  // Address of 24LC256 EEPROM chip
// #define LAST_OVERWRITTEN_ROW_ADDR 910   //915   //870  // EEPROM address for last overwritten row FOR DATA MENU
#define LAST_FAV_INDEX_MEM 816  // EEPROM location to store last written index
#define TotalDataRC 24


void writeEEPROM();
void readEEPROM();
void DataMemoryInitialise();
void DataMemoryAssign();

//Variable defination
uint16_t MemorySizeRowNP = 8,MemorySizeRowP = 40, MemorySizeColumn = 6;
bool Flag = 0;

// int SolventParameterPresetArray[40][6] = 
// {
//   { 1, 1, 1, 1, 1, 1 },  // Solvent 1.1
//   { 1, 1, 1, 1, 1, 1 },  // Solvent 1.2
//   { 1, 1, 1, 1, 1, 1 },  // Solvent 1.3
//   { 1, 1, 1, 1, 1, 1 },  // Solvent 1.4
//   { 1, 1, 1, 1, 1, 1 },  // Solvent 1.5

//   { 2, 2, 2, 2, 2, 2 },  // Solvent 2.1
//   { 2, 2, 2, 2, 2, 2 },  // Solvent 2.2
//   { 2, 2, 2, 2, 2, 2 },  // Solvent 2.3
//   { 2, 2, 2, 2, 2, 2 },  // Solvent 2.4
//   { 2, 2, 2, 2, 2, 2 },  // Solvent 2.5

//   { 3, 3, 3, 3, 3, 3 },  // Solvent 3.1
//   { 3, 3, 3, 3, 3, 3 },  // Solvent 3.2
//   { 3, 3, 3, 3, 3, 3 },  // Solvent 3.3
//   { 3, 3, 3, 3, 3, 3 },  // Solvent 3.4
//   { 3, 3, 3, 3, 3, 3 },  // Solvent 3.5

//   { 4, 4, 4, 4, 4, 4 },  // Solvent 4.1
//   { 4, 4, 4, 4, 4, 4 },  // Solvent 4.2
//   { 4, 4, 4, 4, 4, 4 },  // Solvent 4.3
//   { 4, 4, 4, 4, 4, 4 },  // Solvent 4.4
//   { 4, 4, 4, 4, 4, 4 },  // Solvent 4.5

//   { 5, 5, 5, 5, 5, 5 },  // Solvent 5.1
//   { 5, 5, 5, 5, 5, 5 },  // Solvent 5.2
//   { 5, 5, 5, 5, 5, 5 },  // Solvent 5.3
//   { 5, 5, 5, 5, 5, 5 },  // Solvent 5.4
//   { 5, 5, 5, 5, 5, 5 },  // Solvent 5.5

//   { 6, 6, 6, 6, 6, 6 },  // Solvent 6.1
//   { 6, 6, 6, 6, 6, 6 },  // Solvent 6.2
//   { 6, 6, 6, 6, 6, 6 },  // Solvent 6.3
//   { 6, 6, 6, 6, 6, 6 },  // Solvent 6.4
//   { 6, 6, 6, 6, 6, 6 },  // Solvent 6.5

//   { 7, 7, 7, 7, 7, 7 },  // Solvent 7.1
//   { 7, 7, 7, 7, 7, 7 },  // Solvent 7.2
//   { 7, 7, 7, 7, 7, 7 },  // Solvent 7.3
//   { 7, 7, 7, 7, 7, 7 },  // Solvent 7.4
//   { 7, 7, 7, 7, 7, 7 },  // Solvent 7.5

//   { 8, 8, 8, 8, 8, 8 },  // Solvent 8.1
//   { 8, 8, 8, 8, 8, 8 },  // Solvent 8.2
//   { 8, 8, 8, 8, 8, 8 },  // Solvent 8.3
//   { 8, 8, 8, 8, 8, 8 },  // Solvent 8.4
//   { 8, 8, 8, 8, 8, 8 }   // Solvent 8.5
// };

int SolventParameterNPArrayMain[4][6] = 
{
    {4, 30, 4, 60, 2, 10 },    // Solvent 1
    {5, 5, 5, 5, 5, 5 },       // Solvent 2
    {5, 5, 5, 5, 5, 5 },       // Solvent 3
    {5, 5, 5, 5, 5, 5 }       // Solvent 4
    // {5, 5, 5, 5, 5, 5 },       // Solvent 5
    // {5, 5, 5, 5, 5, 5 },       // Solvent 6
    // {5, 5, 5, 5, 5, 5 },       // Solvent 7
    // {5, 5, 5, 5, 5, 5 }        // Solvent 8
};

int SolventParameterMemoryNPArray[4][6] =
{
  {2, 4, 6, 8, 10, 12},      // Solvent 1 
  {14, 16, 18, 20, 22, 24},  // Solvent 2 
  {26, 28, 30, 32, 34, 36},  // Solvent 3 
  {38, 40, 42, 44, 46, 48}  // Solvent 4 
  // {50, 52, 54, 56, 58, 60},  // Solvent 5 
  // {62, 64, 66, 68, 70, 72},  // Solvent 6 
  // {74, 76, 78, 80, 82, 84},  // Solvent 7 
  // {86, 88, 90, 92, 94, 96}   // Solvent 8 
};

int SolventParameterPresetArray[20][6] = 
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
  { 4, 30, 4, 60, 2, 10 }  // Solvent 4.5
  // { 4, 30, 4, 60, 2, 10 },  // Solvent 5.1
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

int SolventParameterMemoryPresetArray[20][6] = 
{//[0,0]                  [0,5]
  {98, 100, 102, 104, 106, 108},      // Solvent 1.1  -  Pet Eth 60-80          
  {110, 112, 114, 116, 118, 120},     // Solvent 1.2  -  Pet Eth 60-80
  {122, 124, 126, 128, 130, 132},     // Solvent 1.3  -  Pet Eth 60-80
  {134, 136, 138, 140, 142, 144},     // Solvent 1.4  -  Pet Eth 60-80
  {146, 148, 150, 152, 154, 156},     // Solvent 1.5  -  Pet Eth 60-80
  {158, 160, 162, 164, 166, 168},     // Solvent 2.1  -  Pet Eth 40-60
  {170, 172, 174, 176, 178, 180},     // Solvent 2.2  -  Pet Eth 40-60
  {182, 184, 186, 188, 190, 192},     // Solvent 2.3  -  Pet Eth 40-60
  {194, 196, 198, 200, 202, 204},     // Solvent 2.4  -  Pet Eth 40-60
  {206, 208, 210, 212, 214, 216},     // Solvent 2.5  -  Pet Eth 40-60
  {218, 220, 222, 224, 226, 228},     // Solvent 3.1  -  n-Hexane
  {230, 232, 234, 236, 238, 240},     // Solvent 3.2  -  n-Hexane
  {242, 244, 246, 248, 250, 252},     // Solvent 3.3  -  n-Hexane
  {254, 256, 258, 260, 262, 264},     // Solvent 3.4  -  n-Hexane
  {266, 268, 270, 272, 274, 276},     // Solvent 3.5  -  n-Hexane
  {278, 280, 282, 284, 286, 288},     // Solvent 4.1  -  Acetone
  {290, 292, 294, 296, 298, 300},     // Solvent 4.2  -  Acetone
  {302, 304, 306, 308, 310, 312},     // Solvent 4.3  -  Acetone
  {314, 316, 318, 320, 322, 324},     // Solvent 4.4  -  Acetone
  {326, 328, 330, 332, 334, 336}    // Solvent 4.5  -  Acetone
  // {338, 340, 342, 344, 346, 348},     // Solvent 5.1  -  Ethanol
  // {350, 352, 354, 356, 358, 360},     // Solvent 5.2  -  Ethanol
  // {362, 364, 366, 368, 370, 372},     // Solvent 5.3  -  Ethanol
  // {374, 376, 378, 380, 382, 384},     // Solvent 5.4  -  Ethanol
  // {386, 388, 390, 392, 394, 396},     // Solvent 5.5  -  Ethanol
  // {398, 400, 402, 404, 406, 408},     // Solvent 6.1  -  Chloroform
  // {410, 412, 414, 416, 418, 420},     // Solvent 6.2  -  Chloroform
  // {422, 424, 426, 428, 430, 432},     // Solvent 6.3  -  Chloroform
  // {434, 436, 438, 440, 442, 444},     // Solvent 6.4  -  Chloroform
  // {446, 448, 450, 452, 454, 456},     // Solvent 6.5  -  Chloroform
  // {458, 460, 462, 464, 466, 468},     // Solvent 7.1  -  Toluene
  // {470, 472, 474, 476, 478, 480},     // Solvent 7.2  -  Toluene
  // {482, 484, 486, 488, 490, 492},     // Solvent 7.3  -  Toluene
  // {494, 496, 498, 500, 502, 504},     // Solvent 7.4  -  Toluene
  // {506, 508, 510, 512, 514, 516},     // Solvent 7.5  -  Toluene
  // {518, 520, 522, 524, 526, 528},     // Solvent 8.1  -  Custom
  // {530, 532, 534, 536, 538, 540},     // Solvent 8.2  -  Custom
  // {542, 544, 546, 548, 550, 552},     // Solvent 8.3  -  Custom
  // {554, 556, 558, 560, 562, 564},     // Solvent 8.4  -  Custom
  // {566, 568, 570, 572, 574, 576}      // Solvent 8.5  -  Custom
 //[39,0]                 [39,5]
};

//FAVOURITES ARRAY
uint8_t MaxFav = 5, MaxAutoVac=3;
int FavMemory1 = 806, FavMemory2 = 808, FavMemory3 = 810, FavMemory4 = 812, FavMemory5 = 814;
int FavMemory[5] = { FavMemory1, FavMemory2, FavMemory3, FavMemory4, FavMemory5 };
int FavValues[5] = {0,0,0,0,0};  //FavValue1, FavValue2, FavValue3, FavValue4, FavValue5

//SETTINGS
#define CycleCountMemory = 804
bool CycleCount=0;
int TempCalibSignMemory1 = 578, TempCalibSignMemory2 = 580, TempCalibSignMemory3 = 582, TempCalibSignMemory4 = 584, TempCalibSignMemory5 = 586, TempCalibSignMemory6 = 588;
int TempCalibMemory1 = 579,     TempCalibMemory2 = 581,     TempCalibMemory3 = 583,     TempCalibMemory4 = 585,     TempCalibMemory5 = 587,     TempCalibMemory6 = 589;
int AutoVacMemory[3]={800,801,802};
// int AutoVacMemory[3]={872,874,876};  //since used 2 byte data but in real 1 byte is req
int AutoVacValues[3]={25,15,30};//{20, 25, 30};  //20,25,30
int RecoveryAcknowledgedMemory=875;

//DATA
#define DataStartAddress 916  //818
#define DataROWS 4
#define DataCOLS 6

// int DataMemoryLocations[4][6] = //new!!!
// {
//   {916, 920, 924, 928, 932, 936},   // Row 1
//   {940, 944, 948, 952, 956, 960},   // Row 2
//   {964, 968, 972, 976, 980, 984},   // Row 3
//   {988, 992, 996, 1000, 1004, 1008} // Row 4
// };
int DataMemoryLocations[24] = 
{
  916, 920, 924, 928, 932, 936,   // Row 1 (W11–W16)
  940, 944, 948, 952, 956, 960,   // Row 2 (W21–W26)
  964, 968, 972, 976, 980, 984,   // Row 3 (W31–W36)
  988, 992, 996, 1000, 1004, 1008 // Row 4 (W41–W46)
};

void setup() 
{
  Serial.begin(9600);
  Wire.begin();  
  Serial.println("FAS060 EEPROM V.1.3 Jan 26");

  // //Clears EEPROM Memory
  //  ClearI2cEeprom();
  //  delay(500);
  //Write FAS060 EEPROM Values
   eepromWriteValues();
}

void loop() 
{
 //  eepromReadValues();
}

void eepromWriteValues()
{
 //Writing data of New Process
  for (static int i = 0; i < MemorySizeRowNP; i++)
   {
     for (int j = 0; j < MemorySizeColumn; j++)
      {
        writeEEPROM(I2cEepromDevice, SolventParameterMemoryNPArray[i][j], SolventParameterNPArrayMain[i][j]);
        delay(5);  // Delay between write operations
      }
   }
 //Writing data of Preset
   for (static int i = 0; i < MemorySizeRowP; i++)
   {
     for ( int j = 0; j < MemorySizeColumn; j++)
      {
        writeEEPROM(I2cEepromDevice, SolventParameterMemoryPresetArray[i][j], SolventParameterPresetArray[i][j]);
        delay(5);  // Delay between write operations
      }
   }
 
 //Writing Favourites 
   for (int i = 0; i < MaxFav; i++)
   {
     writeEEPROM(I2cEepromDevice, FavMemory[i], FavValues[i]);
     delay(5);  // Delay between write operations
   }
 //Writing data of Settings
 //Writing Automatic Vacuum
   for (static int i = 0; i < MaxAutoVac; i++)
   {
     writeEEPROMAutoVac(AutoVacMemory[i], AutoVacValues[i]);
    //  int a = readEEPROMAutoVac(I2cEepromDevice, AutoVacMemory[i]);
    //  Serial.println(a);
     delay(5);  // Delay between write operations
   }
  //Writing Cycle count
   for (int i = 0; i < 1; i++)
   {
     writeEEPROM(I2cEepromDevice, 804, CycleCount);
     delay(5);  // Delay between write operations
   }
  //Temperature Calibration
    EepromSet_CalibTempWrite();
 //Data Display
   DataMemoryInitialise(); //to 0 
  // writeEEPROM(I2cEepromDevice, LAST_OVERWRITTEN_ROW_ADDR, 0);  //Last Row Value for rewritting
  writeEEPROM(I2cEepromDevice,RecoveryAcknowledgedMemory, 0);//Recovery acknowlade msg!
  writeEEPROM(I2cEepromDevice, LAST_FAV_INDEX_MEM, 0); //for fav list

 Serial.println("EEPROM Write Finished for FAS060 V.1.3");  //At end just comment all serials
}

void DataMemoryInitialise() //916-1008                   //4bytes loc -> [818 to 910/914]       //to 818-864 = 0->2bytes ||  
{
  for (uint8_t i = 0; i < TotalDataRC; i++)
   {
    writeEEPROM4byte(I2cEepromDevice, DataMemoryLocations[i], 0L); // Write 0 to each location
   }
}

void DataMemoryAssign()
{
  for (int i = 0; i < DataROWS; i++) 
  {
    for (int j = 0; j < DataCOLS; j++) 
    {
      writeEEPROM4byte(I2cEepromDevice, DataMemoryLocations[i], 0L); // Write 0 to each location
      delay(5); // Prevent EEPROM wear
    }
  }
  // Serial.println("Data EEPROM locations 818-865 initialized to 0.");
  // DataMemoryRead();
}

void DataMemoryRead() //For Data ::commemted
{
    // int readDataArray[DataROWS][DataCOLS]; // Array to store the read values
    // for (int i = 0; i < DataROWS; i++) 
    // {
    //     for (int j = 0; j < DataCOLS; j++) 
    //     {
    //         int address = DataMemoryLocations[i]; // Get the EEPROM address from the locations array
    //         readDataArray[i][j] = readEEPROM4byte(I2cEepromDevice,DataMemoryLocations[i][j]); // Read the value from EEPROM  , address
    //         // Serial.println(readDataArray[i][j]);
    //         delay(5); // Prevent EEPROM wear
    //     }
    // }

    // // Display the read values (optional)
    // Serial.println("Reading values from EEPROM:");
    // for (int i = 0; i < DataROWS; i++) 
    // {
    //     for (int j = 0; j < DataCOLS; j++) 
    //     {
    //         Serial.print(readDataArray[i][j]);
    //         Serial.print("\t"); // Separate values with a tab for better formatting
    //     }
    //     Serial.println(); // Newline for each row
    // }
}

void eepromReadValues()
{
 if(!Flag)
  {
  //New Process Read
   for (static int i = 0; i < MemorySizeRowNP; i++)
    {
      for ( int j = 0; j < MemorySizeColumn; j++)
      {
        SolventParameterNPArrayMain[i][j] = readEEPROM(I2cEepromDevice, SolventParameterMemoryNPArray[i][j], SolventParameterNPArrayMain[i][j]);
        delay(5);  // Delay between write operations
        // Serial.print("EEPROM Stored Read NP : "); Serial.println(SolventParameterNPArrayMain[i][j]);
      }
    }
    //Preset Read
    for (static int i = 0; i < MemorySizeRowP; i++)
    {
      for ( int j = 0; j < MemorySizeColumn; j++)
      {
        SolventParameterPresetArray[i][j] = readEEPROM(I2cEepromDevice, SolventParameterMemoryPresetArray[i][j],SolventParameterPresetArray[i][j]);
        delay(5);  // Delay between write operations
        // Serial.print("EEPROM Stored Read P : "); Serial.println(SolventParameterPresetArray[i][j]);
      }
    }
    // Serial.println("EEPROM read Finished");
    Flag = true;
  }
}

void EepromSet_CalibTempWrite()  //Write eeprom data :: temp calib by default has 0 error & + sign
{
  //Write :: CalibPos & signFlag values
   writeEEPROM(I2cEepromDevice,TempCalibSignMemory1,0);
   writeEEPROM(I2cEepromDevice,TempCalibMemory1,0);
   writeEEPROM(I2cEepromDevice,TempCalibSignMemory2,0);
   writeEEPROM(I2cEepromDevice,TempCalibMemory2,0);
   writeEEPROM(I2cEepromDevice,TempCalibSignMemory3,0);
   writeEEPROM(I2cEepromDevice,TempCalibMemory3,0);
   writeEEPROM(I2cEepromDevice,TempCalibSignMemory4,0);
   writeEEPROM(I2cEepromDevice,TempCalibMemory4,0);
   writeEEPROM(I2cEepromDevice,TempCalibSignMemory5,0);
   writeEEPROM(I2cEepromDevice,TempCalibMemory5,0);
   writeEEPROM(I2cEepromDevice,TempCalibSignMemory6,0);
   writeEEPROM(I2cEepromDevice,TempCalibMemory6,0);
}

void ClearI2cEeprom()
{
    Serial.println("Clearing EEPROM...");  //total Location
    for (static int addr = 0; addr < 800 + 2; addr++) // Write 0xFF to every address in the EEPROM :: Max size
    {
        writeEEPROM(I2cEepromDevice, addr, 0xFF);
        delay(5); // Delay between write operations
    }
    Serial.println("EEPROM cleared.");
}

void writeEEPROM(int deviceaddress, unsigned int eeaddress, int data)
{
  int dat[2];
  dat[0] = data / 10;
  dat[1] = data % 10;
  Wire.beginTransmission(deviceaddress);
  Wire.write((eeaddress >> 8) & 0xFF);  // MSB
  Wire.write(eeaddress & 0xFF);         // LSB
  Wire.write(dat[0]);
  Wire.write(dat[1]);
  Wire.endTransmission();
  delay(25);
}

int readEEPROM(int deviceaddress, unsigned int eeaddress, int data)
{
  int rdata[2];
  Wire.beginTransmission(deviceaddress);
  Wire.write((eeaddress >> 8) & 0xFF);   // MSB
  Wire.write(eeaddress & 0xFF);          // LSB
  Wire.endTransmission();

  Wire.requestFrom(deviceaddress, 2);    // Request 2 bytes
  if (Wire.available() >= 2)
  {
      rdata[0] = Wire.read();
      rdata[1] = Wire.read();
  }
  int result = rdata[0] * 10 + rdata[1]; // Combine the two bytes into an integer
  return result;
}

//only for auto vac 1 byte data
int readEEPROMAutoVac(unsigned int eeaddress) //Main Read for Auto Vac
{
  uint16_t result;
  Wire.beginTransmission(I2cEepromDevice);
  Wire.write((eeaddress >> 8) & 0xFF);   // MSB
  Wire.write(eeaddress & 0xFF);          // LSB
  Wire.endTransmission();
  
  Wire.requestFrom(I2cEepromDevice, 1);   
   if (Wire.available() >= 1) 
   { 
     result = Wire.read();
   }
  //  Serial.print("data Read : ");Serial.println(result);
   return result;
}

void writeEEPROMAutoVac(unsigned int eeaddress, int data) //Main Read for Auto Vac ::for 1 byte
{
  Wire.beginTransmission(I2cEepromDevice);
  Wire.write((eeaddress >> 8) & 0xFF);  // MSB
  Wire.write(eeaddress & 0xFF);         // LSB
  Wire.write(data);
  Wire.endTransmission();
  delay(25);
}

//--------------------4bytes for Data Menu-----------------------
void writeEEPROM4byte(int deviceaddress, unsigned int eeaddress, long data)
{
  Wire.beginTransmission(deviceaddress);
  Wire.write((eeaddress >> 8) & 0xFF);  // MSB of address
  Wire.write(eeaddress & 0xFF);         // LSB of address

  // Write 4 bytes (LSB first)
  Wire.write((byte)(data & 0xFF));         // Byte 0
  Wire.write((byte)((data >> 8) & 0xFF));  // Byte 1
  Wire.write((byte)((data >> 16) & 0xFF)); // Byte 2
  Wire.write((byte)((data >> 24) & 0xFF)); // Byte 3

  Wire.endTransmission();
  delay(10); // EEPROM write cycle time
}

long readEEPROM4byte(int deviceaddress, unsigned int eeaddress)
{
  long data = 0;

  Wire.beginTransmission(deviceaddress);
  Wire.write((eeaddress >> 8) & 0xFF);   // MSB of address
  Wire.write(eeaddress & 0xFF);          // LSB of address
  Wire.endTransmission();

  Wire.requestFrom(deviceaddress, 4);    // Request 4 bytes

  if (Wire.available() >= 4)
  {
    data = ((long)Wire.read());          // Byte 0 (LSB)
    data |= ((long)Wire.read() << 8);    // Byte 1
    data |= ((long)Wire.read() << 16);   // Byte 2
    data |= ((long)Wire.read() << 24);   // Byte 3 (MSB)
  }

  return data;
}