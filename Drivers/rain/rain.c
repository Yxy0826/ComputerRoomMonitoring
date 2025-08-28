#include "rain.h"
#include "SysTick.h"


void rain_init(void){
	GPIO_InitTypeDef GPIO_InitStructure;	

	RCC_APB2PeriphClockCmd(DATA_PORT_RCC,ENABLE);   

	GPIO_InitStructure.GPIO_Pin=DATA_PIN;		
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPD;	
	GPIO_Init(DATA_PORT,&GPIO_InitStructure); 
}



