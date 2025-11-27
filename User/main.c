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

/* Global define */

/* Global Variable */

/*********************************************************************
 * @fn      EXTI0_INT_INIT
 *
 * @brief   Initializes EXTI0 collection.
 *
 * @return  none
 */
void EXTI0_INT_INIT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    EXTI_InitTypeDef EXTI_InitStructure = {0};
    NVIC_InitTypeDef NVIC_InitStructure = {0};

    RCC_PB2PeriphClockCmd(RCC_PB2Periph_AFIO | RCC_PB2Periph_GPIOD | RCC_PB2Periph_GPIOC| RCC_PB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStructure);


    // 新增：配置PD2：上拉输入（与PD0保持一致）
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;      // 目标引脚改为PD2
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;  // 上拉输入，默认高电平
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;      // 目标引脚改为PC5
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  // 上拉输入，默认高电平
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* GPIOD ----> EXTI_Line0 */
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);
    // 新增：映射PD2到EXTI_Line2
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOD, GPIO_PinSource2);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource5);

    EXTI_InitStructure.EXTI_Line = EXTI_Line1 | EXTI_Line2 | EXTI_Line5;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = EXTI7_0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

int flag = 0;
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
        if(flag == 1) set_temp -= 10;
        if(flag == -1) set_temp += 10;
        flag = 0;
        OLED_update();
        Delay_Ms(500);
    }
}


void EXTI7_0_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

/*********************************************************************
 * @fn      EXTI0_IRQHandler
 *
 * @brief   This function handles EXTI0 Handler.
 *
 * @return  none
 */
void EXTI7_0_IRQHandler(void)
{
    // 检查PD0（EXTI_Line0）的中断标志
    if(EXTI_GetITStatus(EXTI_Line1) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line1);  // 清除中断标志
        Delay_Ms(1);
        if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1)) return; //高电平代表是抖动
        uint8_t pd2_level = GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_2);
        // printf("EXTI Line0 (PD0) triggered! PD2 Level: %d\r\n", pd2_level);
        if(pd2_level){
            Delay_Us(100);
            if(GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_2)) flag=1;
        }
        return;
    }

    // 检查PD2（EXTI_Line2）的中断标志
    if(EXTI_GetITStatus(EXTI_Line2) != RESET)
    {
        EXTI_ClearITPendingBit(EXTI_Line2);  // 清除中断标志
        if(GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_2)) return; //高电平代表是抖动
        uint8_t pa1_level = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1);
        // printf("EXTI Line2 (PD2) triggered! PD0 Level: %d\r\n", pd0_level);
        if(pa1_level){
            Delay_Us(100);
            if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1)) flag=-1;
        }
    }
    if(EXTI_GetITStatus(EXTI_Line5) != RESET)
    {
        printf("Key pressed.\r\n");
        EXTI_ClearITPendingBit(EXTI_Line5);  // 清除中断标志
    }
}


