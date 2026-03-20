//Include Library
#include "Ext_Var.h"

//TempSensor Pins
#define rtdPin1 12  //10
#define rtdPin2 13  //11
#define rtdPin3 14  //12
#define rtdPin4 15  //13
#define rtdPin5 16  //14
#define rtdPin6 17  //15


//Declralation
void TempSensor_setup();
void Temp_Reading1();
void Temp_Reading2();
void Temp_Reading3();
void Temp_Reading4();
void Temp_Reading5();
void Temp_Reading6();
void Final_Temp_Readings();
void TempSensor_TickerUpdate();
void TempSensorStartStop();
void Temp_R();

//TempSensor Variables
float R1x = 0, pt_value1, V1in = 0, V1out = 0, AvgV1out = 0, TotalV1out = 0;
float R2x = 0, pt_value2, V2in = 0, V2out = 0, AvgV2out = 0, TotalV2out = 0;
float R3x = 0, pt_value3, V3in = 0, V3out = 0, AvgV3out = 0, TotalV3out = 0;
float R4x = 0, pt_value4, V4in = 0, V4out = 0, AvgV4out = 0, TotalV4out = 0;
float R5x = 0, pt_value5, V5in = 0, V5out = 0, AvgV5out = 0, TotalV5out = 0;
float R6x = 0, pt_value6, V6in = 0, V6out = 0, AvgV6out = 0, TotalV6out = 0;

float Temperature1, Temperature2, Temperature3, Temperature4, Temperature5, Temperature6;  //Final temp value in degree celsius
unsigned int fTemperature1,fTemperature2,fTemperature3,fTemperature4,fTemperature5,fTemperature6;

//Constant Parameters
float R0 = 100;     //113.0; //Resistance of Pt100 at 0 degree
float R1 = 4700.0;  // 100.0;                       //4700.0;
float R2 = 100.0;
float R3 = 4700.0;  // 4700.0;
const float Vs = 5.0;
const float alpha = 0.00385;
bool TempReadingEnable=0;

//Calibration
int8_t CalibPos1=0,CalibPos2=0,CalibPos3=0,CalibPos4=0,CalibPos5=0,CalibPos6=0;
bool signFlag1 = 0,signFlag2 = 0,signFlag3 = 0,signFlag4 = 0,signFlag5 = 0,signFlag6 = 0; //Sign flag : 0=+,1=-


//Ticker
Ticker TempReadingTicker(Final_Temp_Readings, 3000 , 0); //3000  //Temp_Readings at delay of 5 sec , 3


TempSensorClass::TempSensorClass() {}
//--------------------------------------------------------------------------------------------------

// DEFINATION
void TempSensorClass::TempSensor_setup() 
{
  pinMode(rtdPin1, INPUT);
  pinMode(rtdPin2, INPUT);
  pinMode(rtdPin3, INPUT);
  pinMode(rtdPin4, INPUT);
  pinMode(rtdPin5, INPUT);
  pinMode(rtdPin6, INPUT);
}

void TempSensorClass::TempSensor_TickerUpdate()  //Loop
{
  Temp_Reading1();
  Temp_Reading2();
  Temp_Reading3();
  Temp_Reading4();
  Temp_Reading5();
  Temp_Reading6();
  if(page==TemperatureCalibrationPage)
   {
     //Internal :: from Internal Probes :: Keep Updating loop
      Nextion.print("n6.val=" + String(fTemperature1)); Nextion_object.NextionEndCommand();   
      Nextion.print("n7.val=" + String(fTemperature2)); Nextion_object.NextionEndCommand();   
      Nextion.print("n8.val=" + String(fTemperature3)); Nextion_object.NextionEndCommand();   
      Nextion.print("n9.val=" + String(fTemperature4)); Nextion_object.NextionEndCommand();   
      Nextion.print("n10.val=" + String(fTemperature5)); Nextion_object.NextionEndCommand();  
      Nextion.print("n11.val=" + String(fTemperature6)); Nextion_object.NextionEndCommand();  
   }
  TempReadingTicker.update();
}

void TempSensorClass::TempSensorStartStop()
{
  if(TempReadingEnable==1) { TempReadingTicker.start();  TempReadingEnable=0; } //Serial.println("Temperature Reading Started ");
  else if(TempReadingEnable==0) { TempReadingTicker.stop();  }  //Serial.println("Temperature Reading Stopped  ");
}

//Display Internal Probes Temperature on Nextion
void Final_Temp_Readings() //Final Calibrated Temperature Reading
{ 
 if(page==TemperatureCalibrationPage||page==ProcessRunPage )
  {
  //  Serial.println("------------------------------------------------");
  //  Serial.print("Temperature1 : "); Serial.println(fTemperature1);
  //  Serial.print("Temperature2 : "); Serial.println(fTemperature2);
  //  Serial.print("Temperature3 : "); Serial.println(fTemperature3);
  //  Serial.print("Temperature4 : "); Serial.println(fTemperature4);
  //  Serial.print("Temperature5 : "); Serial.println(fTemperature5);
  //  Serial.print("Temperature6 : "); Serial.println(fTemperature6);
  //  Serial.println("------------------------------------------------");
  }
 if(page==ComponentsTestingPage)
   {
    // Serial.println("CT Probe Temps");
    //Internal :: from Internal Probes :: Keep Updating loop
    Nextion.print("t1.txt=\"" + String(fTemperature1) + "\""); Nextion_object.NextionEndCommand();   
    Nextion.print("t2.txt=\"" + String(fTemperature2) + "\""); Nextion_object.NextionEndCommand();   
    Nextion.print("t3.txt=\"" + String(fTemperature3) + "\""); Nextion_object.NextionEndCommand();   
    Nextion.print("t4.txt=\"" + String(fTemperature4) + "\""); Nextion_object.NextionEndCommand();   
    Nextion.print("t5.txt=\"" + String(fTemperature5) + "\""); Nextion_object.NextionEndCommand();   
    Nextion.print("t6.txt=\"" + String(fTemperature6) + "\""); Nextion_object.NextionEndCommand();   
   }
}

void TempSensorClass:: FetchTemperatureReadingsafterCalib() //Call in HOME PAGE once :: Assigns value for calibration after fetching from eeprom
{
  //Read & Fetch From EERPOM :: CalibPos & signFlag
   Eeprom_object.EepromSet_CalibTempRead();
  //Assign Values :: (+-CalibPos)
     if(signFlag1==0){ CalibPos1 = CalibPos1; }          
    else  if(signFlag1==1) { CalibPos1 =-CalibPos1; }     
     if(signFlag2==0){ CalibPos2=CalibPos2; }
    else if(signFlag2==1){ CalibPos2=-CalibPos2; }
     if(signFlag3==0){ CalibPos3=CalibPos3; }
    else if(signFlag3==1){ CalibPos3=-CalibPos3; }
     if(signFlag4==0){ CalibPos4=CalibPos4; }
    else if(signFlag4==1){ CalibPos4=-CalibPos4; }
     if(signFlag5==0){ CalibPos5=CalibPos5; }
    else if(signFlag5==1){ CalibPos5=-CalibPos5; }
     if(signFlag6==0){ CalibPos6=CalibPos6; }
    else if(signFlag6==1){ CalibPos6=-CalibPos6; }
}

void Temp_Reading1()  //ADC TO DAC TO Temp
{
  // Serial.println("TEMP");
  static int sample1 = 0;
  sample1++;

  if (sample1 < 50 ) 
  {
    pt_value1 = analogRead(rtdPin1);     //Digital value
    V1out = ((pt_value1 * Vs) / 1023.0);  //Analog Voltage value
    TotalV1out += V1out;
    delay(1);
  }
  if (sample1 >= 50) 
  {
    AvgV1out = TotalV1out / 50;
    // Serial.print("Voltage : "); Serial.println(AvgVout);

    V1in = AvgV1out / 10;  //do not need gain accurately
    // Serial.print("Voltage : "); Serial.println(Vin);
    //Voltage to Resistance
    // Rx = (R2 * R3 + R3 * (R1 + R2) * Vin / Vs) / (R1 - (R1 + R2) * Vin / Vs);
    // Rx = (R3 * (((R1 + R2) * Vin) / Vs + R1)) / (R2 - ((R1 + R2) * Vin / Vs));  //my
    R1x = (R2 * R3 + R3 * (R1 + R2) * V1in / Vs) / (R1 - (R1 + R2) * V1in / Vs);  //manish
    // Serial.print("Resistance1 : "); Serial.println(Rx);

    //Resistane to Temperature
    Temperature1 = (((R1x / R0) - 1) / (alpha));  //-2.0;      //-14.26;
    // Serial.print("Temperature1 : "); Serial.println(Temperature1);

    //decode sign llogic & apply in equarion with condition +-
    fTemperature1 =  Temperature1 + (1 * CalibPos1 );
    
    sample1 = 0;
    TotalV1out = 0;
    AvgV1out = 0;
  }
}

void Temp_Reading2()  //ADC TO DAC TO Temp
{
  // Serial.println("TEMP");
  static int sample2 = 0;
  sample2++;

  if (sample2 < 50) 
  {
    pt_value2 = analogRead(rtdPin2);     //Digital value
    V2out = ((pt_value2 * Vs) / 1023.0);  //Analog Voltage value
    TotalV2out += V2out;
    delay(1);
  }
  if (sample2 >= 50) 
  {
    AvgV2out = TotalV2out / 50;
    // Serial.print("Voltage : "); Serial.println(AvgVout);

    V2in = AvgV2out / 10;  //do not need gain accurately
    // Serial.print("Voltage : "); Serial.println(Vin);
    //Voltage to Resistance
    // Rx = (R2 * R3 + R3 * (R1 + R2) * Vin / Vs) / (R1 - (R1 + R2) * Vin / Vs);
    // Rx = (R3 * (((R1 + R2) * Vin) / Vs + R1)) / (R2 - ((R1 + R2) * Vin / Vs));  //my
    R2x = (R2 * R3 + R3 * (R1 + R2) * V2in / Vs) / (R1 - (R1 + R2) * V2in / Vs);  //manish
    // Serial.print("Resistance1 : "); Serial.println(Rx);

    //Resistane to Temperature
    Temperature2 = (((R2x / R0) - 1) / (alpha));  //-2.0;      //-14.26;
    // Serial.print("Temperature1 : "); Serial.println(Temperature1);

    // fTemperature2 = Temperature2;
    fTemperature2 = Temperature2 + (1 * CalibPos2);


    sample2 = 0;
    TotalV2out = 0;
    AvgV2out = 0;
  }
}

void Temp_Reading3()  //ADC TO DAC TO Temp
{
  // Serial.println("TEMP");
  static int sample3 = 0;
  sample3++;

  if (sample3 < 50) 
  {
    pt_value3 = analogRead(rtdPin3);     //Digital value
    V3out = ((pt_value3 * Vs) / 1023.0);  //Analog Voltage value
    TotalV3out += V3out;
    delay(1);
  }
  if (sample3 >= 50) 
  {
    AvgV3out = TotalV3out / 50;
    // Serial.print("Voltage : "); Serial.println(AvgVout);

    V3in = AvgV3out / 10;  //do not need gain accurately
    // Serial.print("Voltage : "); Serial.println(Vin);
    //Voltage to Resistance
    // Rx = (R2 * R3 + R3 * (R1 + R2) * Vin / Vs) / (R1 - (R1 + R2) * Vin / Vs);
    // Rx = (R3 * (((R1 + R2) * Vin) / Vs + R1)) / (R2 - ((R1 + R2) * Vin / Vs));  //my
    R3x = (R2 * R3 + R3 * (R1 + R2) * V3in / Vs) / (R1 - (R1 + R2) * V3in / Vs);  //manish
    // Serial.print("Resistance1 : "); Serial.println(Rx);

    //Resistane to Temperature
    Temperature3 = (((R3x / R0) - 1) / (alpha));  //-2.0;      //-14.26;
    // Serial.print("Temperature1 : "); Serial.println(Temperature1);

    // fTemperature3 = Temperature3;
    fTemperature3 = Temperature3 + (1 * CalibPos3);

    sample3 = 0;
    TotalV3out = 0;
    AvgV3out = 0;
  }
}

void Temp_Reading4()  //ADC TO DAC TO Temp
{
  // Serial.println("TEMP");
  static int sample4 = 0;
  sample4++;

  if (sample4 < 50) 
  {
    pt_value4 = analogRead(rtdPin4);     //Digital value
    V4out = ((pt_value4 * Vs) / 1023.0);  //Analog Voltage value
    TotalV4out += V4out;
    delay(1);
  }
  if (sample4 >= 50) 
  {
    AvgV4out = TotalV4out / 50;
    // Serial.print("Voltage : "); Serial.println(AvgVout);

    V4in = AvgV4out / 10;  //do not need gain accurately
    // Serial.print("Voltage : "); Serial.println(Vin);
    //Voltage to Resistance
    // Rx = (R2 * R3 + R3 * (R1 + R2) * Vin / Vs) / (R1 - (R1 + R2) * Vin / Vs);
    // Rx = (R3 * (((R1 + R2) * Vin) / Vs + R1)) / (R2 - ((R1 + R2) * Vin / Vs));  //my
    R4x = (R2 * R3 + R3 * (R1 + R2) * V4in / Vs) / (R1 - (R1 + R2) * V4in / Vs);  //manish
    // Serial.print("Resistance1 : "); Serial.println(Rx);

    //Resistane to Temperature
    Temperature4 = (((R4x / R0) - 1) / (alpha));  //-2.0;      //-14.26;
    // Serial.print("Temperature1 : "); Serial.println(Temperature1);

    // fTemperature4 = Temperature4;
    fTemperature4 = Temperature4 + (1 * CalibPos4);


    sample4 = 0;
    TotalV4out = 0;
    AvgV4out = 0;
  }
}

void Temp_Reading5()  //ADC TO DAC TO Temp
{
  // Serial.println("TEMP");
  static int sample5 = 0;
  sample5++;

  if (sample5 < 50) 
  {
    pt_value5 = analogRead(rtdPin5);      //Digital value
    V5out = ((pt_value5 * Vs) / 1023.0);  //Analog Voltage value
    TotalV5out += V5out;
    delay(1);
  }
  if (sample5 >= 50) 
  {
    AvgV5out = TotalV5out / 50;
    // Serial.print("Voltage : "); Serial.println(AvgVout);

    V5in = AvgV5out / 10;  //do not need gain accurately
    // Serial.print("Voltage : "); Serial.println(Vin);
    //Voltage to Resistance
    // Rx = (R2 * R3 + R3 * (R1 + R2) * Vin / Vs) / (R1 - (R1 + R2) * Vin / Vs);
    // Rx = (R3 * (((R1 + R2) * Vin) / Vs + R1)) / (R2 - ((R1 + R2) * Vin / Vs));  //my
    R5x = (R2 * R3 + R3 * (R1 + R2) * V5in / Vs) / (R1 - (R1 + R2) * V5in / Vs);  //manish
    // Serial.print("Resistance1 : "); Serial.println(Rx);

    //Resistane to Temperature
    Temperature5 = (((R5x / R0) - 1) / (alpha));  //-2.0;      //-14.26;
    // Serial.print("Temperature1 : "); Serial.println(Temperature1);

    // fTemperature5 = Temperature5;
     fTemperature5 = Temperature5 + (1 * CalibPos5);

    sample5 = 0;
    TotalV5out = 0;
    AvgV5out = 0;
  }
}

void Temp_Reading6()  //ADC TO DAC TO Temp
{
  // Serial.println("TEMP");
  static int sample6 = 0;
  sample6++;

  if (sample6 < 50) 
  {
    pt_value6 = analogRead(rtdPin6);      //Digital value
    V6out = ((pt_value6 * Vs) / 1023.0);  //Analog Voltage value
    TotalV6out += V6out;
    delay(1);
  }
  if (sample6 >= 50) 
  {
    AvgV6out = TotalV6out / 50;
    // Serial.print("Voltage : "); Serial.println(AvgVout);

    V6in = AvgV6out / 10;  //do not need gain accurately
    // Serial.print("Voltage : "); Serial.println(Vin);
    //Voltage to Resistance
    // Rx = (R2 * R3 + R3 * (R1 + R2) * Vin / Vs) / (R1 - (R1 + R2) * Vin / Vs);
    // Rx = (R3 * (((R1 + R2) * Vin) / Vs + R1)) / (R2 - ((R1 + R2) * Vin / Vs));  //my
    R6x = (R2 * R3 + R3 * (R1 + R2) * V6in / Vs) / (R1 - (R1 + R2) * V6in / Vs);  //manish
    // Serial.print("Resistance1 : "); Serial.println(Rx);

    //Resistane to Temperature
    Temperature6 = (((R6x / R0) - 1) / (alpha));  //-2.0;      //-14.26;
    // Serial.print("Temperature1 : "); Serial.println(Temperature1);

    // fTemperature6 = Temperature6;
    fTemperature6 = Temperature6 + (1 * CalibPos6);


    sample6 = 0;
    TotalV6out = 0;
    AvgV6out = 0;
  }
}

TempSensorClass TempSensor_object = TempSensorClass();