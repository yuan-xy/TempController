#include "encoder.h"
// #include "voltage_divider.h"
#include "pwd.h"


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


int encoder_flag = 0;


void EXTI7_0_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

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
            if(GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_2)) encoder_flag=1;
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
            if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1)) encoder_flag=-1;
        }
    }
    if(EXTI_GetITStatus(EXTI_Line5) != RESET)
    {
        printf("Key pressed.\r\n");
        Toggle_Output();
        EXTI_ClearITPendingBit(EXTI_Line5);  // 清除中断标志
    }
}
