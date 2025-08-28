#include "bluetooth_task.h"

TaskHandle_t bluetoothHandler;

extern QueueHandle_t configMsgQueue;

int checkMsgType(int type);

//蓝牙任务
void init_bluetooth_task(){
    //初始化usart3
    usart3_init(9600);
}


// 任务的注意事项：一般以死循环的形式体现  不能有返回值 也不可以自己执行代码完就结束
void bluetooth_task(void* param){
    char buf[200];
    int timers=0;
    while (1)
    {
        /*
        //从usart3的接收数据--控制led灯
        memset(buf,0,sizeof(buf));//清空buf
        printf("usart3 cecv data start \r\n");
        int index = 0;
        while (1)
        {
            while (USART_GetFlagStatus(USART3, USART_FLAG_RXNE) != RESET);//检查指定的USART标志是否设置
            char res = USART_ReceiveData(USART3); //读取接收到的数据
            if(res=='\0') continue;
            if(res=='\n') {
                buf[index] = '\0';
                break;
            }else{
                printf("usart3 receive data: %c \r\n",res);
                buf[index] = res;
            }
            index++;
        }
        printf("usart3 cecv data :%s \r\n",buf);
        */
        if(timers<1){
            timers++;
        
        //获取到的数据
        char *data="{\"msgType\":1,\"content\":{\"state\":15,\"temp\":20,\"humi\":30,\"somke\":60,\"suns\":80}}";
        //解析数据
        int msgType=parseMsgType(data);
        printf("msgType=%d \r\n",msgType);
        if(checkMsgType(msgType)){
            //通过消息队列传递data数据
           if(xQueueSend(configMsgQueue,&data,portMAX_DELAY)==pdTRUE){
                printf("send msg success! \r\n");
           }
        }else{//发送的消息错误
            printf("send msg error! \r\n");
        }

        vTaskDelay(1000);
        }
    }
}

int checkMsgType(int type){
    return (type==MSG_TYPE_CONFIG||type==MSG_TYPE_CONFIG_NETWORK)?1:0;
}

void create_bluetooth_task(){
    //创建一个任务  这个任务的目的就是去创建其他的任务
    //创建任务
    BaseType_t res= xTaskCreate(bluetooth_task,
                "bluetooth_task",
                128,
                NULL,
                2,
                &bluetoothHandler);

    if(res==pdPASS){
        printf("bluetooth_task create success! \r\n");
    }else{
        printf("bluetooth_task create error! \r\n");
    }


}
