#include "pid.h"
#include "opa.h"
#include "voltage_divider.h"

int set_temp = 55;
int cur_temp = 0;


// PID参数定义
#define PID_KP         5.0f    // 比例系数
#define PID_KI         0.1f    // 积分系数
#define PID_KD         0.5f    // 微分系数
#define set_temp    50.0f   // 目标温度（可根据需求修改）
#define SAMPLE_TIME_US 100       // 采样时间（100微秒）

// 静态变量存储PID状态（保持历史数据）
static float last_error = 0.0f;    // 上一次误差
static float integral = 0.0f;      // 积分项累积
static float integral_limit = 100.0f;  // 积分限幅（防止饱和）


/**
 * @brief  PID控制算法
 * @return 加热丝开启时间比例（0-100）
 */
uint8_t PID(void) {
    float error = set_temp - cur_temp;
    
    // 3. 计算比例项
    float proportional = PID_KP * error;
    
    // 4. 计算积分项（带限幅防止饱和）
    integral += PID_KI * error * SAMPLE_TIME_US;
    if (integral > integral_limit) {
        integral = integral_limit;
    } else if (integral < -integral_limit) {
        integral = -integral_limit;
    }
    
    // 5. 计算微分项（抑制超调）
    float derivative = PID_KD * (error - last_error) / SAMPLE_TIME_US;
    
    // 6. 计算总输出
    float output = proportional + integral + derivative;

    uint8_t ret = (uint8_t)(output + 0.5f);
    
    // 7. 输出限幅（0-100）
    if(ret > SAMPLE_TIME_US) ret = SAMPLE_TIME_US;
    if(ret < 0) ret = 0;

    // 8. 保存当前误差用于下次微分计算
    last_error = error;
    
    // 9. 转换为整数占空比返回
    return ret;
}

void simple_control(void){
    for(int i=0; i<1000*500; i++){
        if(i%SAMPLE_TIME_US == 0) measure_cur_temp(false);
        if(set_temp > cur_temp){
            Enable_Output();
        }else{
            Disable_Output();
        }
        Delay_Us(1);
    }
}

void pid_control(void){
    for(int i=0; i<10*500; i++){  //函数总执行时间500毫秒，每次循环执行100微秒
        measure_cur_temp(false);
        uint8_t percent = PID();
        if(percent > 0){
            Enable_Output();
            Delay_Us(percent);
            if(percent < SAMPLE_TIME_US){
                Disable_Output();
                Delay_Us(SAMPLE_TIME_US - percent);
            }
        }else{
            Disable_Output();
            Delay_Us(SAMPLE_TIME_US);
        }
    }
}

void measure_cur_temp(bool verbose){
    u16 ADC_val = Get_ADC_Val( ADC_Channel_7 );
    double res = voltage_to_resistance(ADC_val);
    cur_temp = resistance_to_temperature(res);
    if(verbose) printf("ADC, resistance, cur_temp: %d, %d, %d\n", ADC_val, (int)res, cur_temp);
    if(cur_temp < 0) printf("Warning: cur_temp is negtive %d\n", cur_temp);
}