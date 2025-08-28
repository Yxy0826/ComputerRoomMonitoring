#ifndef _H_EXECUTE
#define _H_EXECUTE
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
#include "THdata.h"
#include "ledplus.h"
#include "iic.h"
#include "oled.h"
#include "beep.h"
#include "configLogic.h"


//初始化心跳任务
void init_excute_task();

//创建心跳任务
void create_excute_task();

void setThData(THData Tempdata);




#endif