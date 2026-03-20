//Include Library
#include "Ext_Var.h"    //11-03-2025
#include "string.h"     //16-03-2025
//Pin Defination
// #define Nextion Serial1

//Note : Auto Vacuum Variables : AutoVacTime1,AutoVacTime2,AutoVacTime3,AutoVacDuration1,AutoVacDuration2,AutoVacDuration3

//Function Declraration
void Nextion_setup();
void Nextion_Communication();
void NextionParameterUpdate();
void FavNextionParameterUpdate();
void NextionParameterFavListUpdate();
void Nextion_Boiling();
void Nextion_Rinsing();
void Nextion_Recovery();
//local functions
void NexDisplay_VariableClear();
void NextionStopProcess();
void Nextion_process_Timing();
void Nextion_ProcessSwitch();
void NextionTicker_Update();
void NextionReset();
void NPProcessParameterCollect();
void PresetProcessParameterCollect();
void PositionSelection();
void ReadCheckBoxStatus();
void FavSubSolventArrayRead();
void sendCheckboxStatusToNextion(uint8_t);
// void addSubsolventToFavorites(uint8_t);
// void removeSubsolventFromFavorites(uint8_t);
void addSubsolventToFavorites(uint8_t subsolvent_no, uint8_t &lastIndex);
void removeSubsolventFromFavorites(uint8_t subsolvent_no, uint8_t &lastIndex);
void UserSolventSelection();
void PresetSolventSelection();
void AssignChkBoxPosition(uint8_t);
void PresetSubSolventSelection();
void SetSensorOverride();
void SetAutoVacDuration();
void SetCycleCount();
void TitleBar();
void Setting_Timing();
void Recieved_CalibTemp();
void SwitchtoUserERFun();
void GarbageDataFlush();
void CalculatedDataSave();
void ReceiveRTCfromNextion();
/*
void DataParaCollect();
void FatCalculation(float W11, float W12, float W13,
                    float W21, float W22, float W23,
                    float W31, float W32, float W33,
                    float W41, float W42, float W43,
                    float W51, float W52, float W53,
                    float W61, float W62, float W63);
void SendFatCalToNextion(long FatSample1_N, long FatSample2_N, long FatSample3_N, long FatSample4_N, long FatSample5_N, long FatSample6_N);
*/
void DisplayParametersNpP();
void DisplayParametersFav();
// void DisplayParametersPreset()  // For Fav List
void RTankRecoveryMsg();
void ExitTestingComponents();
void InitialiseTestingComponents();
void HandleRTankMsgPage(uint8_t );
bool isFavListEmpty(); 
//NEW
void SendToPC();
void ReceiveDataFromNextion();
void AfterCalculateDataRecieve();



//Nextion Variables
uint8_t page = 0, ID = 0, State = 0;
bool posSelectFlag1 = 0, posSelectFlag2 = 0, posSelectFlag3 = 0, posSelectFlag4 = 0, posSelectFlag5 = 0, posSelectFlag6 = 0;
int8_t boil_er = 0, rinse_er = 0, recover_er = 0, energy_mode = 0;                                                           //5,5,3
int16_t boil_time = 0, rinse_time = 0, recover_time = 0, temp_time = 0, total_time = 0, total_time_1 = 0, total_time_2 = 0;  //30,60,10 long
int16_t pctotal_time_1 = 0, pctotal_time_2 = 0;
volatile unsigned int Process_time = 0, Process_energyMode = 0, FiveMinTime = 0;
uint8_t process_flag = 0;                 // [0-Boil,1-Rinse,2-Recover]
bool TimerOnflag = 0, AutoVacOnFlag = 0;  //to turn on the timer
unsigned int AutoVac_StartDuration = 0;
bool Recieved_SensorFlag = 1;  //by default flow sensor ACTIVE!
bool Once = 0;
// uint8_t  //IDselect = 0,
bool ckbox1 = 0, ckbox2 = 0, ckbox3 = 0, ckbox4 = 0, ckbox5 = 0;  //ckboxselect = 0,
// bool FavFlag=0; //0-> Preset , 1->Favourites
bool NameSelectFlag = 0;                                                                           //temp
uint8_t Recieved_SetTime1 = 30, Recieved_SetTime = 0, Recieved_SetTime2 = 30, Recieved_SetER = 5;  //Recieved_SetTime = 30
uint16_t CycleCount = 0;
//FAT Calculation Variables
int current_variable = 11;  // Initialize to W11
long W11, W12, W13; //double
long FatSample1_N;  //_N : to nextion display values
long W21, W22, W23;
long FatSample2_N;
long W31, W32, W33;
long FatSample3_N;
long W41, W42, W43;
long FatSample4_N;
long W51, W52, W53;
long FatSample5_N;
long W61, W62, W63;
long FatSample6_N;
bool eeprom_saveDataFlag = 0;
bool showRecoveryMsg = false;
bool recoveryMsgAcknowledged = false;  // Track if the user pressed OK
bool BuzCTFlag=0,VacCTFlag=0,HeatCTFlag=0;
uint8_t lastIndex=0;
bool messageDisplayed = false;  // Track whether message was already displayed
uint8_t RTankCycleCount = 0;  
bool RTankMsgShown = false;  
//new
String receivedData = "";   // To hold full line from Nextion
float sampleValues[6][4];   // 6 samples × 4 values = 24 floats
bool dataReady = false;



// //Array
// String NPSolventArray[9] = 
// {
//   "           ",
//   "Pet Ether 60-80",
//   "Pet Ether 40-60",
//   "n-Hexane   ",
//   "Custom    ",
//   "Ethanol    ",
//   "Chloroform ",
//   "Toluene    ",
//   "Acetone"
// };

String NPSolventArray[5] = //kishan changed
{
  "           ",
  "Pet Ether 60-80",
  "Pet Ether 40-60",
  "n-Hexane   ",
  "Custom     "
};
bool FavcheckboxesArray[40] = { false };
uint8_t FavouritesSubsolventArray[5] = { 0, 0, 0, 0, 0 };  //changed
uint8_t fifoIndex = 0;                                     // Current index for the FIFO array
String FavouritesSubsolventArrayNames[5] = {};
bool ChkBoxArray[41] = { false };
// String SubSolventArray[41] =  //For the Text display on nextion purpose
//   { " ",                      //blank
//     "Pet Ether 60-80 1", "Pet Ether 60-80 2", "Pet Ether 60-80 3", "Pet Ether 60-80 4", "Pet Ether 60-80 5",
//     "Pet Ether 40-60 1", "Pet Ether 40-60 2", "Pet Ether 40-60 3", "Pet Ether 40-60 4", "Pet Ether 40-60 5",
//     "n-Hexane  1", "n-Hexane 2", "n-Hexane 3", "n-Hexane 4", "n-Hexane 5",
//     // "Acetone  1", "Acetone 2", "Acetone 3", "Acetone 4", "Acetone 5",
//     "Custom 1", "Custom 2", "Custom 3", "Custom 4", "Custom 5",
//     "Ethanol  1", "Ethanol 2", "Ethanol 3", "Ethanol 4", "Ethanol 5",
//     "Chloroform 1", "Chloroform  2", "Chloroform 3", "Chloroform 4", "Chloroform 5",
//     "Toluene 1", "Toluene 2", "Toluene 3", "Toluene 4", "Toluene 5",
//     "Acetone  1", "Acetone 2", "Acetone 3", "Acetone 4", "Acetone 5" 
//   };  //all sub solvent name list

String SubSolventArray[21] =   //For the Text display on nextion purpose    //kishan changed
{
  " ",                      //blank

  "Pet Ether 60-80 1", "Pet Ether 60-80 2", "Pet Ether 60-80 3", "Pet Ether 60-80 4", "Pet Ether 60-80 5",

  "Pet Ether 40-60 1", "Pet Ether 40-60 2", "Pet Ether 40-60 3", "Pet Ether 40-60 4", "Pet Ether 40-60 5",

  "n-Hexane 1", "n-Hexane 2", "n-Hexane 3", "n-Hexane 4", "n-Hexane 5",

  "Custom 1", "Custom 2", "Custom 3", "Custom 4", "Custom 5"
};

// uint8_t FavcheckboxesIndex=0;


//TICKER
Ticker Process_timer(Nextion_process_Timing, 60000, 0, MILLIS);      //  Main Timer 
Ticker Process_Settingtimer(Setting_Timing, 60000, 0, MILLIS);      // Setting Test mode
Ticker Process_SwitchERtimer(SwitchtoUserERFun, 60000, 0, MILLIS);  //300000 :: Switch to user defined ER after 5 min for Sol1 :: later keep this variable for differnt solvent



NextionClass::NextionClass() {}

//DEFINATION
// -----------------------------------------------------------------Setup-----------------------------------------------------------------
void NextionClass::Nextion_setup() 
{
  Nextion.begin(9600);  //Nextion communication
  delay(500);
  Nextion.print("page 0");
  Nextion_object.NextionEndCommand();
  delay(2000);
  Nextion.print("page 1");
  Nextion_object.NextionEndCommand();
  page = HomePage;
}

void NextionClass ::NextionEndCommand() 
{
  Nextion.print("\xFF\xFF\xFF");
  delay(20);   //For proper data communication
}

void GarbageDataFlush()   
{  //Serial.println("GarbageDataFlush");  //CHECK THIS IS CONTINOUSLY PRINTING!!!!!!!!
    // while(Nextion.available() > 0)  //Flush unwanted data commig from nextion
    //  { //Serial.println("GarbageDataFlush");
    //    char waste = Nextion.read();
    //  }
}

void flushNextion()
{
    while (Nextion.available() > 0) 
    {
        Nextion.read(); // discard byte
    }
}
//---------------------------------------------------------Display------------------------------------------------------------------
void NextionClass::Nextion_Communication() 
{

  // -------- RTC PACKET CHECK --------
if (Nextion.available() >= 10)
{
    if (Nextion.peek() == 0x23)
    {
        ReceiveRTCfromNextion();
        return;
    }
}
  // Serial.print("Returning from Details with ID: ");
// Serial.println(ID);
  if (Nextion.available() >= 7)  //  Serial.println("Data recieved");
  {
    // Data : |start_char|page|ID|State|end1|end2|end3|
    char start_char = Nextion.read();  // Initial char read  // Serial.print("start_char :"); Serial.println(start_char);
    if (start_char == 'e')             // Initial char
    {                                  //Data Buffer from Nextion to controller
      page = Nextion.read();
      ID = Nextion.read();
      State = Nextion.read();
      uint8_t end1 = Nextion.read();  //discard
      uint8_t end2 = Nextion.read();  //discard
      uint8_t end3 = Nextion.read();  //discard

      // Serial.println("------------------------------------");
      // Serial.print("page :"); Serial.println(page);
      // Serial.print("ID :"); Serial.println(ID);
      // // Serial.print("State :"); Serial.println(State);
      // // Serial.print("NpPresetFavFlag : "); Serial.println(NpPresetFavFlag);    ////0-np,1-P,2-2
      // Serial.println("------------------------------------");

    //Main Page wise cases
     switch (page) 
      {
       //Home Menu
        case HomePage:  //Initially every variable is reinitialised to orignal
          // Serial.println("MainPage"); :: Read all eeprom values
          NexDisplay_VariableClear();
          Relay_object.Relay_TurnOff();
          Once = 0;
          Vacuum_object.vacuumOff();  //temp later off it
          //Recovery Tank empty msg
           if(RTankMsgShown && !messageDisplayed && !recoveryMsgAcknowledged) { RTankRecoveryMsg(); messageDisplayed = true;} //always check on Home page! !recoveryMsgAcknowledged && 
          break;
       //New Process
        case SolventListPage:  //Based on solvent selected Controller sends data to Nextion (Reads)
          // Serial.println("SolventListPage");    //Read & Fetch values from EEPROM and send through nextion
          NpPresetFavFlag = 0;
          NameSelectFlag = 0;
          UserSolventSelection();
          break;
        case UserSelectPage:                     //User Input Parameters
          // Serial.println("UserSelectPage Came");
          if (ID == 0) { eeprom_saveFlag = 0; }  //Goto Position Select Page by Tranfering values to parameters WITHOUT saving to EEPROM
          else if (ID == 2) {
            eeprom_saveFlag = 1;
          }  //Saved Values to EEPROM to particular solvent
          NPProcessParameterCollect();
          break;
        case PositionSelectPage:  //Enable/Disable position
                                  // Serial.println("PositionSelectPage");
          TitleBar();
          PositionSelection();
          //Turn OFF all the Position
          if (ID == 1)  //Back Button
          {
            Relay_object.Relay_TurnOff();
            if (NpPresetFavFlag == 1)  //Preset
            {
              Nextion.print("vis b2,1");
              Nextion_object.NextionEndCommand();  //Save unhide
            } else if (NpPresetFavFlag == 2)       //Fav
            {
              Nextion.print("vis b2,0");
              Nextion_object.NextionEndCommand();  //Save hide
            }
          }
          if (ID == 9)  //Goto Initialise Screen
          {             //Serial.println("Initialise start Page");
            Nextion.print("page 7");
            Nextion_object.NextionEndCommand();
            page = InitialisePage;
          }
          break;

        case InitialisePage:  //Checks Flow sensor Input
          // Serial.println("InitialisePage");
          // if(ID==1)
          //  {
          //Turn ON Solenoid  :: comment it its eliminated
          //  solenoid_flag = 1;
          //  Solenoid_object.Solenoid_waterFlow();
          //DISPLAY solvent name on Process Run :: based from whwere process has run ::::::::::TEMPORARAYYYYYYY
          if (NameSelectFlag == 1)  //Preset
          {
            // Serial.println("NameSelectFlag=1");
            Nextion.print("t6.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\"");
            Nextion_object.NextionEndCommand();
          } else if (NameSelectFlag == 0)  //New Process
          {
            // Serial.println("NameSelectFlag=0");
            Nextion.print("t6.txt=\"" + String(NPSolventArray[solvent_no]) + "\"");
            Nextion_object.NextionEndCommand();
          }
          //---------------------------------------INITIALISE  PAGE--------------------------------------
          //If Limit Switch == Enabled
          if (Recieved_SensorFlag == 1)  //ACTIVE
          {
            // Serial.println("Active");
            Flowswitch_object.FlowSwitchTicker_Update();  //already in loop so unnnessary
          }
          //If Limit Switch == Disabled
          else if (Recieved_SensorFlag == 0)  //OVERRIDE
          {
            // Serial.println("Disabled");
                // Sensor override enabled
//  Flowswitch_object.FlowSwitchTicker_Update();  //already in loop so unnnessary
            delay(3000); // kishan changed
            Buzzer_object.Buzzer_beep(1500);  //buzzer
            Nextion.print("page 8");
            Nextion_object.NextionEndCommand();
            page = ProcessRunPage;  //Direct to process run page
            process_flag = 0;
            Nextion_object.Nextion_ProcessSwitch();
          }
          //  }
          break;
        case ProcessRunPage:  //Buttons : { Exit , Details , Manual Vacuum }
          //  Serial.println("NpPresetFavFlag");
          Nextion_object.Nextion_ProcessSwitch();
          TitleBar();

            // 🔵 ADD THIS BLOCK HERE (force timer refresh)
  Nextion.print("n6.val=" + String(total_time_1));   //kishan changed
  Nextion_object.NextionEndCommand();
  Nextion.print("n7.val=" + String(total_time_2));   //kishan changed
  Nextion_object.NextionEndCommand();
  
          //One Time Start Execution & //Assign Solvent name
          if (TimerOnflag == 1) {
            Process_timer.start();
            Process_SwitchERtimer.start();
            Heater_object.Heater_tigger();
            TempReadingEnable = 1;
            TempSensor_object.TempSensorStartStop();
            TimerOnflag = 0;
          }
          //Manual Vacuum
          if (ID == 7) { ManualvacuumFlag = !ManualvacuumFlag; }
          if (ManualvacuumFlag == 1) {
            Vacuum_object.vacuumOn();
          } else if (ManualvacuumFlag == 0) {
            Vacuum_object.vacuumOff();
          }
          break;
        case DetailsPosSelectPage:  //Make sure it works for :: Countdown function in backend & Manual Vacuum pump
                                    // Serial.println("Details:  3");
                                    // Serial.println(Process_time);
          PositionSelection();  //kishan changed
            Process_timer.update(); //kishan changed
              // if(ID == 1 || ID == 18) {  // Assuming ID 18 is the "Back" button to return to Process Run
     // when boil phase has finished, advance to the next stage
    if (process_flag == 0 && (Process_time < boil_time)){  //kishan changed
      //  (Process_time <= 10 && Process_time >= 0)) {
      // Serial.println("Increment_flag1");
        process_flag++;
        Nextion_object.Nextion_ProcessSwitch();
    }
    else if (process_flag == 1 && (Process_time < rinse_time)) {  //kishan changed
      // Serial.println("Increment_flag2");
        process_flag++;
        Nextion_object.Nextion_ProcessSwitch();
    }
    else if (process_flag == 2 && (Process_time < recover_time)) {  //kishan changed
      // Serial.println("Increment_flag3");
              process_flag = 2;
        Nextion_object.Nextion_ProcessSwitch();
    }
          break;
        case ProcessSummary_t:
          //  Serial.println("ProcessSummary_t");
          TitleBar();
          if (ID == 3)  //Terminates the Process ::  //if Pressed YES :: 4
          {             //Serial.println("ProcessSummary_t inside");
            BuzzFlag = 1;
            Buzzer_object.Buzzer_TickBeep(200, 1, 1);  //800    //Changed the buzzer delay/ticker
            Buzzer_object.Buzzer_beep(800);
            heaterFlag = 0;
            Heater_object.Heater_tigger();  //Turn Off Heater
            TempReadingEnable = 0;
            TempSensor_object.TempSensorStartStop();  //Temp Readings Off
                                                      //  Nextion.print("vis t2,0"); Nextion_object.NextionEndCommand();  //Text visibility off
                                                      //  Nextion.print("t2.txt=\"                    \""); Nextion_object.NextionEndCommand();
                                                      //  Serial.println("ProcessSummary_t inside");
            Nextion.print("page 11");
            Nextion_object.NextionEndCommand();
            page = ProcessSummary_t_ManualVac;
            NextionReset();
            BuzzFlag = 1;
            Buzzer_object.Buzzer_TickBeep(500, 1000, 5);
          }
          break;
        case ProcessSummary_t_ManualVac:
          //Manual Vacuum :: later can make manualVac Fun();
          if (ID == 29) { ManualvacuumFlag = !ManualvacuumFlag; }
          if (ManualvacuumFlag == 1) {
            Vacuum_object.vacuumOn();
          } else if (ManualvacuumFlag == 0) {
            Vacuum_object.vacuumOff();
          }
          break;

        case ProcessSummary_c:
          //  Serial.println("ProcessSummary_c");
          TitleBar();
          if (Once == 0) {
            SetCycleCount();  //Counts cycles
            Nextion.print("n6.val=" + String(pctotal_time_1));
            Nextion_object.NextionEndCommand();  //Already done in UI, Yet done for double sure! ///cannot omit if req
            Nextion.print("n7.val=" + String(pctotal_time_2));
            Nextion_object.NextionEndCommand();  //Already done in UI, Yet done for double sure! ///cannot omit if req
            heaterFlag = 0;
            Heater_object.Heater_tigger();  //Turn Off Heater
            TempReadingEnable = 0;
            TempSensor_object.TempSensorStartStop();  //Temp Readings Off

            NextionReset();
            BuzzFlag = 1;
            Buzzer_object.Buzzer_TickBeep(500, 1000, 5);
            Once = 1;
          } 
          else if (Once == 1)  //if
          {
            //Manual Vacuum :: later can make manualVac Fun();
            if (ID == 28) { ManualvacuumFlag = !ManualvacuumFlag; }  //30
            if (ManualvacuumFlag == 1) {
              Vacuum_object.vacuumOn();
            } else if (ManualvacuumFlag == 0) {
              Vacuum_object.vacuumOff();
            }
          }
          break;
       //Preset Menu
        case PresetSolventListPage:  //Main Preset List
        //  Serial.println("PresetSolventListPage");    //Read & Fetch values from EEPROM and send through nextion
          NpPresetFavFlag = 1; PresetSolventSelection(); //Selects main solvent then assigns sub solvent checks & values
          break;
        case PresetSubSolventListPage:  //Sub Preset List
          // Serial.println("PresetSubSolventListPage");    //Read & Fetch values from EEPROM and send through nextion
          TitleBar();
          PresetSubSolventSelection();
          break;
        case PresetBackPage:
          if (ID == 34)                //when back button pressed in Predit/Fav Edit Menu
          {                            //Serial.println(NpPresetFavFlag);
            if (NpPresetFavFlag == 1)  //Presets
             { //Serial.println("PresetBackPage 1");
              Nextion.print("page 15"); Nextion_object.NextionEndCommand();
              page = PresetSolventListPage;
              sendCheckboxStatusToNextion(solvent_no);           
             } 
            else if (NpPresetFavFlag == 2)  //Favourites
            {                                 //Serial.println("PresetBackPage 2");
              Nextion.print("page 19");
              Nextion_object.NextionEndCommand();
              page = FavouritesListPage;
              DisplayParametersFav();
            }
          }
          break;
        case PresetEditPage:  //Sub Preset List
           // Serial.println("PresetEditPage");    //Read & Fetch values from EEPROM and send through nextion
          if (ID == 0)        //POSITION SELECT-title bar
          {
            eeprom_savePresetFlag = 0;
          }                                                 //Goto Position Select Page by Tranfering values to parameters WITHOUT saving to EEPROM
          else if (ID == 2) { eeprom_savePresetFlag = 1; }  //Saved Values to EEPROM to particular solvent :: Serial.println("eeprom_savePresetFlag=1");
          PresetProcessParameterCollect();
          break;
       //Favourites
        case FavouritesListPage:  //Favourite Lists
          //Serial.println("FavouritesListPage"); //Refresh all the updated favourites
          NpPresetFavFlag = 2;
          switch (ID)  //for fav if no solvent add logic for not going too edit page
          {
            case 0:  //FavouritesListPage
              Eeprom_object.Eeprom_FavouriteSolventRead(FavValues);
              //Serial.println("FavValues : "); for(int i=0;i<5;i++) { Serial.println(FavValues[i]); }
              break;
            case favourite1:
              if (FavValues[0] == 0) { page = FavouritesListPage; }  //Nextion.print("page 19");  Nextion_object.NextionEndCommand(); page = FavouritesListPage; } //DisplayParametersFav();}
              else {
                TitleBar();
                subsolvent_no = FavValues[0];  // Serial.println(subsolvent_no);
                Eeprom_object.Eeprom_PresetSolventRead(subsolvent_no);
                Nextion.print("t0.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\"");
                Nextion_object.NextionEndCommand();
              }
              break;
            case favourite2:
              if (FavValues[1] == 0) { page = FavouritesListPage; }  // Nextion.print("page 19");  Nextion_object.NextionEndCommand(); page = FavouritesListPage; } //DisplayParametersFav();}
              else {
                TitleBar();
                subsolvent_no = FavValues[1];  // Serial.println(subsolvent_no);
                Eeprom_object.Eeprom_PresetSolventRead(subsolvent_no);
                Nextion.print("t0.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\"");
                Nextion_object.NextionEndCommand();
              }
              break;
            case favourite3:
              if (FavValues[2] == 0) { page = FavouritesListPage; }  //Nextion.print("page 19");  Nextion_object.NextionEndCommand(); page = FavouritesListPage; } //DisplayParametersFav();}
              else {
                TitleBar();
                subsolvent_no = FavValues[2];  // Serial.println(subsolvent_no);
                Eeprom_object.Eeprom_PresetSolventRead(subsolvent_no);
                Nextion.print("t0.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\"");
                Nextion_object.NextionEndCommand();
              }
              break;
            case favourite4:
              if (FavValues[3] == 0) { page = FavouritesListPage; }  // Nextion.print("page 19");  Nextion_object.NextionEndCommand(); page = FavouritesListPage; } //DisplayParametersFav();}
              else {
                TitleBar();
                subsolvent_no = FavValues[3];  // Serial.println(subsolvent_no);
                Eeprom_object.Eeprom_PresetSolventRead(subsolvent_no);
                Nextion.print("t0.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\"");
                Nextion_object.NextionEndCommand();
              }
              break;
            case favourite5:
              if (FavValues[4] == 0) { page = FavouritesListPage; }  //Nextion.print("page 19");  Nextion_object.NextionEndCommand(); page = FavouritesListPage; DisplayParametersFav(); } //DisplayParametersFav();}
              else {
                TitleBar();
                subsolvent_no = FavValues[4];  // Serial.println(subsolvent_no);
                Eeprom_object.Eeprom_PresetSolventRead(subsolvent_no);
                Nextion.print("t0.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\"");
                Nextion_object.NextionEndCommand();
              }
              break;
          }
          // Serial.println(subsolvent_no);
          break;
       //Data Menu
        case DataDisplayPage:  //Everytime Reads Data for that particular Memory location & displays it on Nextion at respective position
         //  Serial.println("Data Display Page");           // Eeprom_object.Eeprom_DataMenuRead();  //Max 4 CALCULATIONS CAN BE SAVED ATM
          if(ID==0) { Eeprom_object.DataMenu_EepromRead(); } //Initialise eeprom read & diplay
          if(ID==2) { Eeprom_object.DataMenu_ResetEepromWrite();   }    //Reset = 0 eeprom write
          break;
        case DataCalculationPage:  //Presion Upto 3 decimal places & also has send to pc feature
          // Serial.println("DataCalculationPage");
          if(ID == 0) { ReceiveDataFromNextion(); } //Send to PC
          if(ID == 2) { AfterCalculateDataRecieve();  } //Calcualte & Save to eeprom
          break;
       //Settings Menu
        case SettingPage:  //Read Once :: not used yet
          // Serial.println("SettingPage");
          switch (ID)      //Read & Display || not needed
          {
            case SensorOverrideSet: SetSensorOverride(); break;  //not used
            case AutoVacDurationSet: SetAutoVacDuration(); break;
            case RinseCycleSet: break; 
            // case ComponentsTesting: break; 
            case ProbeCalibSet: break;
            // case ERChartInfo: break; || in UserInterface
            case FactoryResetSet: break;
          }
          break;
        // case SensorSettingPage:
        //    Serial.println("SensorSettingPage");
        //   //Write & Read
        //   if (Nextion.available() >= 1)  //  Serial.println("Data recieved");  //0-Enable,1-Disable!
        //   {
        //     Recieved_SensorFlag = Nextion.read();  //Serial.print("Recieved_SensorFlag :"); Serial.print(Recieved_SensorFlag);
        //                                            //  Eeprom_object.EepromSettings_Write(SensorOverrideAddress,Recieved_SensorFlag);
        //     // Serial.print("SensorSettingPage Write : "); Serial.println(Recieved_SensorFlag);
        //   }
        //   // Serial.print("SensorSettingPage Write : "); Serial.println(Recieved_SensorFlag);
        //   break;
        case SensorSettingPage:
          // Serial.println("SensorSettingPage");
{
    if (Nextion.available() >= 1)
    {
        Recieved_SensorFlag = Nextion.read();
                                                        // kishan changed
        // Serial.print("Sensor Override Received: ");
        // Serial.println(Recieved_SensorFlag);
    }
}
break;
        case AutoVacdurationSettingPage:
          //  Serial.println("AutoVacdurationSettingPage");
          if(ID == 8) 
          {
            if(Nextion.available() >= 3)  //  Serial.println("Data recieved");
            { //  Serial.println("Data recieved");                           //Serial.println("AutoVacdurationSettingPage");
              Recieved_AutoVacDuration1 = Nextion.read();
              Recieved_AutoVacDuration2 = Nextion.read();
              Recieved_AutoVacDuration3 = Nextion.read();
              // Serial.println("SAVE : ");    Serial.println(Recieved_AutoVacDuration1);Serial.println(Recieved_AutoVacDuration2);Serial.println(Recieved_AutoVacDuration3);
            }
           //Assign Auto Vacuum
            autoVacDuration1 = Recieved_AutoVacDuration1;  //Assign Vacuum 1
            autoVacDuration2 = Recieved_AutoVacDuration2;  //Assign Vacuum 2
            autoVacDuration3 = Recieved_AutoVacDuration3;  //Assign Vacuum 4
           //Writes value in EEPROM :: could have even done by for loop
            // Serial.println(autoVacDuration1); Serial.println(autoVacDuration2); Serial.println(autoVacDuration3);
            // BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(2000,150,1);
            Eeprom_object.EepromSettings_Write(AutoVacMemory[0], Recieved_AutoVacDuration1);
            Eeprom_object.EepromSettings_Write(AutoVacMemory[1], Recieved_AutoVacDuration2);
            Eeprom_object.EepromSettings_Write(AutoVacMemory[2], Recieved_AutoVacDuration3);
            // Buzzer_object.Buzzer_beep(1000);   //kishan changed delayed beep
          }
          break;
        case SolvRinseSettingPage:
          if (ID == 0)  //Manual vacuum
          {
            vacuumTickFlag = !vacuumTickFlag;
            //  Serial.println(vacuumTickFlag);
            if (vacuumTickFlag == 0) { Vacuum_object.vacuumOff(); }
            if (vacuumTickFlag == 1) { Vacuum_object.vacuumOn(); }
          }
          if (ID == 1)  //BACK :: Stop Manual Vacuum & Turn off Relay
          {
            vacuumTickFlag = 0;
            Vacuum_object.vacuumOff();
            Relay_object.Relay_TurnOff();
          }
          if (ID == 2)  //Start/Stop
          {
            Buzzer_object.Buzzer_beep(1000);  //Buzzer Added on START/STOP
            if (State == 0)                   //Starts - sends ER,Time (backcounting)
            {
              if (Nextion.available() >= 1)  //  Serial.println("Data recieved");
              {                              //Add if req fast heating later
                //Recieves ER,Time
                Recieved_SetTime = Nextion.read();
                Recieved_SetTime1 = Nextion.read();
                Recieved_SetTime2 = Nextion.read();
                Recieved_SetER = Nextion.read();
                //Assigns ER,Time
                Process_time = Recieved_SetTime;
                total_time_1 = Recieved_SetTime1;
                total_time_2 = Recieved_SetTime2;
                Process_energyMode = Recieved_SetER;
                //Starts Timer with ER
                ER = 0;
                Heater_object.Heater_Emode();
                heaterFlag = 1;
                Heater_object.Heater_tigger();
                Process_Settingtimer.start();
              }
            }
            if (State == 1)  //Stops -  reset timer & stops heater
            {
              heaterFlag = 0;
              Heater_object.Heater_tigger();
              Process_Settingtimer.stop();
            }
          }
          if (ID >= 24 && ID <= 29)  //Position Select
          {
            PositionSelection();  //Position select
          }
          break;
        case ComponentsTestingPage : //Login is needed to enter this page
          // Serial.println("ComponentsTestingPage");
          switch(ID) // Buzzer|Vacuum|Relays|Heater(ssr)||TempProbe|FlowSwitch
           {
            //case Flowswitch : Its updating in loop for this page (ticker update of flow switch)
            //case Temp Probe : Continoiusly update when this page is displayed
            case 0 : InitialiseTestingComponents(); break;  //Initiallise            
            case 1 : //Position 1
                    posSelectFlag1 = !posSelectFlag1;
                    Relay_object.Relay_PositionSelect();
                 break;
            case 2 : //Position 2
              posSelectFlag2=!posSelectFlag2;
              Relay_object.Relay_PositionSelect();
              break; 
            case 3 : //Position 3
              posSelectFlag3=!posSelectFlag3;
              Relay_object.Relay_PositionSelect();
              break; 
            case 4 : //Position 4
              posSelectFlag4=!posSelectFlag4;
              Relay_object.Relay_PositionSelect();
              break; 
            case 5 : //Position 5
              posSelectFlag5=!posSelectFlag5;
              Relay_object.Relay_PositionSelect();
              break; 
            case 6 : //Position 6
              posSelectFlag6=!posSelectFlag6;
              Relay_object.Relay_PositionSelect();
              break; 
            case 7 : //Buzzer
            Serial.print("Buzzer CT:");
            // Serial.println
              // delay(1000);  ///kishan changed delayed beep
              BuzCTFlag=!BuzCTFlag;
              Buzzer_object.BuzzerCT();
             break;
            case 8 : //Vacuum Pump
             VacCTFlag=!VacCTFlag;
             if(VacCTFlag==0){ Vacuum_object.vacuumOff(); }
             else if(VacCTFlag==1) { Vacuum_object.vacuumOn(); }
             break;
            case 9 : //Heater(SSR)
             HeatCTFlag=!HeatCTFlag;
             Heater_object.HeaterCT();
             break;  
            case 10 : ExitTestingComponents(); break;  //Exit 
           }
          break;

    //       //---------------------RTC ADD---------------------------------//
    //       case RTCSettingPage:

    // if(ID == 6) //6
    // {
    //     ReceiveRTCfromNextion();
    // }

    //      break;

        case FactoryResetPage:
          /*
          * It contains 3 setting option:-
          * 1) Factory Reset - Reset all the setting to default
          * 2) Temperature probe error - Enter the master temperature probe.
          * 3) Cycle count - Get the track of the no. of cycle and time the machine is operated. It calculate the cycle time / process time
          */
          if (ID == 0)  //Initialise
          {
            //Not required
          }
          if (ID == 2)  //Factory Reset :: Yes :: Excluding Probe Calibration
          {
            //NP,Preset,Fav value Reset/Erase & Settings -> Sensor override & Reset cycle count & autovac values
            Eeprom_object.FactoryReset();
            // Serial.println("Factory Reset Successful!");
          }
          if (ID == 3)  //Cycle Count
          {
            //Read from eeprom
            CycleCount = Eeprom_object.EepromSettings_Read(CycleCountMemory);
            //Display on nextion textbox : CycleCount
            Nextion.print("t4.txt=\"" + String(CycleCount) + "\"");
            Nextion_object.NextionEndCommand();
            //  Nextion.print("t4.txt=" + String("CycleCount")); Nextion_object.NextionEndCommand();
            // Serial.print("CycleCount : "); Serial.println(CycleCount);
          }
          break;
        case TemperatureCalibrationPage:
          if (ID == 0)  //Temperature Internal display & Master Probe values (Room Temperature)
          {
            // Start Temperature Readings
            TempReadingEnable = 1;
            TempSensor_object.TempSensorStartStop();  //Temp Readings On
            Nextion.print("page 30");
            Nextion_object.NextionEndCommand();
            page = TemperatureCalibrationPage;

            //Internal :: from Internal Probes :: Keep Updating loop later
            Nextion.print("n6.val=" + String(fTemperature1));
            Nextion_object.NextionEndCommand();
            Nextion.print("n7.val=" + String(fTemperature2));
            Nextion_object.NextionEndCommand();
            Nextion.print("n8.val=" + String(fTemperature3));
            Nextion_object.NextionEndCommand();
            Nextion.print("n9.val=" + String(fTemperature4));
            Nextion_object.NextionEndCommand();
            Nextion.print("n10.val=" + String(fTemperature5));
            Nextion_object.NextionEndCommand();
            Nextion.print("n11.val=" + String(fTemperature6));
            Nextion_object.NextionEndCommand();
            //Master :: 1st time it will be same as int probe & then User enters it later
            Nextion.print("n0.val=" + String(fTemperature1));
            Nextion_object.NextionEndCommand();
            Nextion.print("n1.val=" + String(fTemperature2));
            Nextion_object.NextionEndCommand();
            Nextion.print("n2.val=" + String(fTemperature3));
            Nextion_object.NextionEndCommand();
            Nextion.print("n3.val=" + String(fTemperature4));
            Nextion_object.NextionEndCommand();
            Nextion.print("n4.val=" + String(fTemperature5));
            Nextion_object.NextionEndCommand();
            Nextion.print("n5.val=" + String(fTemperature6));
            Nextion_object.NextionEndCommand();
            //Page Change
            // Nextion.print("page 30");  Nextion_object.NextionEndCommand(); page = TemperatureCalibrationPage;
            // Serial.println("Hello");
          }
          if (ID == 1)  //Temperature Internal display & Master Probe values (Room Temperature)
          {
            // Start Temperature Readings
            TempReadingEnable = 0;
            TempSensor_object.TempSensorStartStop();  //Temp Readings OFF
            Nextion.print("page 29");
            Nextion_object.NextionEndCommand();
            page = FactoryResetPage;
          }
          if (ID == 2)  //Calibration values Recieve & processed in temp.cpp
          {
            //Recieve the Temperature Probe & Master Probe Readings & Write to EEPROM
            Recieved_CalibTemp();
          }
          break;
       //Recovery Tank solvent change
        case RTankMsgPage : HandleRTankMsgPage(ID); break;         
       default:
          Serial.print("Unhandled page: ");
          Serial.println(page);
          //Direct to home page
          break;
      }
    }
  } 
  else  //Flush unwanted data
   {
    GarbageDataFlush();
   }
}

//-------------------Data Display & Data Calculation+Save & Send to PC---------------------------
// void SendToPc(long SendToPCValss[]) //correct but old
// {
//   Serial.println();  Serial.println("Sample ID| Empty wt.(g) W1 | Sample wt.(g) W2 |  Final wt.(g) W3   |  FAT%");
//   for(uint8_t sample = 0; sample < 6; sample++)
//   {
//     float W1 = (float)SendToPCValss[sample * 4 + 0] / 10000.0;
//     float W2 = (float)SendToPCValss[sample * 4 + 1] / 10000.0;
//     float W3 = (float)SendToPCValss[sample * 4 + 2] / 10000.0;

//     float Fat = 0.0;
//     bool validFat = (W2 > 0.0);   // TRUE only if calculation is safe

//     if(validFat)
//     Fat = ((W3 - W1) / W2) * 100.0;

//     Serial.print("Sample "); Serial.print(sample + 1); Serial.print(" |  ");
//     Serial.print(W1,4); Serial.print("       |     ");
//     Serial.print(W2,4); Serial.print("       |     ");
//     Serial.print(W3,4); Serial.print("       |     ");

//     // FORMAT FIX → If invalid, print exactly "0.000"
//     if (!validFat)
//       Serial.println("0.000");
//     else
//       Serial.println(Fat, 3);   // 3 decimal places
//   }
// }

void SendToPc(long SendToPCValss[])  //data calculate & data display
{
  Serial.println();
  Serial.println("Sample ID| Empty wt.(g) W1 | Sample wt.(g) W2 |  Final wt.(g) W3   |     FAT%");
  for(uint8_t sample = 0; sample < 6; sample++)
   {
    float W1 = (float)SendToPCValss[sample * 4 + 0] / 10000.0;
    float W2 = (float)SendToPCValss[sample * 4 + 1] / 10000.0;
    float W3 = (float)SendToPCValss[sample * 4 + 2] / 10000.0;

    float Fat = 0.0;
    bool validFat = (W2 > 0.0);

    if(validFat)
      Fat = ((W3 - W1) / W2) * 100.0;
    Serial.print("Sample ");  Serial.print(sample + 1); Serial.print(" |  ");

    // ---------- W1 formatting ----------
    if (W1 == 0)
      Serial.print("000.0000");
    else
      Serial.print(W1, 4);

    Serial.print("       |     ");

    // ---------- W2 formatting ----------
    if (W2 == 0)
      Serial.print("0.0000");
    else
      Serial.print(W2, 4);

    Serial.print("       |     ");

    // ---------- W3 formatting ----------
    if (W3 == 0)
      Serial.print("000.0000");
    else
      Serial.print(W3, 4);

    Serial.print("       |     ");

    // ---------- FAT% formatting ----------
    if (!validFat)
      Serial.println("0.000");
    else
      Serial.println(Fat, 3);
   }
}


void ReceiveDataFromNextion()
{
  const uint8_t NUM_VALUES = 24;
  const uint16_t TOTAL_BYTES = NUM_VALUES * 4; // 96 bytes expected
  long SendToPCValss[NUM_VALUES] = {0};
  uint8_t buffer[TOTAL_BYTES] = {0};
  unsigned long startTime = millis();
  uint16_t bytesRead = 0;

  while (bytesRead < TOTAL_BYTES)
  {
    if (Nextion.available())
      buffer[bytesRead++] = Nextion.read();
    else if (millis() - startTime > 3000)
      return;
  }
  for (uint8_t i = 0; i < NUM_VALUES; i++)
  {
    uint16_t idx = i * 4;
    long raw = ((long)buffer[idx + 3] << 24) |
               ((long)buffer[idx + 2] << 16) |
               ((long)buffer[idx + 1] << 8) |
               ((long)buffer[idx + 0]);
    SendToPCValss[i] = raw;
  }
  SendToPc(SendToPCValss); //  print formatted table to Serial Monitor
  Nextion.print("b0.pco=0");  Nextion_object.NextionEndCommand();  //button text change to black again
}

void AfterCalculateDataRecieve()
{
 //Recieve Vals from Nextion
  const uint8_t NUM_VALUES = 24;
  const uint16_t TOTAL_BYTES = NUM_VALUES * 4; // 96 bytes expected
  long SendToPCValss[NUM_VALUES] = {0};
  uint8_t buffer[TOTAL_BYTES] = {0};
  unsigned long startTime = millis();
  uint16_t bytesRead = 0;

  while (bytesRead < TOTAL_BYTES)
  {
    if (Nextion.available())
      buffer[bytesRead++] = Nextion.read();
    else if (millis() - startTime > 3000)
      return;
  }
  for (uint8_t i = 0; i < NUM_VALUES; i++)
  {
    uint16_t idx = i * 4;
    long raw = ((long)buffer[idx + 3] << 24) |
               ((long)buffer[idx + 2] << 16) |
               ((long)buffer[idx + 1] << 8) |
               ((long)buffer[idx + 0]);
    SendToPCValss[i] = raw;
  }

 //SAVE ALL DATA IN UINT FORMAT (×10000)
  uint32_t FinalDataToStore[24];   // 6 samples × 4 values (W1, W2, W3, FAT) // SendToPCValss[] already contains 24 integers ×10000 from Nextion
  // Format: [W1, W2, W3, FAT,  W1, W2, W3, FAT,  ... ]
  for (uint8_t sample = 0; sample < 6; sample++)
   {
    // Read raw integer values (already ×10000)
    uint32_t W1_int = (uint32_t)SendToPCValss[sample * 4 + 0];
    uint32_t W2_int = (uint32_t)SendToPCValss[sample * 4 + 1];
    uint32_t W3_int = (uint32_t)SendToPCValss[sample * 4 + 2];

    // Convert to float temporarily to compute FAT%
    float W1 = W1_int / 10000.0f;
    float W2 = W2_int / 10000.0f;
    float W3 = W3_int / 10000.0f;

    float Fat = ((W3 - W1) / W2) * 100.0f;  // compute FAT%
    
    // Convert FAT% into integer ×10000 for EEPROM
    uint32_t Fat_int = (uint32_t)(Fat * 10000.0f);

    // Store all 4 values in integer array
    FinalDataToStore[sample * 4 + 0] = W1_int;
    FinalDataToStore[sample * 4 + 1] = W2_int;
    FinalDataToStore[sample * 4 + 2] = W3_int;
    FinalDataToStore[sample * 4 + 3] = Fat_int;
  }
 //Now you can call your EEPROM function:
   Eeprom_object.DataMenu_EepromWrite(FinalDataToStore); 
}

//----------------------------------Empty Recovery Tank Msg------------------------------
void HandleRTankMsgPage(uint8_t ID)
{
    switch (ID)
    {
        case 0:  // Buzz only
            BuzzFlag = 1; 
            Buzzer_object.Buzzer_TickBeep(2000, 100, 1);
            break;

        case 2:  // OK pressed
            recoveryMsgAcknowledged = true; // User acknowledged
            // Do NOT reset messageDisplayed here
            Nextion.print("page 1"); Nextion_object.NextionEndCommand();  page = HomePage;
            break;

        default:
            Serial.println("UNHANDLED RTankMsgPage ID");
    }
}

void ResetRecoveryAcknowledgment()
{  //Serial.println("ResetRecoveryAcknowledgment");
    uint8_t prevCycleCount = Eeprom_object.EepromSettings_Read(CycleCountMemory);
    uint8_t newCycleCount = prevCycleCount + 1;
    Eeprom_object.EepromSettings_Write(CycleCountMemory, newCycleCount);

    recoveryMsgAcknowledged = false;
    messageDisplayed = false;  // Reset for next cycle
    Eeprom_object.EepromSettings_Write(RecoveryAcknowledgedMemory, 0);
}

void RTankRecoveryMsg()
{
    if (page == HomePage)
    {
        Nextion.print("page 34"); Nextion_object.NextionEndCommand();  page = RTankMsgPage; // Show Recovery Message Page
        BuzzFlag = 1;
        Buzzer_object.Buzzer_TickBeep(2000, 100, 1);
    }
}

//-----------unused----------------------------------------------DATA Menu-------------------------------------
//Saving Part by MCU & Calculation by nextion
void CalculatedDataSave() //Save as int while displaying print on txt box
{ //Serial.println("CalculatedDataSaved!");
 if(eeprom_saveDataFlag == 1) 
  {
   long SaveValss[6] = { 0 };  //float
   //Check if suficient data is available from Nextion
    if(Nextion.available() >= 4) 
    { //Serial.println("REACHED");
     for(int i = 0; i < 6 ; i++)  //eqvivalent to  size 24 bytes 
      { 
       // Read 4 bytes for each parameter (LSB first)
        long raw = 0;
        raw |= ((long)Nextion.read()) << 0;   // byte 0 (LSB)
        raw |= ((long)Nextion.read()) << 8;   // byte 1
        raw |= ((long)Nextion.read()) << 16;  // byte 2
        raw |= ((long)Nextion.read()) << 24;  // byte 3 (MSB)
        delay(1);
        SaveValss[i] = raw;  //Serial.print(i); Serial.print(" | "); Serial.print("SaveValss from nextion ");   Serial.println(SaveValss[i]);   // SaveValss[i] = { 0 };
       }
      //Write on eeprom through list       //  Eeprom_object.Eeprom_DataMenuWrite(SaveValss); //orignal
        Eeprom_object.DataMenu_EepromWrite(SaveValss);
      //Buzzer beep
        // BuzzFlag = 1; Buzzer_object.Buzzer_TickBeep(1500, 500, 1);
        eeprom_saveDataFlag = 0;
        // Serial.println("Data recived and saved");
    } 
  }
}

/*
void CalculatedDataSave() {
 
  // Step 1: Check if enough data is available from Nextion (6 samples × 4 bytes = 24 bytes)
  if (Nextion.available() >= 24) {
    long FatSamples[6] = {0};

    // Step 2: Read 4 bytes for each sample (LSB first)
    for (int i = 0; i < 6; i++) {
      long raw = 0;
      for (int b = 0; b < 4; b++) {
        raw |= ((long)Nextion.read()) << (8 * b);
      }
      FatSamples[i] = raw;
    }

    // Step 3: Check if all values are zero
    bool allZero = true;
    for (int i = 0; i < 6; i++) {
      if (FatSamples[i] != 0) {
        allZero = false;
        break;
      }
    }

    // Step 4: Decide what to do
    if (allZero) {
      Serial.println("No data filled. Not saving.");
      // Switch page to Data Calculation page
      Nextion.print("page DataCal_D");
      Nextion_object.NextionEndCommand();
    } else {
      Serial.println("Data received. Saving...");

      // Step 5: Print values (to EEPROM or list)
      for (int i = 0; i < 6; i++) {
        prints(FatSamples[i], 4); // Assuming your prints() function sends 4-byte value
        Serial.print("FatSample"); Serial.print(i + 1); Serial.print(": "); Serial.println(FatSamples[i]);
      }

      // Step 6: Go to Data Saved message page
      Nextion.print("page DataSavMsgPage");
      Nextion_object.NextionEndCommand();
    }

  } else {
    // Not enough data received
    Serial.println("Nextion data incomplete! Waiting for next loop.");
  }
} */

/*-----------------Calculation part by MCU---------------------------
void DataParaCollect()           //size of data is 74 bytes....current
{ //Serial.print("Available: "); Serial.println(Nextion.available());                               // Serial.println("DataParaCollect");  // Debug message
 if(eeprom_saveDataFlag == 0)  //CALCULATE
 {                              //Serial.println("Data Calculated");
   // Array to hold the collected values (18 for W11 to W63)
    long valss[18] = { 0 }; //float 0.0 
    long Tempvalss[18] = { 0 };

   // Check if sufficient data is available from Nextion :: when bytes kept 0 then total 57 bytes are coming which is not req
    if(Nextion.available() >= 4) //4
    { //Serial.println("REACHED");
     for(int i = 0; i < 18 ; i++)  //eqvivalent to  size 18 
      { 
       // Read 4 bytes for each parameter (LSB first)
        long raw = 0;
        raw |= ((long)Nextion.read()) << 0;   // byte 0 (LSB)
        raw |= ((long)Nextion.read()) << 8;   // byte 1
        raw |= ((long)Nextion.read()) << 16;  // byte 2
        raw |= ((long)Nextion.read()) << 24;  // byte 3 (MSB)
        delay(1);
        // Convert back to float with scaling (since Nextion sent ×10000)
        valss[i] = raw;  // / 10000.0;    
        Tempvalss[i]=valss[i];
        Serial.println(valss[i]);  // Serial.print(i); Serial.print(" | "); Serial.print("val[] "); 
        valss[i] = { 0 };
       }
    for(int i = 0; i < 18 ; i++) {  Serial.print(i); Serial.print(" | "); Serial.print("Tempvalss[i]="); Serial.println(Tempvalss[i]);  } //eqvivalent to  size 18 :: Max_val (Max_val+3)      
    //Assign the scaled values to the corresponding variables :: 0,1,2,3...was skiping 1 value writing 0.00 in between so chose
       W11 = Tempvalss[0];    //Tempvalss[0]=0;
       W12 = Tempvalss[1];    //Tempvalss[1]=0;
       W13 = Tempvalss[2];    //Tempvalss[2]=0;
       W21 = Tempvalss[3];    //Tempvalss[3]=0;
       W22 = Tempvalss[4];    //Tempvalss[4]=0;
       W23 = Tempvalss[5];    //Tempvalss[5]=0;
       W31 = Tempvalss[6];    //Tempvalss[6]=0;
       W32 = Tempvalss[7];    //Tempvalss[7]=0;
       W33 = Tempvalss[8];    //Tempvalss[8]=0;
       W41 = Tempvalss[9];    //Tempvalss[9]=0;
       W42 = Tempvalss[10];    //Tempvalss[10]=0;
       W43 = Tempvalss[11];    //Tempvalss[11]=0;
       W51 = Tempvalss[12];    //Tempvalss[12]=0;
       W52 = Tempvalss[13];    //Tempvalss[13]=0;
       W53 = Tempvalss[14];    //Tempvalss[14]=0;
       W61 = Tempvalss[15];    //Tempvalss[15]=0;
       W62 = Tempvalss[16];    //Tempvalss[16]=0;
       W63 = Tempvalss[17];    //Tempvalss[17]=0;

    //Debug print all values
      //  Serial.print("W11: "); Serial.println(W11);
      //  Serial.print("W12: "); Serial.println(W12);
      //  Serial.print("W13: "); Serial.println(W13);
      //  Serial.print("W21: "); Serial.println(W21);
      //  Serial.print("W22: "); Serial.println(W22);
      //  Serial.print("W23: "); Serial.println(W23);
      //  Serial.print("W31: "); Serial.println(W31);
      //  Serial.print("W32: "); Serial.println(W32);
      //  Serial.print("W33: "); Serial.println(W33);
      //  Serial.print("W41: "); Serial.println(W41);
      //  Serial.print("W42: "); Serial.println(W42);
      //  Serial.print("W43: "); Serial.println(W43);
      //  Serial.print("W51: "); Serial.println(W51);
      //  Serial.print("W52: "); Serial.println(W52);
      //  Serial.print("W53: "); Serial.println(W53);
      //  Serial.print("W61: "); Serial.println(W61);
      //  Serial.print("W62: "); Serial.println(W62);
      //  Serial.print("W63: "); Serial.println(W63);

     //Call FatCalculation with the collected data
      FatCalculation(W11, W12, W13, W21, W22, W23, W31, W32, W33, W41, W42, W43, W51, W52, W53, W61, W62, W63);
    } 
    else  //Flush unwanted data
     {
      Serial.println("ELSE FLUSH DATA");
     }
  }
  //----------------------------------------------------------------------------------------------------------- 
   //  else if (eeprom_saveDataFlag == 1)  //SAVED ::   // Array to hold the collected values (6 for f1 to f6)
   //   { //Serial.println("Data Saved");  // float SaveValss[6]={0.00};                                      
   //     // float SaveValss[6] = { 0 };
   //     // // Check if suficient data is available from Nextion :: when bytes kept 0 then total 57 bytes are coming which is not req
   //     // if (Nextion.available() >= 12)  // Ensure sufficient data is available
   //     // {
   //     //   for (int i = 0; i < 6; i++)  // Equivalent to size 6 samples
   //     //   {
   //     //     // Read two bytes for each parameter
   //     //     byte val1 = Nextion.read();  // Lower byte
   //     //     byte val2 = Nextion.read();  // Higher byte
   //     //     // Combine the two bytes to form a 16-bit integer
   //     //     int cal_val = (val2 << 8) | val1;
   
   //     //     // Scale down the value to convert from hundredths to a floating-point number
   //     //     SaveValss[i] = cal_val / 100.0;
   //     //     // Serial.print("Read Value ["); Serial.print(i); Serial.print("]: "); Serial.println(SaveValss[i]);
   //     //   }
   //     //   //Write on eeprom through list
   //     //   // Eeprom_object.Eeprom_DataMenuWrite(SaveValss);
   
   //     //   //Debugging confirmation ::UNCOMMENTED
   //     //    Serial.println("Values written to EEPROM:");
   //     //    for (int i = 0; i < 6; i++)
   //     //    {
   //     //     Serial.print(SaveValss[i]); Serial.print(" | ");
   //     //    }
   //     //   Serial.println();
   
   //     //   //Buzzer beep
   //     //   BuzzFlag = 1;
   //     //   Buzzer_object.Buzzer_TickBeep(1500, 500, 1);
   //     //   //Page Change to orginal
   //     //   Nextion.print("page 22"); Nextion_object.NextionEndCommand(); page = DataCalculationPage;
   //     //   eeprom_saveDataFlag = 0;
   //     //   // Serial.println("Data recived and saved");
   //     } else  //Flush unwanted data
   //     {
   //       // GarbageDataFlush();
   //     }
   //   }
}

// Function to calculate fat percentages
void FatCalculation(float W11, float W12, float W13,
                    float W21, float W22, float W23,
                    float W31, float W32, float W33,
                    float W41, float W42, float W43,
                    float W51, float W52, float W53,
                    float W61, float W62, float W63)
{
  //Calculate Fat% for each sample using the formula F% = ((W3 - W1) / W2) * 100
   // double FatSample1 = ((W13 - W11) / W12) * 100;  
   // double FatSample2 = ((W23 - W21) / W22) * 100;  
   // double FatSample3 = ((W33 - W31) / W32) * 100;  
   // double FatSample4 = ((W43 - W41) / W42) * 100;  
   // double FatSample5 = ((W53 - W51) / W52) * 100;  
   // double FatSample6 = ((W63 - W61) / W62) * 100;  

  float FatSample1 = (W12 != 0) ? ((W13 - W11) / W12) * 100 : 0; //double
  float FatSample2 = (W22 != 0) ? ((W23 - W21) / W22) * 100 : 0; //double
  float FatSample3 = (W32 != 0) ? ((W33 - W31) / W32) * 100 : 0; //double
  float FatSample4 = (W42 != 0) ? ((W43 - W41) / W42) * 100 : 0; //double
  float FatSample5 = (W52 != 0) ? ((W53 - W51) / W52) * 100 : 0; //double
  float FatSample6 = (W62 != 0) ? ((W63 - W61) / W62) * 100 : 0; //double

  //For Sending to Nextion Removing the Decimal & sending just whole number :: For Eg : FatSample1 = 77.7777-> FatSample1_N = 777777
  FatSample1_N = FatSample1 * 10000;
  FatSample2_N = FatSample2 * 10000; 
  FatSample3_N = FatSample3 * 10000;
  FatSample4_N = FatSample4 * 10000;
  FatSample5_N = FatSample5 * 10000;
  FatSample6_N = FatSample6 * 10000;

  // // //Print calculated Fat% for each sample
  // Serial.println("-----------------------------");
  // Serial.print("Fat% Sample 1 : "); Serial.println(FatSample1_N);
  // Serial.print("Fat% Sample 2 : "); Serial.println(FatSample2_N);
  // Serial.print("Fat% Sample 3 : "); Serial.println(FatSample3_N);
  // Serial.print("Fat% Sample 4 : "); Serial.println(FatSample4_N);
  // Serial.print("Fat% Sample 5 : "); Serial.println(FatSample5_N);
  // Serial.print("Fat% Sample 6 : "); Serial.println(FatSample6_N);
  
  // Serial.println("COMPLETED!");

  //Function to display calculated values
  SendFatCalToNextion(FatSample1_N, FatSample2_N, FatSample3_N, FatSample4_N, FatSample5_N, FatSample6_N);
}

void SendFatCalToNextion(long FatSample1_N, long FatSample2_N, long FatSample3_N, long FatSample4_N, long FatSample5_N, long FatSample6_N) 
{  //Serial.println("SendFatCalToNextion");
 //Send calculated values to the Nextion display
  Nextion.print("f1.val=" + String(FatSample1_N));
  Nextion_object.NextionEndCommand();  // Send F% for Sample 1 value
  Nextion.print("f2.val=" + String(FatSample2_N));
  Nextion_object.NextionEndCommand();  // Send F% for Sample 2 value
  Nextion.print("f3.val=" + String(FatSample3_N));
  Nextion_object.NextionEndCommand();  // Send F% for Sample 3 value
  Nextion.print("f4.val=" + String(FatSample4_N));
  Nextion_object.NextionEndCommand();  // Send F% for Sample 4 value
  Nextion.print("f5.val=" + String(FatSample5_N));
  Nextion_object.NextionEndCommand();  // Send F% for Sample 5 value
  Nextion.print("f6.val=" + String(FatSample6_N));
  Nextion_object.NextionEndCommand();  // Send F% for Sample 6 value
  // delay(10);

  //Calculate Button Colour Change :: White to Black  [65535 to 0]
   Nextion.print("b2.pco=0");  Nextion_object.NextionEndCommand();  
   
}
//------------------------------------------------------------------------
*/
//---------------------------------------------------------Title Bar-------------------------------------

void TitleBar()  //While communication of Nextion & Controller its called once
{
  switch (page)               //nested switch
  {                           //Serial.println("TitleBar!");
    case PositionSelectPage:  //Edit > Position Select
      if (ID == 0) {
        if (NpPresetFavFlag == 0)  //New Process
        {
          Nextion.print("tBar.txt=\"User Edit > Position Select\"");
          Nextion_object.NextionEndCommand();
        } else if (NpPresetFavFlag == 1)  //Presets
        {
          Nextion.print("tBar.txt=\"Preset Edit > Position Select\"");
          Nextion_object.NextionEndCommand();
        } else if (NpPresetFavFlag == 2)  //Favourites
        {
          Nextion.print("tBar.txt=\"Favourite Edit > Position Select\"");
          Nextion_object.NextionEndCommand();
        }
      } else if (ID == 1)  //ab
      {
        if (NpPresetFavFlag == 1)  //Presets
        {
          Nextion.print("tBar.txt=\"Solvent Select > Preset Edit\"");
          Nextion_object.NextionEndCommand();
        }
      }
      break;
    case FavouritesListPage:
      if (ID != 0 && NpPresetFavFlag == 2)  //Favourites
      {
        Nextion.print("tBar.txt=\"Favourite > Favourite Edit\"");
        Nextion_object.NextionEndCommand();
      }
      break;
    case ProcessRunPage:         //Run & Details
      if (NpPresetFavFlag == 0)  //Np
      {
        Nextion.print("tBar.txt=\"New Process > Process Run\"");
        Nextion_object.NextionEndCommand();
      } else if (NpPresetFavFlag == 1)  //Presets
      {
        Nextion.print("tBar.txt=\"Preset > Process Run\"");
        Nextion_object.NextionEndCommand();
      } else if (NpPresetFavFlag == 2)  //Favourite
      {
        Nextion.print("tBar.txt=\"Favourite > Process Run\"");
        Nextion_object.NextionEndCommand();
      }
      if (ID == 18) {
        Nextion.print("tBar.txt=\"Details\"");
        Nextion_object.NextionEndCommand();
      }
      break;
    case ProcessSummary_t:       //Presets&Favourite
      if (NpPresetFavFlag == 0)  //Np
      {
        Nextion.print("tBar.txt=\"New Process > Summary\"");
        Nextion_object.NextionEndCommand();
      } else if (NpPresetFavFlag == 1)  //Presets
      {
        Nextion.print("tBar.txt=\"Preset > Summary\"");
        Nextion_object.NextionEndCommand();
      } else if (NpPresetFavFlag == 2)  //Favourite
      {
        Nextion.print("tBar.txt=\"Favourite > Summary\"");
        Nextion_object.NextionEndCommand();
      }
      break;
    case ProcessSummary_c:       //Presets&Favourite
      if (NpPresetFavFlag == 0)  //Np
      {
        Nextion.print("tBar.txt=\"New Process > Summary\"");
        Nextion_object.NextionEndCommand();
      } else if (NpPresetFavFlag == 1)  //Presets
      {
        Nextion.print("tBar.txt=\"Preset > Summary\"");
        Nextion_object.NextionEndCommand();
      } else if (NpPresetFavFlag == 2)  //Favourite
      {
        Nextion.print("tBar.txt=\"Favourite > Summary\"");
        Nextion_object.NextionEndCommand();
      }
      break;
  }
}

//---------------------------------------------------------RTC DATE AND TIME SETTING -------------------------------------
// void ReceiveRTCfromNextion()
// {
//     if(Nextion.available() >= 5)
//     {
//         uint8_t day = Nextion.read();
//         uint8_t month = Nextion.read();
//         uint16_t year = Nextion.read();
//         uint8_t hour = Nextion.read();
//         uint8_t minute = Nextion.read();

//         RTC_object.SetRTC(day,month,year,hour,minute);
//     }
// }

void ReceiveRTCfromNextion()
{
    if (Nextion.available() >= 10)
    {
        uint8_t h1 = Nextion.read();
        uint8_t h2 = Nextion.read();
        uint8_t h3 = Nextion.read();
        uint8_t h4 = Nextion.read();

        if(h1 == 0x23 && h2 == 0x02 && h3 == 0x42 && h4 == 0x01)
        {
            uint8_t day = Nextion.read();
            uint8_t month = Nextion.read();
            uint8_t hour = Nextion.read();
            uint8_t minute = Nextion.read();

            // uint16_t year = (Nextion.read() << 8) | Nextion.read();
            uint16_t year = Nextion.read() | (Nextion.read() << 8);
            RTC_object.SetRTC(day, month, year, hour, minute);
        }
    }
}
// -----------------------------------------------------TIMER FUNCTION DEFINATION------------------------------------------------
void Nextion_process_Timing() 
{  //Serial.println("Reached Ticker function");
  Process_time--;
  //Process Comleted
  if (Process_time == 0) {  //kishan changed
    process_flag++;
    Nextion_object.Nextion_ProcessSwitch();
    //Buzzer
    if (flowSensor_read == 0) {
      BuzzFlag = 1;
      Buzzer_object.Buzzer_TickBeep(2000, 1000, 1);
    }  //If no flow error then Process Buzzer
  }

  // Decrease total time (hours and minutes)
  if (total_time_1 > 0 || total_time_2 > 0) {
    total_time_2--;
    if (total_time_2 < 0) {
      total_time_1--;
      total_time_2 = 59;  // Reset minutes to 59 when reaching 0
    }
  }
  //Automatic Fixed Vacuum 3
  if (total_time_1 == 0 && total_time_2 == 6)  //Recovery mid Vacuum :: Fixed Automatic Vacuum
  {
    //Automatic Vacuum 3
    autoVacDuration = Fixed_AutoVacDuration4 * 1000;
    vacuumTickFlag = 1;
    Vacuum_object.vacuumTick();
    //  Serial.print("autoVacDuration 3 : "); Serial.println(autoVacDuration); Serial.println(Process_time);
  }

  // If both hours and minutes are 0, redirect to process run page
  if (total_time_1 == 0 && total_time_2 == 0) {
    total_time_1 = 0;
    total_time_2 = 0;
    //Automatic Vacuum 2
    autoVacDuration = autoVacDuration3 * 1000;
    // Serial.print("autoVacDuration 4 : "); Serial.println(autoVacDuration);
    vacuumTickFlag = 1;
    Vacuum_object.vacuumTick();  //USE DELAY INSTEAD TO KEEP PAGE ON HOLD
    // Vacuum_object.vacuumTest();
    // Nextion.print("vis t2,1"); Nextion_object.NextionEndCommand();  //Text visibility on  "Insufficient Water Flow!"
    Nextion.print("page 12");
    Nextion_object.NextionEndCommand();
    page = ProcessSummary_c;
    BuzzFlag = 1;
    Buzzer_object.Buzzer_TickBeep(200, 500, 1);  //800
  }
  //Nextion Display
  Nextion.print("n6.val=" + String(total_time_1));
  Nextion_object.NextionEndCommand();
  Nextion.print("n7.val=" + String(total_time_2));
  Nextion_object.NextionEndCommand();
}

void Setting_Timing() 
{
  Process_time--;
  if (Process_time == 0) {
    heaterFlag = 0;
    Heater_object.Heater_tigger();
    Process_Settingtimer.stop();
  }
  // Decrease total time (hours and minutes)
  if (total_time_1 > 0 || total_time_2 > 0) {
    total_time_2--;
    if (total_time_2 < 0) {
      total_time_1--;
      total_time_2 = 59;  // Reset minutes to 59 when reaching 0
    }
  }
  // If both hours and minutes are 0, redirect to process run page
  if (total_time_1 == 0 && total_time_2 == 0) {
    total_time_1 = 0;
    total_time_2 = 0;
    BuzzFlag = 1;
    Buzzer_object.Buzzer_TickBeep(200, 500, 1);  //800
  }
  //Nextion Display
  Nextion.print("n6.val=" + String(total_time_1));
  Nextion_object.NextionEndCommand();
  Nextion.print("n7.val=" + String(total_time_2));
  Nextion_object.NextionEndCommand();
}

void NextionClass::NextionTicker_Update() 
{
  Process_timer.update();
  Process_SwitchERtimer.update();
  Process_Settingtimer.update();
}
//------------------------------------------------------------PROCESS CHANGE---------------------------------------------------------------
void NextionClass::Nextion_ProcessSwitch() 
{
 switch (process_flag) 
  {
    if(NameSelectFlag==1) {  Nextion.print("t6.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\""); Nextion_object.NextionEndCommand(); }
    else if(NameSelectFlag == 0) {Nextion.print("t6.txt=\"" + String(NPSolventArray[solvent_no]) + "\""); Nextion_object.NextionEndCommand(); } //New Process

    case 0: Nextion_object.Nextion_Boiling(); break;   //Process : Boiling  initialisation ::  AutoVac_StartDuration=(boil_time-6)*60000; AutoVac_timer.interval(AutoVac_StartDuration); AutoVac_timer.start(); Serial.println("Boil vacuum Case : ");  Serial.println(AutoVac_StartDuration);
    case 1: Nextion_object.Nextion_Rinsing(); break;   //Process : Rinsing  initialisation :: AutoVac_StartDuration=(boil_time-)*1000; AutoVac_timer.interval(AutoVac_StartDuration); AutoVac_timer.start();
    case 2: Nextion_object.Nextion_Recovery(); break;  //Process : Recovery  initialisation    :: AutoVac_StartDuration=(recover_time-4)*60000; AutoVac_timer.interval(AutoVac_StartDuration); AutoVac_timer.start(); Serial.println("Recovery vacuum Case : ");  Serial.println(AutoVac_StartDuration);
    case 3: NextionReset(); break;                     //Process : STOP
  }
}

void SwitchtoUserERFun() 
{
  FiveMinTime++;
  // Serial.print("FiveMinTime : "); Serial.println(FiveMinTime);
  if (FiveMinTime == 5) {
    //Switch ER to User defined after Fast heating
    Process_energyMode = boil_er;
    //Heater PWM Start
    ER = 0;                        //Enable to take values activate Energy mode assignment
    Heater_object.Heater_Emode();  //assigns values of energy on/off timing
    Process_SwitchERtimer.stop();
  }
}

//------------------------------------------------------------DISPLAY------------------------------------------------------------------------
void NextionClass::Nextion_Boiling() 
{  //Serial.println("BOILING");
                                        //Automatic Vacuum timer ON / Start Automatic Vacuum Ticker
  // AutoVacOnFlag = 1;
  //Assign Time,energy mode Parameter :: For FAST PRE HEATING
  Process_time = boil_time;
  Process_energyMode = 8;  // Process_energyMode = boil_er;
  // Serial.print("time : ");   Serial.println(Process_time); Serial.print("ER : ");   Serial.println(Process_energyMode);
  // Serial.println("SwitchToUserEr_time 1 : "); Serial.println(Process_energyMode);
  //Heater PWM Start
  ER = 0;                        //Enable to take values activate Energy mode assignment
  Heater_object.Heater_Emode();  //assigns values of energy on/off timing
                                 //Display Content on Nextion
  TitleBar();                    //for tab
  // Nextion.print("t6.txt=\"" + String(SubSolventArray[subsolvent_no]) + "\"");
  Nextion.print("t2.txt=\"Boiling\"");
  Nextion_object.NextionEndCommand();
  Nextion.print("n0.val=" + String(boil_er));
  Nextion_object.NextionEndCommand();
  Nextion.print("n1.val=" + String(boil_time));
  Nextion_object.NextionEndCommand();
  Nextion.print("p2.pic=43");
  Nextion_object.NextionEndCommand();
  //Process Content on Nextion
  Nextion.print("n6.val=" + String(total_time_1));
  Nextion_object.NextionEndCommand();
  Nextion.print("n7.val=" + String(total_time_2));
  Nextion_object.NextionEndCommand();
  //Start timer :: BOILING PROCESS
  //  delay(100);  //commented
  //Buzzer Beep

  //Start Backcounting Timer & Start Heater pwm
  TimerOnflag = 1;
  heaterFlag = 1;
}

void NextionClass::Nextion_Rinsing() 
{  //Serial.println("RINSING");
                                        //Assign Time,energy mode Parameter
  Process_time = rinse_time;
  Process_energyMode = rinse_er;
  //Automatic Vacuum 1
  autoVacDuration = autoVacDuration1 * 1000;
  vacuumTickFlag = 1;
  Vacuum_object.vacuumTick();
  //  Serial.print("autoVacDuration 1 : ");Serial.println(autoVacDuration);
  // Serial.print("time : ");   Serial.println(Process_time); Serial.print("ER : ");   Serial.println(Process_energyMode);
  //Heater PWM Start
  ER = 0;                        //Enable to take values activate Energy mode assignment
  Heater_object.Heater_Emode();  //assigns values of energy on/off timing
                                 //Display Content on Nextion
  Nextion.print("t2.txt=\"Rinsing\"");
  Nextion_object.NextionEndCommand();
  Nextion.print("n0.val=" + String(rinse_er));
  Nextion_object.NextionEndCommand();
  Nextion.print("n1.val=" + String(rinse_time));
  Nextion_object.NextionEndCommand();
  Nextion.print("p2.pic=44");
  Nextion_object.NextionEndCommand();
  //Buzzer Beep

  //Start Backcounting Timer
  //  TimerOnflag=1;
  //Start Heater pwm

  //Start Automatic Vacuum Ticker
}

void NextionClass::Nextion_Recovery() 
{  //Serial.println("RECOVERY");
                                         //Assign Time,energy mode Parameter
  Process_time = recover_time;
  Process_energyMode = recover_er;
  //Automatic Vacuum 2
  autoVacDuration = autoVacDuration2 * 1000;
  vacuumTickFlag = 1;
  Vacuum_object.vacuumTick();
  // Serial.print("autoVacDuration 2 : ");  Serial.println(autoVacDuration);
  // Serial.print("time : ");   Serial.println(Process_time); Serial.print("ER : ");   Serial.println(Process_energyMode);
  //Heater PWM Start
  ER = 0;                        //Enable to take values activate Energy mode assignment
  Heater_object.Heater_Emode();  //assigns values of energy on/off timing

  //Display Content on Nextion
  Nextion.print("t2.txt=\"Recovery\"");
  Nextion_object.NextionEndCommand();
  Nextion.print("n0.val=" + String(recover_er));
  Nextion_object.NextionEndCommand();
  Nextion.print("n1.val=" + String(recover_time));
  Nextion_object.NextionEndCommand();
  Nextion.print("p2.pic=45");
  Nextion_object.NextionEndCommand();
  //Buzzer Beep
}

void NPProcessParameterCollect() 
{  //Serial.println("NPProcessParameterCollect");
                                    //Recieve Process Parameters data from Nextion
  if (Nextion.available() >= 6)     // 6 Parameter Data Recieved & 9 Parameter got to Process
  {
    int8_t Recieved_boil_er = Nextion.read();
    int8_t Recieved_rinse_er = Nextion.read();
    int8_t Recieved_recover_er = Nextion.read();
    uint16_t Recieved_boil_time = Nextion.read();
    uint16_t Recieved_rinse_time = Nextion.read();
    uint16_t Recieved_recover_time = Nextion.read();
    uint8_t terminate = Nextion.read();  //not required since not starting process right away
                                         //Assign ER,Time
    boil_er = Recieved_boil_er;
    rinse_er = Recieved_rinse_er;
    recover_er = Recieved_recover_er;
    boil_time = Recieved_boil_time;
    rinse_time = Recieved_rinse_time;
    recover_time = Recieved_recover_time;
  }
  if (eeprom_saveFlag == 0)  //Just assign values for further Process ::|| eeprom_savePresetFlag == 0
  {                          //Serial.println("process start button");
                             //Time distribution for backcounting  [Process Bar calculation also do here]
    total_time = boil_time + rinse_time + recover_time;
    total_time_1 = total_time / 60;
    pctotal_time_1 = total_time_1;
    total_time_2 = total_time % 60;
    pctotal_time_2 = total_time_2;
    // SwitchToUserEr_time = total_time - 5;
    //Automatic Vacuum Calculation
    AutoVacTime1 = boil_time * 60000;                    //after Last min of boil stage       //(boil_time-5)*60000;     //Auto Vac after last 5th min of boiling stage
    AutoVacTime2 = (total_time - recover_time) * 60000;  //Auto Vac after start of Recovery stage
    AutoVacTime3 = recover_time * 60000;                 //after Last min of recovery stage
  } else if (eeprom_saveFlag == 1)                       //Store values in eeprom :: Save Parameters :: Write parmeters to EEPROM
  {                                                      //Serial.println("Save parameter button");
    ParameterArray[0] = boil_er;
    ParameterArray[1] = boil_time;
    ParameterArray[2] = rinse_er;
    ParameterArray[3] = rinse_time;
    ParameterArray[4] = recover_er;
    ParameterArray[5] = recover_time;

    Eeprom_object.Eeprom_NpSolventWrite(solvent_no);
    eeprom_saveFlag = 0;  //no need as already assigned to ID wise logic
  }
}

void PresetProcessParameterCollect()
{  //Serial.println("PresetProcessParameterCollect");
                                        //Recieve Process Parameters data from Nextion
  if (Nextion.available() >= 6)         // 6 Parameter Data Recieved & 9 Parameter got to Process
  {
    int8_t Recieved_boil_er = Nextion.read();
    int8_t Recieved_rinse_er = Nextion.read();
    int8_t Recieved_recover_er = Nextion.read();
    uint16_t Recieved_boil_time = Nextion.read();
    uint16_t Recieved_rinse_time = Nextion.read();
    uint16_t Recieved_recover_time = Nextion.read();
    uint8_t terminate = Nextion.read();  //not required since not starting process right away
                                         //Assign ER,Time
    boil_er = Recieved_boil_er;
    rinse_er = Recieved_rinse_er;
    recover_er = Recieved_recover_er;
    boil_time = Recieved_boil_time;
    rinse_time = Recieved_rinse_time;
    recover_time = Recieved_recover_time;
    //Reading Parameters
    //  Serial.println("------------------------------------");
    //   Serial.print("boil_er :"); Serial.println( Recieved_boil_er);
    //   Serial.print("rinse_er :"); Serial.println( Recieved_rinse_er);
    //   Serial.print("recover_er :"); Serial.println( Recieved_recover_er);
    //   Serial.print("boil_time :"); Serial.println( Recieved_boil_time);
    //   Serial.print("rinse_time :"); Serial.println( Recieved_rinse_time);
    //   Serial.print("recover_time :"); Serial.println( Recieved_recover_time);
    //   Serial.print("terminate :"); Serial.println(terminate);
    //  Serial.println("------------------------------------");
  }
  if (eeprom_savePresetFlag == 0)  //Just assign values for further Process ::|| eeprom_savePresetFlag == 0
  {                                //Serial.println("process start button");
                                   //Time distribution for backcounting  [Process Bar calculation also do here]
    total_time = boil_time + rinse_time + recover_time;
    total_time_1 = total_time / 60;
    pctotal_time_1 = total_time_1;
    total_time_2 = total_time % 60;
    pctotal_time_2 = total_time_2;
    // SwitchToUserEr_time = total_time - 5;
    //Automatic Vacuum Calculation
    AutoVacTime1 = (boil_time - 5) * 60000;              //Auto Vac after last 5th min of boiling stage
    AutoVacTime2 = (total_time - recover_time) * 60000;  //Auto Vac after start of Recovery stage
    //  AutoVacTime2 = (total_time-5)*60000; //(recover_time - 5) *1000;//(recover_time-5)*60*1000;

    //  Serial.println("------------------------------------");
    //   Serial.print("total_time :"); Serial.println(total_time);
    //   //  Serial.print("total_time_1 :"); Serial.println(total_time_1);
    //   //  Serial.print("total_time_2 :"); Serial.println(total_time_2);
    //   Serial.print("pctotal_time_1 :"); Serial.println(pctotal_time_1);
    //   Serial.print("pctotal_time_2 :"); Serial.println(pctotal_time_2);
    //   Serial.print("AutoVacTime1 :"); Serial.println(AutoVacTime1);
    //   Serial.print("AutoVacTime2 :"); Serial.println(AutoVacTime2);
    //  Serial.println("------------------------------------");
  } else if (eeprom_savePresetFlag == 1)  //Store values in eeprom :: Save Parameters :: Write parmeters to EEPROM
  {                                       // Serial.println("Save parameter button preset");
    ParameterArray[0] = boil_er;
    ParameterArray[1] = boil_time;
    ParameterArray[2] = rinse_er;
    ParameterArray[3] = rinse_time;
    ParameterArray[4] = recover_er;
    ParameterArray[5] = recover_time;

    Eeprom_object.Eeprom_PresetSolventWrite(subsolvent_no);
    eeprom_savePresetFlag = 0;  //no need as already assigned to ID wise logic
  }
}

void UserSolventSelection()  //based on solvent selected it is assigned solvent no. then goes to eeprom & reads value then print to nextion display
{
  switch (ID)
   {
    case PetEth60_80: solvent_no = 1; break;   //kishan changed
    case PetEth40_60: solvent_no = 2; break;
    case n_Hexane: solvent_no = 3; break;
    case Acetone: solvent_no = 4; break;
    case Ethanol: solvent_no = 5; break;
    case Cloroform: solvent_no = 6; break;
    case Toluene: solvent_no = 7; break;
    case Custom: solvent_no = 8; break;
   }
  //Read EEPROM Value of particular solvent
  Eeprom_object.Eeprom_NpSolventRead(solvent_no);
}

void PresetSolventSelection()  //based on solvent selected it is assigned solvent no. then goes to eeprom & reads value then print to nextion display
{
  NameSelectFlag = 0;   //kishan changed
  switch (ID)
   {
    case PetEth60_80: solvent_no = 1; break;
    case PetEth40_60: solvent_no = 2; break;
    case n_Hexane: solvent_no = 3; break;
    case Acetone: solvent_no = 4; break;
    case Ethanol: solvent_no = 5; break;
    case Cloroform: solvent_no = 6; break;
    case Toluene: solvent_no = 7; break;
    case Custom: solvent_no = 8; break;
   }
  sendCheckboxStatusToNextion(solvent_no);  //Reads and display's the checkbox to particular position
  Eeprom_object.Eeprom_PresetSolventReadCollective(solvent_no);//Reads valve of solvent parameters from eeprom | assigns to n1-n30 | display to nextion
  // Serial.print("solvent_no : "); Serial.println(solvent_no);
}

void PresetSubSolventSelection()  //based on solvent selected it is assigned solvent no. then goes to eeprom & reads value then print to nextion display
{                                 //State = 0 : Chceckbox (Fav) && State = 1 : Presets
  //For selecting solevnts
  // Serial.print("PresetSubSolventSelection");
  NameSelectFlag = 1;  //Preset
  if (solvent_no == 1) {
    switch (ID) {
      case preset1: subsolvent_no = 1; break;
      case preset2: subsolvent_no = 2; break;
      case preset3: subsolvent_no = 3; break;
      case preset4: subsolvent_no = 4; break;
      case preset5: subsolvent_no = 5; break;
    }
  } else if (solvent_no == 2) {
    switch (ID) {
      case preset1: subsolvent_no = 6; break;
      case preset2: subsolvent_no = 7; break;
      case preset3: subsolvent_no = 8; break;
      case preset4: subsolvent_no = 9; break;
      case preset5: subsolvent_no = 10; break;
    }
  } else if (solvent_no == 3) {
    switch (ID) {
      case preset1: subsolvent_no = 11; break;
      case preset2: subsolvent_no = 12; break;
      case preset3: subsolvent_no = 13; break;
      case preset4: subsolvent_no = 14; break;
      case preset5: subsolvent_no = 15; break;
    }
  } else if (solvent_no == 4) {
    switch (ID) {
      case preset1: subsolvent_no = 16; break;
      case preset2: subsolvent_no = 17; break;
      case preset3: subsolvent_no = 18; break;
      case preset4: subsolvent_no = 19; break;
      case preset5: subsolvent_no = 20; break;
    }
  } else if (solvent_no == 5) {
    switch (ID) {
      case preset1: subsolvent_no = 21; break;
      case preset2: subsolvent_no = 22; break;
      case preset3: subsolvent_no = 23; break;
      case preset4: subsolvent_no = 24; break;
      case preset5: subsolvent_no = 25; break;
    }
  } else if (solvent_no == 6) {
    switch (ID) {
      case preset1: subsolvent_no = 26; break;
      case preset2: subsolvent_no = 27; break;
      case preset3: subsolvent_no = 28; break;
      case preset4: subsolvent_no = 29; break;
      case preset5: subsolvent_no = 30; break;
    }
  } else if (solvent_no == 7) {
    switch (ID) {
      case preset1: subsolvent_no = 31; break;
      case preset2: subsolvent_no = 32; break;
      case preset3: subsolvent_no = 33; break;
      case preset4: subsolvent_no = 34; break;
      case preset5: subsolvent_no = 35; break;
    }
  } else if (solvent_no == 8) {
    switch (ID) {
      case preset1: subsolvent_no = 36; break;
      case preset2: subsolvent_no = 37; break;
      case preset3: subsolvent_no = 38; break;
      case preset4: subsolvent_no = 39; break;
      case preset5: subsolvent_no = 40; break;
    }
  }
  // Serial.print("subsolvent_no : "); Serial.println(subsolvent_no);
  if (State == 0) { ReadCheckBoxStatus(); }  //Serial.println("ReadCheckBoxStatus");
  else if (State == 1) {
    Eeprom_object.Eeprom_PresetSolventRead(subsolvent_no);
  }  //NpPresetFavFlag = 1; here//Serial.println("Eeprom_PresetSolventRead"); //Read EEPROM Value of particular solvent
}

void NextionClass ::NextionParameterUpdate()  //updates the 6+2 & 5x6 parameters to nextion for user select menu  for  new process / Preset | Favourites Menu
{
  //-----------------------------------Sending Data to nextion & Page Change----------------------
  if (NpPresetFavFlag == 0)  //New Process
  {                          // Serial.println("New Process");   //Independent Process whole different loop
    // DisplayParametersNpP();
    Nextion.print("page 3");
    Nextion_object.NextionEndCommand();
    page = UserSelectPage;
    DisplayParametersNpP();
  } else if (NpPresetFavFlag == 1)  //Preset
  {
    // DisplayParametersNpP();
    // Nextion.print("vis b2,1");  Nextion_object.NextionEndCommand();  //SAVE button Unhide
    Nextion.print("page 17");
    Nextion_object.NextionEndCommand();
    page = PresetEditPage;
    Nextion.print("vis b2,1");
    Nextion_object.NextionEndCommand();  //SAVE button Unhide
    Nextion.print("tBar.txt=\"Solvent Select > Preset Edit\"");
    Nextion_object.NextionEndCommand();
    DisplayParametersNpP();
    //  TitleBar();
    // Serial.println("Preset");
  }
  if (NpPresetFavFlag == 2)  //Favourites
  {
    Nextion.print("page 19");
    Nextion_object.NextionEndCommand();
    page = FavouritesListPage;
    DisplayParametersFav();
  }
}

void NextionClass ::FavNextionParameterUpdate()  //updates the 6+2 & 5x6 parameters to nextion for user select menu  for  new process / Preset | Favourites Menu
{
  if (NpPresetFavFlag == 2)  //Fav Edit Page
  {
    Nextion.print("page 17");
    Nextion_object.NextionEndCommand();
    page = PresetEditPage;
    Nextion.print("vis b2,0");
    Nextion_object.NextionEndCommand();  //SAVE button hide
    Nextion.print("tBar.txt=\"Favourite > Favourite Edit\"");
    Nextion_object.NextionEndCommand();
  }
}

void DisplayParametersNpP()  //Only for NP & Preset List
{
  Nextion.print("n0.val=" + String(boil_er));
  Nextion_object.NextionEndCommand();
  Nextion.print("n1.val=" + String(boil_time));
  Nextion_object.NextionEndCommand();
  Nextion.print("n2.val=" + String(rinse_er));
  Nextion_object.NextionEndCommand();
  Nextion.print("n3.val=" + String(rinse_time));
  Nextion_object.NextionEndCommand();
  Nextion.print("n4.val=" + String(recover_er));
  Nextion_object.NextionEndCommand();
  Nextion.print("n5.val=" + String(recover_time));
  Nextion_object.NextionEndCommand();
  //TotalTime
  Nextion.print("n6.val=" + String(total_time_1));
  Nextion_object.NextionEndCommand();
  Nextion.print("n7.val=" + String(total_time_2));
  Nextion_object.NextionEndCommand();
  //Serial.println("NextionParameterUpdated");
}

void DisplayParametersFav()  // For Fav List
{
  // Update names in the Favs List
  for (uint8_t i = 0; i < MaxFav; i++) 
  {
    FavValues[i] = Eeprom_object.EepromFavs_Read(FavMemory[i]);         // Read favorite solvent index from EEPROM
    FavouritesSubsolventArrayNames[i] = SubSolventArray[FavValues[i]];  // Map solvent index to name
    // Send the updated names to the Nextion display
    Nextion.print("t" + String(i) + ".txt=\"" + String(FavouritesSubsolventArrayNames[i]) + "\"");
    Nextion_object.NextionEndCommand();
  }
  // Update parameters in the Favs List
  for (uint8_t i = 0; i < MaxFav; i++) {
    for (uint8_t j = 0; j < 6; j++) {
      // Calculate the Nextion variable name dynamically (e.g., "n10" for Fav 1, Param 0)
      String paramVar = "n" + String((i * 6) + j + 1);
      //Serial.print(paramVar + " = "); Serial.println(SolventParameterFavArrayMain[i][j]);
      Nextion.print(paramVar + ".val=" + String(SolventParameterFavArrayMain[i][j]));
      Nextion_object.NextionEndCommand();
    }
  }
  //  Serial.println("Favourite List Parameters Updated on Nextion Display");
}

//----------------------------------Favourites-----------------------------
void ReadCheckBoxStatus()  //Read the checkbox/Fav status as per Nextion's Input & stores to favrouites array :: //Later eeprom! as soon as selected/back button
{
  // NpPresetFavFlag=3;
  if (Nextion.available() > 0)  //Read from Nextion
  {
    bool ckboxselect = Nextion.read();
    //Always Read last index of list
    lastIndex = Eeprom_object.EepromSettings_Read(LAST_FAV_INDEX_MEM); 
    if (lastIndex >= MaxFav|| lastIndex == 255) // If uninitialized or out of bounds
     {  
      lastIndex = 0; 
      Eeprom_object.EepromSettings_Write(LAST_FAV_INDEX_MEM, lastIndex);
     }
 
    // Serial.print("subsolvent_no : "); Serial.println(subsolvent_no);
    // Serial.print("ckboxselect : ");   Serial.println(ckboxselect);

    if (ckboxselect == 1) { addSubsolventToFavorites(subsolvent_no,lastIndex); }
    if (ckboxselect == 0) { removeSubsolventFromFavorites(subsolvent_no,lastIndex); }
  }
} 

bool isFavListEmpty()
{
  for (uint8_t i = 0; i < MaxFav; i++)
  {
    if (FavValues[i] != 0)
      return false;  // Found a non-empty slot
  }
  return true;  // All are zero -> empty
}

void addSubsolventToFavorites(uint8_t subsolvent_no, uint8_t &lastIndex) 
{
  lastIndex = Eeprom_object.EepromSettings_Read(LAST_FAV_INDEX_MEM);

  // Reset index if list empty or invalid
  if (isFavListEmpty() || lastIndex >= MaxFav || lastIndex == 255)
  {
    lastIndex = 0;
  }

  // Prevent duplicate addition (optional but recommended)
  for (uint8_t i = 0; i < MaxFav; i++)
  {
    if (FavValues[i] == subsolvent_no)
      return; // Already in favorites
  }

  // Add new solvent at the available index
  FavValues[lastIndex] = subsolvent_no;

  // Update next index (wrap around FIFO)
  lastIndex = (lastIndex + 1) % MaxFav;

  // Save to EEPROM
  Eeprom_object.EepromSettings_Write(LAST_FAV_INDEX_MEM, lastIndex);
  FavSubSolventArrayRead(); // Commit array to EEPROM
}

void removeSubsolventFromFavorites(uint8_t subsolvent_no, uint8_t &lastIndex) 
{
  bool found = false;

  // Find and remove the subsolvent
  for (uint8_t i = 0; i < MaxFav; i++) 
  {
    if (FavValues[i] == subsolvent_no)
    {
      found = true;
      // Shift elements down
      for (uint8_t j = i; j < MaxFav - 1; j++)
      {
        FavValues[j] = FavValues[j + 1];
      }
      FavValues[MaxFav - 1] = 0;  // Clear last
      break;
    }
  }

  if (found)
  {
    // Write updated favorites to EEPROM
    FavSubSolventArrayRead();

    // Check if list became empty
    if (isFavListEmpty())
    {
      lastIndex = 0;
    }
    else
    {
      // Find first empty slot (for next add)
      for (uint8_t i = 0; i < MaxFav; i++)
      {
        if (FavValues[i] == 0)
        {
          lastIndex = i;
          break;
        }
      }
    }

    // Update EEPROM with new index
    Eeprom_object.EepromSettings_Write(LAST_FAV_INDEX_MEM, lastIndex);
  }
}

/*
// Function to add a subsolvent number to the FIFO array
void addSubsolventToFavorites(uint8_t subsolvent_no,uint8_t &lastIndex) 
{
   lastIndex = Eeprom_object.EepromSettings_Read(LAST_FAV_INDEX_MEM);  // Read last stored index
   if (lastIndex >= MaxFav || lastIndex == 255) 
   {  
       lastIndex = 0;  // Start fresh if uninitialized
   }
   // Add new solvent at the last stored index
   FavValues[lastIndex] = subsolvent_no;
   // Update to the next index
   lastIndex = (lastIndex + 1) % MaxFav;  // Wrap around if at max
   // Save the updated index back to EEPROM
   Eeprom_object.EepromSettings_Write(LAST_FAV_INDEX_MEM, lastIndex);  
  // Serial.print("add lastIndex :");Serial.println(lastIndex);
  FavSubSolventArrayRead();              // Print the array to the serial monitor for debugging
}

// Function to remove a subsolvent number from the FIFO array
void removeSubsolventFromFavorites(uint8_t subsolvent_no,uint8_t &lastIndex) 
{
  // Find the index of the subsolvent_no
  for (int i = 0; i < MaxFav; i++) 
  {
    if (FavValues[i] == subsolvent_no)
    {
      // Shift elements down to fill the gap
      for(int j = i; j < MaxFav - 1; j++) 
      {
        FavValues[j] = FavValues[j + 1];
      }
      // Set the last element to 0
       FavValues[MaxFav - 1] = 0;
      lastIndex = (lastIndex - 1 + MaxFav) % MaxFav;  // Adjust last index
      //  Serial.print("remove lastIndex :");Serial.println(lastIndex);
      Eeprom_object.EepromSettings_Write(LAST_FAV_INDEX_MEM, lastIndex);
      break;
    }
  }
  FavSubSolventArrayRead();  // Print the array to the serial monitor for debugging
}
*/


void FavSubSolventArrayRead()  //Displays when favourites menu from main menu page is called ::::::: For TESTING ::writes basically
{
  //  Serial.print("FAV ARRAY Write : ");
  for (uint8_t i = 0; i < MaxFav; i++) 
  {
    Eeprom_object.EepromFavs_Write(FavMemory[i], FavValues[i]);
    delay(5);  // Delay between write operations
    // Serial.print(FavValues[i]); Serial.print(",");
  }
  // Serial.println(" ");
}
// ---------------------------------------------------------------------

void sendCheckboxStatusToNextion(uint8_t solvent_no) 
{
  // FavValues[];// = {1, 4, 7, 10, 13};
  // Clear all checkboxes on Nextion display
  for (int i = 0; i < 5; i++) 
  {
    Nextion.print("c" + String(i) + ".val=0"); Nextion_object.NextionEndCommand();    
  }
  int lower_index = ((solvent_no - 1) * 5) + 1;
  int upper_index = solvent_no * 5;
  //Serial.println(lower_index);
  //Serial.println(upper_index);
  //Update the checkboxes based on the ChkBoxArray
  for (int i = 0; i < 5; i++)
   {
    int chk_index = (FavValues[i] * (FavValues[i] >= lower_index) * (FavValues[i] <= upper_index));
    if (chk_index != 0)
     {
      chk_index = chk_index - lower_index + 1;
      Nextion.print("c" + String(chk_index - 1) + ".val=1");
      Nextion_object.NextionEndCommand();
      //Serial.println(FavValues[i]);
      //Serial.println(chk_index);
     }
   }
  // Serial.println("sendCheckboxStatusToNextion");
}

void PositionSelection() 
{
  if (ID == 2 || ID == 24) { posSelectFlag1 = !posSelectFlag1; }
  if (ID == 3 || ID == 25) { posSelectFlag2 = !posSelectFlag2; }
  if (ID == 4 || ID == 26) { posSelectFlag3 = !posSelectFlag3; }
  if (ID == 5 || ID == 27) { posSelectFlag4 = !posSelectFlag4; }
  if (ID == 6 || ID == 28) { posSelectFlag5 = !posSelectFlag5; }
  if (ID == 7 || ID == 29) { posSelectFlag6 = !posSelectFlag6; }

  Relay_object.Relay_PositionSelect();
  // Serial.println("P1  P2  P3  P4  P5  P6");
  // Serial.print(posSelectFlag1); Serial.print("   "); Serial.print(posSelectFlag2); Serial.print("   ");  Serial.print(posSelectFlag3); Serial.print("   ");    Serial.print(posSelectFlag4);  Serial.print("   ");  Serial.print(posSelectFlag5); Serial.print("   ");    Serial.println(posSelectFlag6);
}

void SetSensorOverride() 
{
  // Serial.println("SetSensorOverride");
  //Read & Display
  //  Serial.print("SensorSettingPage Read : "); Serial.println(Recieved_SensorFlag);  //Through UI
  //  Nextion.print("n0.val=" + String(autoVacDuration));   Nextion_object.NextionEndCommand();
  //  Eeprom_object.EepromSettings_Read(SensorOverrideAddress);
  //  Nextion.print("b0.val=" + String(Recieved_SensorFlag));   Nextion_object.NextionEndCommand();
}

void SetAutoVacDuration() 
{
  //Read & Display
  //  Serial.print("AutoVacdurationSetting Read :"); Serial.println(autoVacDuration);
  if (ID == 2)
   {
    //Read from EEPROM
    Recieved_AutoVacDuration1 = Eeprom_object.EepromSettings_Read(AutoVacMemory[0]);
    Recieved_AutoVacDuration2 = Eeprom_object.EepromSettings_Read(AutoVacMemory[1]);
    Recieved_AutoVacDuration3 = Eeprom_object.EepromSettings_Read(AutoVacMemory[2]);
    // Serial.println(Recieved_AutoVacDuration1);Serial.println(Recieved_AutoVacDuration2);Serial.println(Recieved_AutoVacDuration3);
    //Display on Nextion
    Nextion.print("n0.val=" + String(Recieved_AutoVacDuration1)); Nextion_object.NextionEndCommand();
    Nextion.print("n1.val=" + String(Recieved_AutoVacDuration2)); Nextion_object.NextionEndCommand();
    Nextion.print("n2.val=" + String(Recieved_AutoVacDuration3)); Nextion_object.NextionEndCommand();
  }
}

void SetCycleCount()  //writing cyclecount values to eeprom
{
  //Increment
  CycleCount++;
  //Write on eeprom
  Eeprom_object.EepromSettings_Write(CycleCountMemory, CycleCount);
  //Serial.println("CycleCount"); Serial.println(CycleCount);

 // Temporary variable for tank message
    RTankCycleCount = CycleCount;
    // Message condition
    if (RTankCycleCount % 2 == 0 && RTankCycleCount != 0)
    {
      RTankMsgShown = true;  // Message should show
      messageDisplayed = false; // Ready to show
      recoveryMsgAcknowledged = false; // Reset acknowledgment
    }
    else
    {
      RTankMsgShown = false;  // no message
    }

}

void Recieved_CalibTemp() 
{       //Room Temperatures
  if (Nextion.available() >= 12)  //  Serial.println("Data recieved"); ::  signFlag //Sign flag : 0=+,1=-
  {
    int IntTempPos1 = 0, IntTempPos2 = 0, IntTempPos3 = 0, IntTempPos4 = 0, IntTempPos5 = 0, IntTempPos6 = 0;
    int MasterTempPos1 = 0, MasterTempPos2 = 0, MasterTempPos3 = 0, MasterTempPos4 = 0, MasterTempPos5 = 0, MasterTempPos6 = 0;


    //Internal Temps
    IntTempPos1 = Nextion.read();
    IntTempPos2 = Nextion.read();
    IntTempPos3 = Nextion.read();
    IntTempPos4 = Nextion.read();
    IntTempPos5 = Nextion.read();
    IntTempPos6 = Nextion.read();
    //Master Temps
    MasterTempPos1 = Nextion.read();
    MasterTempPos2 = Nextion.read();
    MasterTempPos3 = Nextion.read();
    MasterTempPos4 = Nextion.read();
    MasterTempPos5 = Nextion.read();
    MasterTempPos6 = Nextion.read();

    // //Readings
    //  Serial.println("Internal");
    //  Serial.print(IntTempPos1); Serial.print("  |  ");Serial.print(IntTempPos2);Serial.print("  |  ");Serial.print(IntTempPos3);Serial.print("  |  ");Serial.print(IntTempPos4);Serial.print("  |  ");Serial.print(IntTempPos5); Serial.print("  |  ");Serial.println(IntTempPos6);
    //  Serial.println("Master");
    //  Serial.print(MasterTempPos1); Serial.print("  |  ");Serial.print(MasterTempPos2);Serial.print("  |  ");Serial.print(MasterTempPos3);Serial.print("  |  ");Serial.print(MasterTempPos4);Serial.print("  |  ");Serial.print(MasterTempPos5); Serial.print("  |  ");Serial.println(MasterTempPos6);

    //Calculate the Calibration  & write in eeprom and make a final temp formula
    //PROBE 1
    if (MasterTempPos1 >= IntTempPos1) {
      signFlag1 = 0;
      CalibPos1 = MasterTempPos1 - IntTempPos1;
    }  //positive
    else if (MasterTempPos1 < IntTempPos1) {
      signFlag1 = 1;
      CalibPos1 = IntTempPos1 - MasterTempPos1;
    }  //negative
       //PROBE 2
    if (MasterTempPos2 >= IntTempPos2) {
      signFlag2 = 0;
      CalibPos2 = MasterTempPos2 - IntTempPos2;
    }  //positive
    else if (MasterTempPos2 < IntTempPos2) {
      signFlag2 = 1;
      CalibPos2 = IntTempPos2 - MasterTempPos2;
    }  //negative
       //PROBE 3
    if (MasterTempPos3 >= IntTempPos3) {
      signFlag3 = 0;
      CalibPos3 = MasterTempPos3 - IntTempPos3;
    }  //positive
    else if (MasterTempPos3 < IntTempPos3) {
      signFlag3 = 1;
      CalibPos3 = IntTempPos3 - MasterTempPos3;
    }  //negative
       //PROBE 4
    if (MasterTempPos4 >= IntTempPos4) {
      signFlag4 = 0;
      CalibPos4 = MasterTempPos4 - IntTempPos4;
    }  //positive
    else if (MasterTempPos4 < IntTempPos4) {
      signFlag4 = 1;
      CalibPos4 = IntTempPos4 - MasterTempPos4;
    }  //negative
       //PROBE 5
    if (MasterTempPos5 >= IntTempPos5) {
      signFlag5 = 0;
      CalibPos5 = MasterTempPos5 - IntTempPos5;
    }  //positive
    else if (MasterTempPos5 < IntTempPos5) {
      signFlag5 = 1;
      CalibPos5 = IntTempPos5 - MasterTempPos5;
    }  //negative
       //PROBE 6
    if (MasterTempPos6 >= IntTempPos6) {
      signFlag6 = 0;
      CalibPos6 = MasterTempPos6 - IntTempPos6;
    }  //positive
    else if (MasterTempPos6 < IntTempPos6) {
      signFlag6 = 1;
      CalibPos6 = IntTempPos6 - MasterTempPos6;
    }  //negative

    // //Readings
    //  Serial.println("signFlag");
    //  Serial.print(signFlag1); Serial.print("  |  ");Serial.print(signFlag2);Serial.print("  |  ");Serial.print(signFlag3);Serial.print("  |  ");Serial.print(signFlag4);Serial.print("  |  ");Serial.print(signFlag5); Serial.print("  |  ");Serial.println(signFlag6);
    //  Serial.println("CalibPos");
    //  Serial.print(CalibPos1); Serial.print("  |  ");Serial.print(CalibPos2);Serial.print("  |  ");Serial.print(CalibPos3);Serial.print("  |  ");Serial.print(CalibPos4);Serial.print("  |  ");Serial.print(CalibPos5); Serial.print("  |  ");Serial.println(CalibPos6);

    //Save to EEPROM :: ONCE
    Eeprom_object.EepromSet_CalibTempWrite();

    //Assign values
    TempSensor_object.FetchTemperatureReadingsafterCalib();
    //DELAY
    delay(1000);
    //Page to Factory Reset page
    TempReadingEnable = 0;
    TempSensor_object.TempSensorStartStop();  //Temp Readings OFF
    Nextion.print("page 29");
    Nextion_object.NextionEndCommand();
    page = FactoryResetPage;
  }
}
//----------------------------------------Component Testing---------------------------------------
void ExitTestingComponents()
{
  //Monitor Temperature stops
  TempReadingEnable = 0; TempSensor_object.TempSensorStartStop();
  //Reset Flag & Turn Off : Buzzer,Vacuum,SSR,Relay
  BuzCTFlag = 0, VacCTFlag = 0,HeatCTFlag = 0;
  posSelectFlag1=0,posSelectFlag2=0,posSelectFlag3=0,posSelectFlag4=0,posSelectFlag5=0,posSelectFlag6=0;
  Relay_object.Relay_TurnOff();
  Buzzer_object.BuzzerCT();
  Vacuum_object.vacuumOff();
  Heater_object.HeaterCT();
  
  //Page change
  Nextion.print("page 23"); Nextion_object.NextionEndCommand(); page = SettingPage;
}

void InitialiseTestingComponents()
{
  //Monitor Temperature starts
  TempReadingEnable = 1; TempSensor_object.TempSensorStartStop();
}
//--------------Send to pc-------------------
/*
void SendToPC()  //Send to PC
{
  //Existing valves stored :: Data Table
   Serial.println("Sample ID | Sample 1 | Sample 2 | Sample 3 | Sample 4 | Sample 5 | Sample 6 |");
  for (int i = 0; i < 4; i++) // Iterate over 4 rows
   { 
     Serial.print(" SET "); Serial.print(i+1); Serial.print("   :   ");
     for (int j = 0; j < 6; j++) // Iterate over 6 columns
     {
      DataCalDisplayArray[i][j];
      Serial.print(DataCalDisplayArray[i][j],3); Serial.print("   |   "); ///1000.0
     }
      Serial.println("");
   }
  Nextion.print("b2.pco=0"); Nextion_object.NextionEndCommand();
  Serial.println("Data sent completed!");
} */

//-----------------------------------------------------------------------------------------------------------------
void NextionClass ::NextionReset()  //BASICALLY RESETS ALL FLAGS & PROCESSES
{                                   //Serial.println("Process completed");
  NexDisplay_VariableClear();
  NextionStopProcess();
}

void NextionStopProcess()  //stops all the processes
{
  //stop timer
  Process_timer.stop();
  Process_SwitchERtimer.stop();
  //stop Heater ssr(pwm)
  Heater_object.Heater_tigger();
  //stop LedHeater
  Relay_object.Relay_TurnOff();
  //stop vacuum
  //  Vacuum_object.vacuumOff();  //Manual
  //  Vacuum_object.vacuumTick(); // AutoVac_timer1.stop(); AutoVac_timer2.stop();//automatic
  //Stop Solenoid
  Solenoid_object.Solenoid_waterFlow();
}

void NexDisplay_VariableClear()  //Clearing all flags/variables
{
  posSelectFlag1 = 0;
  posSelectFlag2 = 0;
  posSelectFlag3 = 0;
  posSelectFlag4 = 0;
  posSelectFlag5 = 0;
  posSelectFlag6 = 0;
  ManualvacuumFlag = 0;
  process_flag = 0;
  solenoid_flag = 0;
  heaterFlag = 0;
  vacuumTickFlag = 0;
  AutoVac_StartDuration = 0;  //Recieved_SensorFlag=10;-only refresh after restart
  solvent_no = 0, subsolvent_no = 0;
  NpPresetFavFlag = 0;
  eeprom_saveFlag = 0;
  eeprom_savePresetFlag = 0;
  FiveMinTime = 0;
  BuzCTFlag = 0; VacCTFlag = 0; HeatCTFlag = 0;
}

NextionClass Nextion_object = NextionClass();