#include "heart_task.h"

TaskHandle_t heartHandler;

int heartState=1;

//心跳任务实现提示灯每500ms闪烁一次。
void init_heart_task(){
    ledInit();
}


// 任务的注意事项：一般以死循环的形式体现  不能有返回值 也不可以自己执行代码完就结束
void heart_task(void* param){
    //让LED0闪烁
    while(1){
        if (heartState)
        {
            LED0=!LED0;
        }else{
            LED0=0;
        }
        
        vTaskDelay(1000);
    }
}

void create_heart_task(){
    //创建一个任务  这个任务的目的就是去创建其他的任务
    //创建任务
    BaseType_t res= xTaskCreate(heart_task,
                "heart_task",
                128,
                NULL,
                2,
                &heartHandler);

    if(res==pdPASS){
        printf("heart_task create success! \r\n");
    }else{
        printf("heart_task create error! \r\n");
    }


}
