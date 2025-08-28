#include "freertos_start.h"

TaskHandle_t startHandler;
TaskHandle_t task1;
TaskHandle_t task2;
TaskHandle_t task3;

extern QueueHandle_t configMsgQueue;
 

// 任务的注意事项：一般以死循环的形式体现  不能有返回值 也不可以自己执行代码完就结束
void start_task(void* param){
    //进入代码临界区   --只要没有退出代码临界区  其他的任务是不能打断当前的执行的代码逻辑
    taskENTER_CRITICAL();
    
    configMsgQueue=xQueueCreate(5,sizeof(char*));

    //初始化心跳任务
    init_heart_task();
    init_gather_task();
    init_excute_task();
    init_bluetooth_task();
    init_config_task();

    //创建心跳任务
    create_heart_task();
    create_gather_task();
    create_excute_task();
    create_bluetooth_task();
    create_config_task();



    //删除自己
    vTaskDelete(NULL);

    //退出代码临界区
    taskEXIT_CRITICAL();
}

void freertosStart(){
    //创建一个任务  这个任务的目的就是去创建其他的任务
    //创建任务
    BaseType_t res= xTaskCreate(start_task,
                "start_task",
                128,
                NULL,
                2,
                &startHandler);

    if(res==pdPASS){
        printf("start_task create success! \r\n");
    }else{
        printf("start_task create error! \r\n");
    }
    //开启任务调度器
    vTaskStartScheduler();

}
