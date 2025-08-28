#ifndef _H_GATHER
#define _H_GATHER
#include "stm32f10x.h"
#include "system.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdio.h"
#include "THdata.h"
#include "common_handler.h"
#include "JsonParseUtils.h"
#include "configLogic.h"
#include "24cxx.h"


//初始化心跳任务
void init_config_task();

//创建心跳任务
void create_config_task();


#endif
