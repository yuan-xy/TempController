#include "debug.h"

void GPIO_Voltage_INIT(void);

void Toggle_AO1(void);
void Toggle_AO2(void);

double voltage_to_resistance(u16 vol);

int resistance_to_temperature(float resistance);

#define R0    50000.0    // 热电阻在25°C时的参考电阻值（50kΩ）
#define BETA   3950.0    // 热电阻Beta值
#define T0     298.15   // 参考温度（25°C，单位为开尔文）

#define DIV_R3 10000  // 10kΩ分压电阻
#define DIV_R2 1000  // 1kΩ分压电阻
#define DIV_R1 100  // 100Ω分压电阻

