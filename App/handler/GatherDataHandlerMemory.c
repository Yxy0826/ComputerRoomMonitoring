#include "GatherDataHandlerMemory.h"
#include "stdio.h"
#include "heart_task.h"

int times=0;
extern int heartState;
GatherDataTarget dataTarget;

u8 clearData(const GatherData* data){
    if(data->temp>165){
        times++;
        if(times>10){//10次都错误就传感器坏了
            heartState=0;
            return 0;
        }
        return 1;
    }else{
        times=0;
        heartState=1;
        return 0;
    }
}

void processData(const GatherData* data){
    //温度
    dataTarget.temp=data->temp;
    dataTarget.humi=data->humi;
    dataTarget.smoke=(data->smoke/40)>100?100:(data->smoke/40);
    dataTarget.sunshine=(100-data->sunshine/40)>100?100:(100-data->sunshine/40);
    dataTarget.raidrop=data->raidrop;
}

void dataHandle(GatherData* data){
    //非空判断
    if(data==NULL){
        printf("dataHandle:data is NULL\r\n");
        return;
    }

    //数据处理
    u8 state=clearData(data);
    if(state)return;

    //心跳是否正常
    if(!heartState)return;

    //数据处理
    processData(data);

    //后续对处理完的数据进行远程传输，调用HTTP相关代码
}
