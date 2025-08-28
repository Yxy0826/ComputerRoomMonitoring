#ifndef _TH_DATA_H
#define _TH_DATA_H
#include "system.h"
#include "SysTick.h"
//用户配置的功能参数
typedef struct THData
{
	u8 state;
	u8 tempMax;
	u8 humiMax;
	u16 smokeMax;
	u16 sunshineMax;
} THData;
#endif
