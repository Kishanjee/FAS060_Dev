#include <Arduino.h>
#include "Ext_Var.h"

//Flow Switch Pin
volatile int FlowSwitchPin = 24;  //24

//Declralation
void flowswitch_Setup();
void FlowSwitchTicker_Update();
void check_waterFlow();
void check_waterFlowLoop();
void FS_Initialisation();
void FS_ProcessRun();
void FlowWarningTimeElapsed();
void FlowCheckCT();


//FLOWSWITCH Variables
bool flowSensor_read;  //,jumpFlag=0;
uint8_t FlowErrorTime = 0;
bool flowChk_flag = 0;



//Tickers
Ticker FlowCheck_timer(FlowWarningTimeElapsed,60000 ,0, MILLIS);  //60000


FlowSwitchClass::FlowSwitchClass() {}

//-----------------------------------------------------------------------------------------------------------------------------------
// DEFINATION
void FlowSwitchClass::Flowswitch_setup() 
{
  pinMode(FlowSwitchPin, INPUT_PULLUP);                                                   //INPUT_PULLUP
  attachInterrupt(digitalPinToInterrupt(FlowSwitchPin), check_waterFlow, CHANGE);  // Attach interrupt to the limit switch pin
}

void FlowSwitchClass::FlowSwitchTicker_Update() 
{
  FlowCheck_timer.update();
  FlowCheckCT(); 
  if(Recieved_SensorFlag == 1) {  check_waterFlowLoop(); }  //Only when sensor is Active else Flow not checked
}

void check_waterFlow()   //INTRRUPT + Loop
{ 
  if(page == InitialisePage || page == ProcessRunPage && Recieved_SensorFlag == 1) //Only read sensor value while this condition
   {
     flowSensor_read = digitalRead(FlowSwitchPin);  // Serial.print("Flow : "); Serial.println(flowSensor_read);  //Intrrupt

    //       Serial.print("INTERRUPT FLOW VALUE: ");
    //  Serial.println(flowSensor_read);
   }
}

void check_waterFlowLoop()  //IF Flow Sensor Enabled
{
    check_waterFlow();        //Only checks flow status on certain page && settings enabled         //NOT REQUIRED SINCE CALLED IN LOOP ALREAD??????????
     if(page==ProcessRunPage)   //While processrun==page & sensor==active
     {
        FS_ProcessRun();
     }
     if(page==InitialisePage)   //While processrun==page & sensor==active
     {
        FS_Initialisation();
     }
}

//ONLY BE CHECKED IF LIMIT SWITCH IS == ENABLED
void FS_Initialisation() 
{
  if (flowSensor_read == 0)  //FLOW OK
  {
    // Serial.print("Flow Ok : "); Serial.println(flowSensor_read);
    delay(1000);  //Stay on initialise page
    Nextion.print("t1.txt=\"Water Flow  \"");  Nextion_object.NextionEndCommand();  //Clear text on Warning :: Checked
    Nextion.print("p1.pic=38");  Nextion_object.NextionEndCommand();  //"Tick" symbol send to Nextion    
    delay(1000);
   //Buzzer Indication 
    BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(0,0,1);
    Buzzer_object.Buzzer_beep(1500);

    Nextion.print("page 8"); Nextion_object.NextionEndCommand(); page = ProcessRunPage;  //Direct to process run page
    // //for 1 hr process
    // if(n6.val==1 && n7.val==0) { n6.val=0; n7.val=60; } //here if the user select menu has one hour set by user then while trasfering it to Process run screen, it sent as 60 mins and timer starts from 60 mins

   //Start Process
    process_flag = 0;
    Nextion_object.Nextion_ProcessSwitch();
  } 
 if (flowSensor_read == 1)  //FLOW ERROR  //FLOW NOT OK // blink text
  {
    // Serial.print("Flow OFF :"); Serial.println(flowSensor_read);
     Buzzer_object.Buzzer_beep(500);
     delay(500);
   
  }
}

void FS_ProcessRun()  //0-enable & 1-disable :: for keeping it in loop keep in loop the condi of flow_set=0 {} :: INITIAL
{
     if (flowSensor_read == 1 && flowChk_flag==0 )//&& LockFlag==0)  //ALL Not OK        
      {
      //  Serial.println("FLOW RUN NOT OK while process run");
       //Condenser water flow stop image
      // Nextion.print("vis Pw,1");  Nextion_object.NextionEndCommand();  //Bg image
        // Serial.println("ON FLOW SENSOR");
        // Nextion.print("vis ProcessWarning,1");  Nextion_object.NextionEndCommand();  //Warning display unhide
        Nextion.print("p6.pic=47"); Nextion_object.NextionEndCommand();  //Condenser flow off image
        Nextion.print("t7.pco=63488");  Nextion_object.NextionEndCommand();
        Nextion.print("t7.txt=\"Check Water Flow! \"");  Nextion_object.NextionEndCommand();
    //Timer start
        BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(600,600,0);
        FlowCheck_timer.start(); 
       //Flag  
        flowChk_flag=1;
      }
    if (flowSensor_read == 0 && flowChk_flag==1)  //ALL OK
      {
      // Serial.println("FLOW RUN OK while process run"); 
      // Serial.println("OFF FLOW SENSOR");
       BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(0,0,1);
      
      //stop condenser blinling img
      //  Nextion.print("vis Pw,1");  Nextion_object.NextionEndCommand(); //Bg image
      //  Nextion.print("vis ProcessWarning,0");  Nextion_object.NextionEndCommand();  // Hide Process Warning
       Nextion.print("p6.pic=46"); Nextion_object.NextionEndCommand();   //Condenser water flow ok
       Nextion.print("t7.pco=2016");  Nextion_object.NextionEndCommand();
       Nextion.print("t7.txt=\"Running \"");  Nextion_object.NextionEndCommand();
   
      //stop ticker timer 
        FlowCheck_timer.stop();
        
      //Flag Reset 
        flowChk_flag=0;
        FlowErrorTime=0;
      }
}

void FlowWarningTimeElapsed() //Automatic Terminate Process if no action taken till 5 mins
{
  FlowErrorTime++;
  if (FlowErrorTime==2)    //TurnOff Heater 2
  {
    Relay_object.Relay_TurnOff();
  }
  if (FlowErrorTime == 5)  //terminate process after 5 mins 5
  {
    // Nextion.print("t2.txt=\"Insufficient Water Flow! \""); Nextion_object.NextionEndCommand();
    BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(800,500,1);
    Nextion.print("page 11"); Nextion_object.NextionEndCommand();
    page = ProcessSummary_t; //ID=4;
    heaterFlag = 0;
    Heater_object.Heater_tigger();  //Turn Off Heater
    Nextion_object.NextionReset();
    Buzzer_object.Buzzer_beep(2000);
   //Temp Readings Off
    TempReadingEnable=0; TempSensor_object.TempSensorStartStop(); 
   //stop ticker timer 
    FlowCheck_timer.stop();
  }
  // Serial.print("Time Elapsed : "); Serial.println(FlowErrorTime);
}

void FlowCheckCT()
{
 if(page==ComponentsTestingPage) 
  {
   flowSensor_read = digitalRead(FlowSwitchPin);
   Serial.print("Component Test Flow: ");
Serial.println(flowSensor_read);

   if(flowSensor_read == 0)  //FLOW OK
    {
    //  Serial.println("Flow Ok"); 
     Nextion.print("t0.txt=\"Connected\"");  Nextion_object.NextionEndCommand(); 
    }
  if(flowSensor_read == 1)  //FLOW NOT OK
    {
    //  Serial.println("Flow Not Ok"); 
     Nextion.print("t0.txt=\"Disconnected\"");  Nextion_object.NextionEndCommand(); 
    }
  }
}

FlowSwitchClass Flowswitch_object = FlowSwitchClass();