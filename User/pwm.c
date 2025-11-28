#include "pwm.h"
#include <stdbool.h>

/* PWM Output Mode Definition */
#define PWM_MODE1   0
#define PWM_MODE2   1

/* PWM Output Mode Selection */
//#define PWM_MODE PWM_MODE1
#define PWM_MODE PWM_MODE2

/*********************************************************************
 * @fn      TIM1_OutCompare_Init
 *
 * @brief   Initializes TIM1 output compare.
 *
 * @param   arr - the period value.
 *          psc - the prescaler value.
 *          ccp - the pulse value.
 *
 * @return  none
 */
void TIM1_PWMOut_Init(u16 arr, u16 psc, u16 ccp)
{
    GPIO_InitTypeDef GPIO_InitStructure={0};
    TIM_OCInitTypeDef TIM_OCInitStructure={0};
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure={0};

    RCC_PB2PeriphClockCmd( RCC_PB2Periph_GPIOC | RCC_PB2Periph_TIM1, ENABLE );

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_Init( GPIOC, &GPIO_InitStructure );

    TIM_TimeBaseInitStructure.TIM_Period = arr;
    TIM_TimeBaseInitStructure.TIM_Prescaler = psc;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit( TIM1, &TIM_TimeBaseInitStructure);

#if (PWM_MODE == PWM_MODE1)
  TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;

#elif (PWM_MODE == PWM_MODE2)
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;

#endif

    // 5. 核心修改：配置互补输出（TIM1_CH1N）
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Disable;  // 禁用原CH1（PD2）输出（可选，按需决定）
    TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable; // 使能互补通道CH1N（PC0）输出
    TIM_OCInitStructure.TIM_Pulse = ccp;                            // 占空比控制值（与原函数一致）
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;       // 原CH1极性（禁用后无影响，可默认）
    TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;     // 互补通道CH1N极性：高电平有效
    TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;    // 空闲状态（默认，可选）
    TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCNIdleState_Reset;  // 互补通道空闲状态（默认，可选）

    // TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    // TIM_OCInitStructure.TIM_Pulse = ccp;
    // TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OC1Init( TIM1, &TIM_OCInitStructure );

    TIM_CtrlPWMOutputs(TIM1, ENABLE );
    TIM_OC1PreloadConfig( TIM1, TIM_OCPreload_Disable );
    TIM_ARRPreloadConfig( TIM1, ENABLE );
    TIM_Cmd( TIM1, ENABLE );
}


void Output_INIT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_WriteBit(GPIOC, GPIO_Pin_0, Bit_RESET); //默认关闭
    return;
}


void Toggle_Output(void){
    uint8_t ao1 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_0);
    bool state = !ao1;
    GPIO_WriteBit(GPIOC, GPIO_Pin_0, state);
    printf("Out: %d\n", state);
}

void Enable_Output(void){
    GPIO_WriteBit(GPIOC, GPIO_Pin_0, Bit_SET);
    // printf("ENABLE Out: %d\n", Bit_SET);
}

void Disable_Output(void){
    GPIO_WriteBit(GPIOC, GPIO_Pin_0, Bit_RESET);
    // printf("Disable Out: %d\n", Bit_SET);
}

bool Output_Status(void){
    return GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_0) != 0;
}


