#include "JsonParseUtils.h"

int parseMsgType(const char *data){
    cJSON* json = cJSON_Parse(data);
    if(!json){
        printf("Error before: [%s]\n",cJSON_GetErrorPtr());
        return -1;
    }else{
        int type = cJSON_GetObjectItem(json, "msgType")->valueint;
        cJSON_Delete(json);
        return type;
    }
 }

int parseMsgData(THData* thData,const char *dataMsg){
    cJSON* json = cJSON_Parse(dataMsg);
    cJSON* data;
    if(!json){
        printf("Error before: [%s]\n",cJSON_GetErrorPtr());
        return -1;
    }else{
        data = cJSON_GetObjectItem(json, "content");
        thData->state = cJSON_GetObjectItem(data, "state")->valueint;
        thData->tempMax = cJSON_GetObjectItem(data, "temp")->valueint;
        thData->humiMax = cJSON_GetObjectItem(data, "humi")->valueint;
        thData->smokeMax = cJSON_GetObjectItem(data, "somke")->valueint;
        thData->sunshineMax = cJSON_GetObjectItem(data, "suns")->valueint;
        cJSON_Delete(data);
        cJSON_Delete(json);
        return 0;
    }
}
