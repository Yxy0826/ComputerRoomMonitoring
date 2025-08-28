#include "gather_task.h"

TaskHandle_t gatherHandler;



//心跳任务实现提示灯每500ms闪烁一次。
void init_gather_task(){

    DHT11_Init();
    ADCx_Init();
    rain_init();

}


// 任务的注意事项：一般以死循环的形式体现  不能有返回值 也不可以自己执行代码完就结束
void gather_task(void* param){
    u16 adcValue;
    u16 Value;
    while (1)
    {
        GatherData gatherData;


        //进行温湿度数据采集
        //u8 temp,hui;
        DHT11_Read_Data(&gatherData.temp,&gatherData.humi);
        //printf("temp=%dC  humi=%d%%\r\n",temp,hui);

        //烟雾传感器
        // adcValue=Get_ADC_Value(ADC_Channel_9,1);
        // adcValue=adcValue/40;
        // if (adcValue>100)adcValue=100;
        //printf("检测到adcValue=%d\r\n",adcValue);
        gatherData.smoke=Get_ADC_Value(ADC_Channel_9,1);
        
        //雨滴传感器
       // printf("检测到雨滴=%d\r\n",RAIN_DATA_READ);
        gatherData.raidrop=RAIN_DATA_READ;
        
        //光敏传感器
        // Value=Get_ADC_Value(ADC_Channel_8,1);
        // Value=100-Value/40;
        // if (Value>100)Value=100;
        // printf("检测到光照强度=%d\r\n",Value);
        gatherData.sunshine=Get_ADC_Value(ADC_Channel_8,1);

        //数据处理
        dataHandle(&gatherData);

        vTaskDelay(2000);
    }
    
}

void create_gather_task(){
    //创建一个任务  这个任务的目的就是去创建其他的任务
    //创建任务
    BaseType_t res= xTaskCreate(gather_task,
                "gather_task",
                128,
                NULL,
                2,
                &gatherHandler);

    if(res==pdPASS){
        printf("gather_task create success! \r\n");
    }else{
        printf("gather_task create error! \r\n");
    }


}
