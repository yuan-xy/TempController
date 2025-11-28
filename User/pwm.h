#include "debug.h"

void TIM1_PWMOut_Init(u16 arr, u16 psc, u16 ccp);

void Output_INIT(void); 
void Toggle_Output(void); //不通过PWM，直接控制GPIO的高低电平
void Enable_Output(void);
void Disable_Output(void);
bool Output_Status(void);