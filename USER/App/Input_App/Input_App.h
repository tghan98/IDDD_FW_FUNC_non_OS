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
#ifndef __INPUT_APP_H__
#define __INPUT_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#include "Input_Interface.h"
    
//------------------------------------------    
typedef enum
{
  BTN_STATE_INIT,
  BTN_STATE_SCAN,
  
}ButtonAppState_t;

typedef enum
{
  BAT_SCAN_STATE_INIT,
  BAT_SCAN_STATE_START,
  BAT_SCAN_STATE_END,
  
}BatLvlScanAppState_t;


//------------------------------------------


//function
int32_t Input_App_Init(void);


int32_t Input_Cmd_Put(InputAppCmd_t *p_tPutCmd);
int32_t Input_Cmd_Get(InputAppCmd_t *p_tGetCmd);
int32_t Input_CmdQue_IsDataCnt(void);


void Input_App_Task(void);


#endif /* __INPUT_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
