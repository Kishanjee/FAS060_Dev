#ifndef EEPROM_H
#define EEPROM_H

/* Pet Eth 60-80","Pet Eth 40-60","n-Hexane","Acetone","Ethanol","Chloroform","Toluene","Custom"                 */
//------------------------------------------------------------------------------------------------------------------------
// (2Mb)256KB (kilobytes) :     Memory Location     : Total Locations
// Blank                  :         0               :        1
// New Process            :       1 - 48            :       48
// Preset                 :       98-576            :      8*5*6
// Favourites             :       806-814           :       5*6
// Settings               :   578-589,804,800-802   :                                                     || 800 - 802
// Data                   :       818-865,870       :       6*4 (48)
// RecoveryTankMsg        :         875             :         1
//------------------------------------------------------------------------------------------------------------------------

class EepromClass
{
 public :
 EepromClass();
 
 void Eeprom_Setup();
 void Eeprom_initialise();
 void Eeprom_NpSolventRead(uint8_t);
 void Eeprom_NpSolventWrite(uint8_t);
 void Eeprom_PresetSolventRead(uint8_t);
 void Eeprom_PresetSolventWrite(uint8_t);
 int EepromSettings_Read(unsigned int);
 int EepromSettings_Write(unsigned int, int);
 int EepromFavs_Read(unsigned int);
 int EepromFavs_Write(unsigned int, int);
 void EepromSet_CalibTempRead();
 void EepromSet_CalibTempWrite();
 void Eeprom_DataMenuRead();
//  int EepromData_Write(unsigned int,int);
//  int EepromData_Read(unsigned int);
 void EepromData_Write(unsigned int,long);
 long EepromData_Read(unsigned int);
 void Eeprom_DataMenuWrite(long valuesToSave[6]);
 //void Eeprom_DataMenuWrite(int valuesToSave[6]);
 void Eeprom_FavouriteSolventRead(int FavValues[5]);
 void Eeprom_PresetSolventReadCollective(uint8_t solvent_no);
 void FactoryReset();
  void DataMenu_ResetEepromWrite(); //instead of 2d array made 1d array
 void DataMenu_EepromWrite(uint32_t FinalDataToStore[24]);
 void DataMenu_EepromRead();
 void SaveRTCtoEEPROM(uint8_t d, uint8_t m, uint16_t y, uint8_t h, uint8_t minute);
void ReadRTCfromEEPROM(uint8_t &d, uint8_t &m, uint16_t &y, uint8_t &h, uint8_t &minute);

};

extern EepromClass Eeprom_object;
#endif