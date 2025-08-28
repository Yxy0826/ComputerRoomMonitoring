#include "config_task.h"

TaskHandle_t configHandler;


extern QueueHandle_t configMsgQueue;

void distributeMsg(char* msg);

void init_config_task(){
    AT24CXX_Init();

}


// 任务的注意事项：一般以死循环的形式体现  不能有返回值 也不可以自己执行代码完就结束
void config_task(void* param){
    while (1)
    {
        char* buf;
       //1.从消息队列中获取数据
       if(xQueueReceive(configMsgQueue,&buf,portMAX_DELAY)==pdTRUE){
            printf("config_task recv msg :%s \r\n",buf);
            
            //3.分发数据
            distributeMsg(buf);
            }
    }
    
}

void create_config_task(){
    //创建一个任务  这个任务的目的就是去创建其他的任务
    //创建任务
    BaseType_t res= xTaskCreate(config_task,
                "config_task",
                128,
                NULL,
                2,
                &configHandler);

    if(res==pdPASS){
        printf("config_task create success! \r\n");
    }else{
        printf("config_task create error! \r\n");
    }


}

void distributeMsg(char* msg){
    int type=parseMsgType(msg);//2.解析数据
    switch (type)
    {
        case MSG_TYPE_CONFIG:
            configThLogic(msg);
            break;
        case MSG_TYPE_CONFIG_NETWORK:
            configNetworkLogic(msg);
            break;
        default:
            break;
    }
}
