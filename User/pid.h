#include "debug.h"

extern int set_temp;
extern int cur_temp;

void simple_control(void);

void pid_control(void);

void measure_cur_temp(bool verbose);