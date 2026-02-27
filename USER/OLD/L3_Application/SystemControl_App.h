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
#ifndef __SYS_CTRL_APP_H__
#define __SYS_CTRL_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

//Interface
#include "SystemControl_Interface.h"


//------------------------------------------    
#define SYS_CTRL_APP_MEM      (256L) ////128 x 4 = 1024 Byte
#define SYS_CTRL_APP_PRIO     (tskIDLE_PRIORITY + 3) // 6 5 4 |3| 2 1 0

//------------------------------------------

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
    uint32_t *p_dwPowerOffData;
  }payload;
  
}SystemControlCmd_t;

    
//function
int32_t SystemControl_App_CreateTask(uint32_t priority, uint16_t stack_size_words);

QueueHandle_t SysCTRL_App_GetQueueHandle(void);
    
#endif /* __SYS_CTRL_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
