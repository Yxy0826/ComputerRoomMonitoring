#ifndef _H_SYSTICK
#define _H_SYSTICK
#include "stm32f10x.h"
#include "misc.h"

//初始化延迟函数
void SysTick_Init();

//延迟多少微秒
void delay_us(u32 us_num);

//延迟多少毫秒
void delay_ms(u32 ms_num);

#endif
