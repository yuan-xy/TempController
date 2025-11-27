/*
 *@Note
 *External interrupt line routine:
 *EXTI_Line0(PD0)
 *PD0 sets the pull-up input, and the falling edge triggers the interrupt.
 *
 */

#include "debug.h"
#include "oled.h"
#include "opa.h"
#include "encoder.h"


int set_temp = 80;
int cur_temp = 0;

double voltage_to_resistance(u16 vol){
    double voltage = vol * 3.3/4096;
    int up_resistor = (0+10+1)*1000;
    return up_resistor*voltage/(3.3-voltage);
}


#include <math.h>
int resistance_to_temperature(float rt)
{
    double R0 = 10000.0; // 参考电阻值（10kΩ）
    double B = 3950.0;    // Beta值
    double T0 = 298.15;   // 参考温度（25°C，单位为开尔文）

    // 计算温度
    double lnRt = log(rt);
    double lnR0 = log(R0);
    double T = 1.0 / ((lnRt - lnR0) / B + 1.0 / T0);
    // 将开尔文温度转换为摄氏温度
    T -= 273.15;
    return (int)T;
}

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();
#if (SDI_PRINT == SDI_PR_OPEN)
    SDI_Printf_Enable();
#else
    USART_Printf_Init(115200);
#endif
    printf("SystemClk:%d\r\n", SystemCoreClock);
    printf( "ChipID:%08x\r\n", DBGMCU_GetCHIPID() );
    printf("006 EXTI0 Test\r\n");

    EXTI0_INT_INIT();
    
    OPA_Unlock();
    OPA1_Init();
    ADC_Function_Init();

    OLED_init();
    while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY) != RESET) ;
    OLED_contrast(100);

    while(1)
    {
        u16 ADC_val = Get_ADC_Val( ADC_Channel_7 );
        double res = voltage_to_resistance(ADC_val);
        cur_temp = resistance_to_temperature(res);
        printf("ADC_val, res, cur_temp: %d, %f, %d\n", ADC_val, res, cur_temp);
        // if(cur_temp < 0) cur_temp = -cur_temp;
        if(encoder_flag == 1) set_temp -= 10;
        if(encoder_flag == -1) set_temp += 10;
        encoder_flag = 0;
        OLED_update();
        Delay_Ms(500);
    }
}



