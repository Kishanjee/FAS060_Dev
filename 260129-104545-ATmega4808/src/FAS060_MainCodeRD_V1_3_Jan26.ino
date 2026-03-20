//------------FAS060 Code Info--------------------------------------------------------------
//Controller : Atmega 4808  ::   FAS060 (code - PCB) Current : CURRENT ONGOING CODE | V.1.3 part 5.3 (part 7)-8 nov | V.1.3 part 8 (12 nov)
//Aim :: Semi Automatic FAT Extractor (FAS060)
//Nextion (HMI)[270 Deg] : Hex to ASCII "65 Page ID State end1 end2 end3"
//Password  :: Factory Reset - 0000  || Component Testing - 1234
// At end just comment all serials :: Code size : 75%,26% | 13%,6% || (70%,26% | 13%,6%)
//-------------------------------Dec 25 Development part 8 latest-----------------------------
// -------------------------------------------------------------V1.3-------------------------------
/*
  Need to add Features :-
   -> 
//----------------------------------------------------------------------------------------------------------
*/
//Author : Shivani Mehar ::  V1.3 (Jan 26) 
//Final Updates Info  :: for validation/release 
// Code updated V1.3   : 

//Code updated V1.1   : 17 sep 24: both Solenoids has been eliminated, password :: 170924 :: 0000
//Code updated V1.2   : 13 Dec 24 : Complted data Menu
//Code updated V1.3 P1: 07 Feb 25 
//Code updated V1.3 P2: 22 Feb 25  data menu + settings features + UI change [20(no as lab bsy with unit)]
//Code updated V1.3 P5: 29 Sep 25 : 1.Data display menu  2.fav & preset 3.solvent name  4.Help section qr  5.Position select/deselect
//--------------------------------------------------------------------------------------------------------------

//Include Library
#include "Ext_Var.h"

//Pin Defination
#define PERIOD_EXAMPLE_VALUE (510)//----------Timer overflow value(12.5 msec timer)   //500

//Function Declraration
void Nextion_disp_chk();
void RTankRecoveryMsg();

Ticker refresh(Nextion_disp_chk, 100, 0, MILLIS);


void setup() 
{
  Serial.begin(9600);           // Serial print
  Serial.println("FAS060 V.1.3 Jan 26 Testing re-validation");  //("FAS060 Main Code V1.2 (Redeveloped)");
  
 //Setups 
  Nextion_object.Nextion_setup();  
  Buzzer_object.Buzzer_setup();
  Relay_object.Relay_setup();
  Solenoid_object.Solenoid_setup();
  Flowswitch_object.Flowswitch_setup();
  Vacuum_object.Vacuum_setup();
  Heater_object.Heater_setup();
  TempSensor_object.TempSensor_setup();
  Eeprom_object.Eeprom_Setup();
  RTC_object.RTC_setup();
 //Timer ISR ::NOT USED YET
   cli();
   /* enable overflow interrupt */
  TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;

   /* set Normal mode */
  TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_NORMAL_gc;
 
   /* disable event counting */
  TCA0.SINGLE.EVCTRL &= ~(TCA_SINGLE_CNTEI_bm);
 
   /* set the period */
  TCA0.SINGLE.PER = PERIOD_EXAMPLE_VALUE;

  TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV64_gc | TCA_SINGLE_ENABLE_bm;/* set clock source (sys_clk/256) */
  /* start timer */
   sei();
  /* ticker timer starts */
  refresh.start();   
}

                             
void loop()
{
  //Function Calling :: Loop 
   RTC_update_timer.update();
   refresh.update();
   Nextion_object.NextionTicker_Update();
   Flowswitch_object.FlowSwitchTicker_Update();
   Heater_object.Heater_ticker_update();
   Vacuum_object.vacuum_update();
   Buzzer_object.BuzzerTicker_Update();  //kishan changed
   Buzzer_object.BuzzerCT_Update();  //kishan changed
   TempSensor_object.TempSensor_TickerUpdate();

    Serial.print("flowSensor_read: ");
    Serial.println(flowSensor_read);
    delay(500);
}

//Function Defination
void Nextion_disp_chk()  //can later ad delay on nextion side and here skip and add on isr
{
 Nextion_object.Nextion_Communication();    // Nex_disp.Nextion_serial_listen();//------------check for data from display
}

//------------------------------------------------TIMER INTERRUPT-------------------------------------------------------------//

ISR(TCA0_OVF_vect)//------------------Timer interrupt ISR
{
  // // ALL Timer/Ticker updates
  //  Nextion_object.NextionTicker_Update();
  //  Flowswitch_object.FlowSwitchTicker_Update();
  //  Heater_object.Heater_ticker_update();
  //  Vacuum_object.vacuum_update();

  TCA0.SINGLE.INTFLAGS = TCA_SINGLE_OVF_bm;
}