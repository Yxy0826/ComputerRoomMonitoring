#ifndef _H_JSON
#define _H_JSON
#include "stm32f10x.h"
#include "stdio.h"
#include "cJSON.h"
#include "THdata.h"
#define MSG_TYPE_CONFIG 1
#define MSG_TYPE_CONFIG_NETWORK 2

int parseMsgType(const char *data);

int parseMsgData(THData* thData,const char *data);

#endif
