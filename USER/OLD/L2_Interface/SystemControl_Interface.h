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



//function
int32_t SystemControl_Interface_Init(void);    


int32_t SystemControl_Cmd_PowerOff(uint32_t *p_dwPowerOffData);


#endif /* __SYS_CTRL_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
