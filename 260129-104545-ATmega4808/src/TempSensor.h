#ifndef TEMPSENSOR_H
#define TEMPSENSOR_H

class TempSensorClass
{
  public:
  TempSensorClass();  
  void TempSensor_setup();
  void TempSensor_TickerUpdate();
  void TempSensorStartStop();
  void FetchTemperatureReadingsafterCalib();
 
 
};

extern TempSensorClass TempSensor_object;
#endif
