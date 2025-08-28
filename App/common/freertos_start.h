#ifndef _H_RTOS
#define _H_RTOS
#include "stm32f10x.h"
#include "system.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdio.h"
#include "heart_task.h"
#include "gather_task.h"
#include "excute_task.h"
#include "bluetooth_task.h"
#include "queue.h"
#include "common_handler.h"
#include "config_task.h"



void freertosStart();


#endif
