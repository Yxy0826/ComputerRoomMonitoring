#ifndef _H_EXTI
#define _H_EXTI
#include "stm32f10x.h"
#include "system.h"
#define USART1_REC_LEN		200 
extern u16 USART1_RX_STA;  
extern u8 USART1_RX_BUF[USART1_REC_LEN]; //存放数据用的


//中断初始化
void USART1_Init(u32 bound);


#endif