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


//------------------------------------------

typedef enum
{
  RESULT_PRINT_STATE_IDLE,
  RESULT_PRINT_STATE_CMD_WAIT,
  RESULT_PRINT_STATE_START,
  
  RESULT_PRINT_STATE_MAX  
}Result_Print_State_t;
    
    
//function

int32_t SystemControl_App_Init(void);
    

int32_t SystemControl_App_Cmd_Put(SystemControlCmd_t *p_tPutCmd);
int32_t SystemControl_App_Cmd_Get(SystemControlCmd_t *p_tGetCmd);
int32_t SystemControl_App_CmdQue_IsDataCnt(void);

void SystemControl_Task(void);




#endif /* __SYS_CTRL_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
