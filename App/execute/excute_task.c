#include "excute_task.h"

TaskHandle_t excuteHandler;
//把处理后的数据取使用
extern GatherDataTarget dataTarget;

THData thData;


//功能控制函数
void alarmContrl();//报警
void showContrl();//显示
void airConditioningContrl();//空调
void curtainContrl();//窗帘



void init_excute_task(){
    //当重新开机的时候，从EEPROM中读取用户配置的数据
    if(thData.state==0){
    }
    //初始化外设 显示屏-IIC 蜂鸣器 LED
    ledInit();
    IIC_Init();
    OLED_Init();
    BEEP_Init();
}


// 执行模块进行采集数据然后进行对应功能控制
void excute_task(void* param){
    int timers=0;//次数
    int flag=0;
    while (1)
    {
        if(!flag){
            if(thData.state==0){
                if(timers>10){  
                thData.tempMax=30;
                thData.humiMax=70;
                thData.smokeMax=50;
                thData.sunshineMax=50;
                flag=1;
                }
            }
            timers++;
            if(!loadThData(&thData)) {
                continue;
            }else{
                flag=1;
            }
        }

        //根据用户配置的参数进行对应的功能控制
        if(thData.state&0x01){//显示
            showContrl();
        }
        if(thData.state&0x02){//报警
            alarmContrl();
        }
        if(thData.state&0x04){//空调
            airConditioningContrl();
        }
        if(thData.state&0x08){//窗帘
            curtainContrl();
        }

      vTaskDelay(2000);
    }
    
}

void create_excute_task(){
    //创建一个任务  这个任务的目的就是去创建其他的任务
    //创建任务
    BaseType_t res= xTaskCreate(excute_task,
                "excute_task",
                128,
                NULL,
                2,
                &excuteHandler);

    if(res==pdPASS){
        printf("excute_task create success! \r\n");
    }else{
        printf("excute_task create error! \r\n");
    }


}


void alarmContrl(){
    //报警
    u8 flag=0;
    if(dataTarget.temp>thData.tempMax){
        //温度超标，led报警，蜂鸣器报警
        flag=1;
        LED1=0;
    }else{
        LED1=1;
    }
    if(dataTarget.humi>thData.humiMax){
        //湿度超标，led报警，蜂鸣器报警
        flag=1;
        LED2=0;
    }else{
        LED2=1;
    }
    if(dataTarget.sunshine>thData.sunshineMax){
        //光照超标，led报警，蜂鸣器报警
        flag=1;
        LED3=0;
    }else{
        LED3=1;
    }
    if(dataTarget.smoke>thData.smokeMax){
        //烟雾超标，led报警，蜂鸣器报警
        flag=1;
        LED4=0;
    }else{
        LED4=1;
    }
    if(dataTarget.raidrop){
        //有雨滴，led报警，蜂鸣器报警
        flag=1;
        LED5=0;
    }else{
        LED5=1;                 
    }
    if(flag){
        while (1)
        {
            BEEP_Alarm(100,100);
            vTaskDelay(10);
        }
    }
    
}
void showContrl(){
    //显示
    OLED_Clear();
    OLED_ShowString(0,0,"Temp:   C",12);
    OLED_ShowString(0,15,"Humi:   %",12);
    OLED_ShowString(0,30,"Smoke:   %",12);
    OLED_ShowString(0,45,"Sunshine:   %",12);
    OLED_ShowNum(5*6,0,dataTarget.temp,2,12);
    OLED_ShowNum(5*6,15,dataTarget.humi,2,12);
    OLED_ShowNum(6*6,30,dataTarget.smoke,2,12);
    OLED_ShowNum(9*6,45,dataTarget.sunshine,2,12);
    OLED_Refresh_Gram();
}
void airConditioningContrl(){

}
void curtainContrl(){

}

void setThData(THData Tempdata){
    thData=Tempdata;
}
