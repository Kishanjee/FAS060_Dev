#ifndef FLOWSWITCH_H
#define FLOWSWITCH_H

class FlowSwitchClass
{
  public :
  FlowSwitchClass();  
  void Flowswitch_setup();
  void FlowSwitchTicker_Update();
  // void check_waterFlowLoop();
  // void check_waterFlow();  
  // void FS_Initialisation();
  // void FS_ProcessRun();
 
};


extern FlowSwitchClass Flowswitch_object;
#endif