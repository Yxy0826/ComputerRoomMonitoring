#ifndef _H_BLUETOOTH
#define _H_BLUETOOTH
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
#include "usart3.h"
#include "ledplus.h"
#include "string.h"
#include "JsonParseUtils.h"
#include "queue.h"
#include "common_handler.h"


//初始化心跳任务
void init_bluetooth_task();

//创建心跳任务
void create_bluetooth_task();


#endif