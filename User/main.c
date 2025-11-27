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
#include "voltage_divider.h"


int set_temp = 80;
int cur_temp = 0;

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
    GPIO_Voltage_INIT();
    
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
        printf("ADC_val, res, cur_temp: %d, %d, %d\n", ADC_val, (int)res, cur_temp);
        if(cur_temp < 0) printf("Warning: cur_temp is negtive %d\n", cur_temp);
        if(encoder_flag == 1) set_temp -= 10;
        if(encoder_flag == -1) set_temp += 10;
        encoder_flag = 0;
        OLED_display(1);
        OLED_update();
        Delay_Ms(500);
        uint8_t ao1 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_3);
        uint8_t ao2 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_4);
        printf("ao1 ao2: %d, %d\n", ao1, ao2);
    }
}



