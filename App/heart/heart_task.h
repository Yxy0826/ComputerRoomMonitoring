#ifndef _H_HEART
#define _H_HEART
#include "stm32f10x.h"
#include "system.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"
#include "ledplus.h"
#include "stdio.h"


//初始化心跳任务
void init_heart_task();

//创建心跳任务
void create_heart_task();


#endif