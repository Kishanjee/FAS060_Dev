#ifndef BUZZER_H
#define BUZZER_H

class BuzzerClass
{
  public :
  BuzzerClass();  
  void Buzzer_setup();
  void Buzzer_beep(unsigned int);   //delay
  // void Buzzer_TickBeep();
  void Buzzer_TickBeep(unsigned int, unsigned int, uint8_t);
  void BuzzerTicker_Update();
  void BuzzerCT();
  void BuzzerCT_Update();  // Continuous update for component testing
};


extern BuzzerClass Buzzer_object;
#endif