#ifndef _H_GATHER_DATA_HANDLER_M
#define _H_GATHER_DATA_HANDLER_M
#include "FreeRTOS.h"

//原始数据
typedef struct GatherData{
	
	u8 temp;
	u8 humi;
	u16 smoke;
	u16 sunshine;
	u8 raidrop;
	
} GatherData;


//其实和上面一样,但是以后有可能不一样. 所以分别定义
typedef struct GatherTargetData{
	u8 temp;
	u8 humi;
	u16 smoke;
	u16 sunshine;
	u8 raidrop;
} GatherDataTarget;


void dataHandle(GatherData* data);

#endif
