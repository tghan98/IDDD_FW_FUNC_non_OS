/**
  ******************************************************************************
  * @file           : 
  * @brief          : 
  *                   
  ******************************************************************************
  ** 
  * 
  *
  *
  * 
  *
  *
  * 
  *
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SYS_CTRL_IF_H__
#define __SYS_CTRL_IF_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    
//------------------------------------------    
#define SYS_CTRL_APP_SUCCESS            (0)
#define SYS_CTRL_APP_SYSTEM_ERR         (-1)


#define SYS_CTRL_QUE_FULL               (-10)    
#define SYS_CTRL_QUE_EMPTY              (-11)    

//------------------------------------------

// SystemControl에 내릴 수 있는 명령의 종류를 정의
typedef enum
{
  SYS_CMD_SET_LED_CURRENT,
  SYS_CMD_SET_LED_ON_TIME,
  SYS_CMD_SET_ADC_TRIGGER_TIME,
  SYS_CMD_SET_OPT_CHANNEL_SELECT,
  
  SYS_CMD_RUN_SINGLE_SCAN,
  
  SYS_CMD_SAVE_SETTING_DATA,
  
  //TODO: 다른 시스템 제어 명령들을 여기에 추가
  SYS_CMD_AUTO_POWER_OFF,
  
  SYS_CMD_MAX
}SystemControlCmdType_t;


typedef enum
{
  SYSTEMCTRL_PW_STATE_OFF,
  SYSTEMCTRL_PW_STATE_RISING,
  SYSTEMCTRL_PW_STATE_ON,
  
  SYSTEMCTRL_PW_STATE_MAX
}SystemControl_Power_State_t;

//Cmd Use Data
typedef struct
{
  uint16_t wLED_ID;
  uint16_t wLED_Current;
}set_Led_Current_t;


// L3 태스크와 L2 인터페이스가 주고받을 명령 구조체
typedef struct
{
  SystemControlCmdType_t cmdType;
  
  union
  {
    set_Led_Current_t setLEDCurrent_Data;
    uint32_t dwLED_On_Time;
    uint32_t dwADC_Trigger_Time;
    uint32_t dwOptChannel;
    uint32_t dwScanCnt;
    //uint32_t *p_dwPowerOffData;
  }payload;
  
}SystemControlCmd_t;


//function
int32_t SystemControl_Interface_Init(void);    


int32_t SystemControl_Cmd_PowerOff(void);
int32_t SystemControl_Cmd_LED_PowerSet(uint16_t wLED_ID, uint16_t wLED_Current);
int32_t SystemControl_Cmd_LED_On_TimeSet(uint32_t dwLED_On_Time_usec);
int32_t SystemControl_Cmd_ADC_TriggerSet(uint32_t dwTrigger_Time_usec);
int32_t SystemControl_Cmd_OPTChannelSet(uint32_t dwOPT_Channel);

int32_t SystemControl_Cmd_SingleTrfRun(uint32_t dwScanCnt);


int32_t SystemControl_Cmd_SingleScanRun(void);
int32_t SystemControl_Cmd_SaveConfiguration(void);



void SystemControl_Run(void);


#endif /* __SYS_CTRL_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
