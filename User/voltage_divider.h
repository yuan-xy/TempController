#include "debug.h"

void GPIO_Voltage_INIT(void);

void Toggle_AO1(void);
void Toggle_AO2(void);

double voltage_to_resistance(u16 vol);

int resistance_to_temperature(float resistance);