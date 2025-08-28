#include "stm32f10x.h"
#include "system.h"
#include "systick.h"
#include "myusart.h"
#include "freertos_start.h"
#include "stdio.h"

int main(void)
{
	SysTick_Init();
	//外设初始化
	USART1_Init(115200);
	freertosStart();
	
	
	while (1)
	{
		
	}
	

 
}

int fputc(int ch,FILE *p)  //函数默认的，在使用 printf 函数时自动调用
{
	USART_SendData(USART1,(u8)ch);	
	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE)==RESET);
	return ch;
}

