#include "voltage_divider.h"
#include <stdbool.h>

void GPIO_Voltage_INIT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_WriteBit(GPIOC, GPIO_Pin_3, Bit_SET);
    GPIO_WriteBit(GPIOC, GPIO_Pin_4, Bit_SET);
}

void Toggle_AO1(void){
    uint8_t ao1 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_3);
    bool state = !ao1;
    GPIO_WriteBit(GPIOC, GPIO_Pin_3, state);
}

void Toggle_AO2(void){
    uint8_t ao2 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_4);
    bool state = !ao2;
    GPIO_WriteBit(GPIOC, GPIO_Pin_4, state);
}

int up_resistor(u16 vol){
    int ret = 0;
    uint8_t ao1 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_3);
    uint8_t ao2 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_4);
    if(ao1) ret += 10000;
    if(ao2) ret += 1000;
    ret += 100;
    if(vol < 1600){ //自动切换分压电阻
        if(ao1){
            GPIO_WriteBit(GPIOC, GPIO_Pin_3, Bit_RESET);
        }else if(ao2){
            GPIO_WriteBit(GPIOC, GPIO_Pin_4, Bit_RESET);
        }
    }
    return ret;
}

double voltage_to_resistance(u16 vol){
    double voltage = vol * 3.3/4096;
    double ret = up_resistor(vol)*voltage/(3.3-voltage);
    return ret;
}


#include <math.h>
int resistance_to_temperature(float resistance)
{
    double R0 = 10000.0; // 参考电阻值（10kΩ）
    double B = 3950.0;    // Beta值
    double T0 = 298.15;   // 参考温度（25°C，单位为开尔文）

    // 计算温度
    double lnRt = log(resistance);
    double lnR0 = log(R0);
    double T = 1.0 / ((lnRt - lnR0) / B + 1.0 / T0);
    // 将开尔文温度转换为摄氏温度
    T -= 273.15;
    return (int)T;
}


