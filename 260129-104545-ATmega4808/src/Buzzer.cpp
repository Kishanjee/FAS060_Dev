//Include Library
#include "Ext_Var.h"

//Buzzer Pins
#define BuzzerPin  22 //22

//Declralation
void Buzzer_setup();
void Buzzer_beep(unsigned int);
void Buzzer_TickBeep(unsigned int,unsigned int,uint8_t);
void BuzzerTicker_Update();  //kishan changed
void buzz_on();
void buzz_off();
void BuzzerCT(); //kishan changed


//Buzzer Variables
unsigned int Buzz_delay=0;
unsigned int Buzz_Onduration=0,Buzz_Offduration=0;
uint8_t BuzzItration=0;
bool BuzzFlag=0;
uint8_t remainingIterations = 0;  // Variable to track remaining iterations

//Ticker
Ticker buzzTimer1(buzz_on, Buzz_Offduration,BuzzItration , MILLIS);  
Ticker buzzTimer2(buzz_off, Buzz_Onduration, BuzzItration, MILLIS);
//------>Buzzer_TickBeep(itration,on,off);  //Ticker
//------>Buzzer_beep(on);    //Delay

BuzzerClass::BuzzerClass() {}
//--------------------------------------------------------------------------------------------------

// DEFINATION
void BuzzerClass::Buzzer_setup() 
{
  pinMode(BuzzerPin, OUTPUT);
  Buzzer_object.Buzzer_beep(1000);
}

void BuzzerClass::Buzzer_beep(unsigned int d) //Buzzer with delay :: Buzzer_object.Buzzer_beep(1000);
{ 
  Buzz_delay = d;
  digitalWrite(BuzzerPin, HIGH);
  delay(Buzz_delay);
  digitalWrite(BuzzerPin, LOW);
}

void BuzzerClass::BuzzerTicker_Update()
{
  buzzTimer1.update();
  buzzTimer2.update();
}

// Continuously enforce component-testing on/off state
void BuzzerClass::BuzzerCT_Update()  //kishan changed
{
  if (BuzCTFlag == 0) {
    digitalWrite(BuzzerPin, LOW);
  } else {
    digitalWrite(BuzzerPin, HIGH);
  }
}
//----------------------------Buzzer with ticker-----------------------BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(1000,1000,5);

void BuzzerClass::Buzzer_TickBeep(unsigned int a, unsigned int b,uint8_t c) //CALL :: BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(2,500);   //To call Buzz Fun :: BuzzItration=0; Buzz_duration=0; BuzzFlag=1; Buzzer_object.Buzzer_TickBeep();
{  // BuzzFlag=1; Buzzer_object.Buzzer_TickBeep(1000,500,5);
  Buzz_Onduration=a; Buzz_Offduration=b; BuzzItration=c;
  buzzTimer1.interval(Buzz_Onduration); buzzTimer2.interval(Buzz_Offduration);

  if(BuzzFlag==1) { buzzTimer1.start(); BuzzFlag=0;  }
  else if(BuzzFlag==0) { buzzTimer1.stop(); buzzTimer2.stop();}
}

void BuzzerClass::BuzzerCT()
{
  if(BuzCTFlag==0){ digitalWrite(BuzzerPin, LOW); }
  else if(BuzCTFlag==1){ digitalWrite(BuzzerPin, HIGH); }
}

void buzz_on() 
{
  digitalWrite(BuzzerPin,HIGH);
   if(page == ProcessRunPage && flowSensor_read==1)  //Flow not OK
   {
     //Condenser water flow stop image
       Nextion.print("p6.pic=47"); Nextion_object.NextionEndCommand();  //condenser flow not ok image
       Nextion.print("t7.pco=63488");  Nextion_object.NextionEndCommand();
       Nextion.print("t7.txt=\"Check Water Flow! \"");  Nextion_object.NextionEndCommand();
     
      //  Nextion.print("ProcessWarning.txt=\"Check Water Flow! \"");  Nextion_object.NextionEndCommand();
      //  Nextion.print("vis ProcessWarning,1");  Nextion_object.NextionEndCommand();  //UnHide Process Warning ::.txt 
      //  //Hide Timer 
      //  Nextion.print("vis t3,0");  Nextion_object.NextionEndCommand(); 
      //  Nextion.print("vis t13,0"); Nextion_object.NextionEndCommand(); 
      //  Nextion.print("vis t14,0"); Nextion_object.NextionEndCommand(); 
      //  Nextion.print("vis n6,0");  Nextion_object.NextionEndCommand(); 
      //  Nextion.print("vis n7,0");  Nextion_object.NextionEndCommand();    
    }
  buzzTimer1.stop();
  buzzTimer2.interval(Buzz_Offduration);
  buzzTimer2.start();
}

void buzz_off()
{
  digitalWrite(BuzzerPin,LOW);

  // Decrease remaining iterations
   BuzzItration--;
  
  // If remaining iterations are completed, stop the buzz
  if (BuzzItration == 0) 
   {
      BuzzFlag = 0; // Assuming BuzzerFlag controls the buzz state
      Buzzer_object.Buzzer_TickBeep(0,0,0);
   }
  if(page == ProcessRunPage && flowSensor_read==1)  //Flow OK
   {
    //Condenser water flow  image
       Nextion.print("p6.pic=46"); Nextion_object.NextionEndCommand();       //condenser flow ok image
      //    Nextion.print("t7.pco=2016");  Nextion_object.NextionEndCommand();
       Nextion.print("t7.txt=\"     \"");  Nextion_object.NextionEndCommand();

      //  Nextion.print("ProcessWarning.txt=\"Check Water Flow! \"");  Nextion_object.NextionEndCommand();
      //  Nextion.print("vis ProcessWarning,0");  Nextion_object.NextionEndCommand(); // Hide Process Warning:: .txt
    //  //UnHide Timer 
    //    Nextion.print("vis t3,1");  Nextion_object.NextionEndCommand(); 
    //    Nextion.print("vis t13,1"); Nextion_object.NextionEndCommand(); 
    //    Nextion.print("vis t14,1"); Nextion_object.NextionEndCommand(); 
    //    Nextion.print("vis n6,1");  Nextion_object.NextionEndCommand(); 
    //    Nextion.print("vis n7,1");  Nextion_object.NextionEndCommand(); 
   }
   buzzTimer1.start();
   buzzTimer1.interval(Buzz_Onduration);
   buzzTimer2.stop();
}

BuzzerClass Buzzer_object = BuzzerClass();