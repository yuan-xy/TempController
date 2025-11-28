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
#include "pwm.h"


int set_temp = 45;
int cur_temp = 0;



void Option_Byte_CFG(void)
{
    FLASH_Status status = FLASH_COMPLETE;

    status = FLASH_UserOptionByteConfig(OB_IWDG_SW,  OB_STDBY_NoRST, OB_RST_NoEN, OB_PowerON_Start_Mode_USER);

    if(status == FLASH_RDP)
    printf("MCU in read protected state, user option byte cannot be configured. \
            Need to use WCHISPTool or WCH-LinkUtility for configuration ");
    else{
        printf("0x1FFFF800-%08x\r\n", *(u32*)0x1FFFF800);
        printf("0x1FFFF804-%08x\r\n", *(u32*)0x1FFFF804);
        printf("0x1FFFF808-%08x\r\n", *(u32*)0x1FFFF808);
        printf("0x1FFFF80C-%08x\r\n", *(u32*)0x1FFFF80C);
    }
}


#include "ch32v00X_rcc.h"

/**
 * @brief 检查CH32V006的复位原因并通过串口打印
 * @note 需确保串口已初始化完成（如调用过USART_Printf_Init）
 */
void Check_Reset_Reason(void)
{
    uint32_t rst_status = RCC->RSTSCKR; // 读取复位状态寄存器

    printf("Reset Reason(s):%d\r\n", rst_status);

    // 检查各种复位标志位（参考RCC_GetFlagStatus实现及芯片手册）
    if (rst_status & (1 << 31)) {  // 31位：LPWRRSTF（低功耗复位标志）
        printf("Low-power reset\n");
    }
    if (rst_status & (1 << 30)) {  // 30位：WWDGRSTF（窗口看门狗复位标志）
        printf("Window watchdog reset\n");
    }
    if (rst_status & (1 << 29)) {  // 29位：IWDGRSTF（独立看门狗复位标志）
        printf("Independent watchdog reset\n");
    }
    if (rst_status & (1 << 28)) {  // 28位：SFTRSTF（软件复位标志）
        printf("Software reset\n");
    }
    if (rst_status & (1 << 27)) {  // 27位：PORRSTF（上电复位标志）
        printf("Power-on reset\n");
    }
    if (rst_status & (1 << 26)) {  // 26位：PINRSTF（外部引脚复位标志）
        printf("External pin reset\n");
    }

    // 清除复位标志（避免下次读取仍显示相同原因）
    RCC_ClearFlag();
}

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();
    Delay_Ms(10);
    OPA_Unlock();
    OPA_SystemReset_Cmd(0); // 禁用PD7的NRST复位功能，避免冲突。这个代码似乎无效，必须Option_Byte_CFG实现。
    // PD7与NRST复位功能冲突的问题折磨我好久，官方的示例就是有问题的。OPA低电压就直接导致重启。
    // OPA_SystemReset_Cmd并不能解决问题。
    // 最后是通过Option_Byte_CFG，禁止RST引脚，解决了问题。
    OPA1_Init();

#if (SDI_PRINT == SDI_PR_OPEN)
    SDI_Printf_Enable();
#else
    USART_Printf_Init(115200);
#endif
    Check_Reset_Reason();
    printf("SystemClk:%d\r\n", SystemCoreClock);
    printf( "ChipID:%08x\r\n", DBGMCU_GetCHIPID() );
    Option_Byte_CFG(); //禁止RST引脚，因为和OPA冲突。很奇怪的一点是，这行代码不能提前到Delay_Init后执行。

    EXTI0_INT_INIT();
    GPIO_Voltage_INIT();
    ADC_Function_Init();

    I2C_init();
    printf("I2C\r\n");
    if(OLED_I2C_CheckExists()){ //尝试支持屏幕热插拔，还是有点问题
        OLED_init();
        while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY) != RESET) ;
        OLED_contrast(100);
    }

    // TIM1_PWMOut_Init( 100, 48000-1, 50 );
    Output_INIT();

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
        if(OLED_I2C_CheckExists()){
            OLED_init();
            // OLED_display(1);
            OLED_update();
        }
        uint8_t ao1 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_3);
        uint8_t ao2 = GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_4);
        printf("ao1 ao2: %d, %d\n", ao1, ao2);
        printf("OUT: %d\n", Output_Status());

        for(int i=0; i<1000*500; i++){
            if(set_temp > cur_temp){
                Enable_Output();
            }else{
                Disable_Output();
            }
            Delay_Us(1);
        }
    }
}



