#include "configLogic.h"

void setState(u8 state);
void setTempMax(u8 TempMax);
void setHumiMax(u8 HumiMax);
void setSmokeMax(u8 SmokeMax);
void setSunshineMax(u8 SunshineMax);

u8 getState();
u8 getTempMax();
u8 getHumiMax();
u8 getSmokeMax();
u8 getSunshineMax();



void saveThData(THData data);

//配置逻辑处理
void configThLogic(char* msg){
    //1.解析消息 为一个THData结构体
    THData thData;
    parseMsgData(&thData,msg);
    //2.设置到执行模块
    setThData(thData);
    //3.保存到EEPROM中
    saveThData(thData);
}
//配置网络逻辑处理
void configNetworkLogic(char* msg){

}


//保存到EEPROM中的执行函数
void saveThData(THData data){
    //检查
    if(AT24CXX_Check()) return;

    setState(data.state);
    setTempMax(data.tempMax);
    setHumiMax(data.humiMax);
    setSmokeMax(data.smokeMax);
    setSunshineMax(data.sunshineMax);
}


int loadThData(THData* data){
    //检查
    if(AT24CXX_Check()) return 0;
    data->state=getState();
    data->tempMax=getTempMax();
    data->humiMax=getHumiMax();
    data->smokeMax=getSmokeMax();
    data->sunshineMax=getSunshineMax();
    return 1;
}


void setState(u8 state){
    AT24CXX_WriteOneByte(0,state);
}
void setTempMax(u8 TempMax){
    AT24CXX_WriteOneByte(1,TempMax);
}
void setHumiMax(u8 HumiMax){
    AT24CXX_WriteOneByte(2,HumiMax);
}
void setSmokeMax(u8 SmokeMax){
    AT24CXX_WriteOneByte(3,SmokeMax);
}
void setSunshineMax(u8 SunshineMax){
    AT24CXX_WriteOneByte(4,SunshineMax);
}

u8 getState(){
    return AT24CXX_ReadOneByte(0);
}
u8 getTempMax(){
    return AT24CXX_ReadOneByte(1);
}
u8 getHumiMax(){
    return AT24CXX_ReadOneByte(2);
}
u8 getSmokeMax(){
    return AT24CXX_ReadOneByte(3);
}
u8 getSunshineMax(){
    return AT24CXX_ReadOneByte(4);
}
