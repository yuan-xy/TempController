一个基于Ch32V006芯片的恒温加热台。采用PTC发热板，负温度系数NTC热敏电阻。

硬件电路参考了这个项目：https://oshwhub.com/dhx233/pcb-heng-wen-jia-re-tai

热电阻的参数定义在voltage_divider.h中定义：
```
    #define R0    50000.0    // 热电阻在25°C时的参考电阻值（50kΩ）
    #define BETA   3950.0    // 热电阻Beta值
    #define T0     298.15   // 参考温度（25°C，单位为开尔文）
```
