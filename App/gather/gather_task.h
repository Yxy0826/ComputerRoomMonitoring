#ifndef _H_GATHER
#define _H_GATHER
#include "stm32f10x.h"
#include "system.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"
#include "dht11.h"
#include "stdio.h"
#include "adc.h"
#include "rain.h"
#include "GatherDataHandlerMemory.h"


//初始化心跳任务
void init_gather_task();

//创建心跳任务
void create_gather_task();


#endif