#ifndef _H_LOGIC
#define _H_LOGIC
#include "stm32f10x.h"
#include "system.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdio.h"
#include "THdata.h"
#include "common_handler.h"
#include "JsonParseUtils.h"
#include "excute_task.h"
#include "24cxx.h"

//配置逻辑处理
void configThLogic(char* msg);
//配置网络逻辑处理
void configNetworkLogic(char* msg);

int loadThData(THData* data);


#endif