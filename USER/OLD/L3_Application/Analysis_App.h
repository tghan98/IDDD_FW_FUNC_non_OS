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
#ifndef __ANALYSIS_APP_H__
#define __ANALYSIS_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    
#include "Analysis_Interface.h"    

    //------------------------------------------    
#define ANALY_APP_MEM      (128L) ////128 x 4 = 512 Byte
#define ANALY_APP_PRIO     (tskIDLE_PRIORITY + 6) //|6| 5 4 3 2 1 0

//------------------------------------------
typedef struct
{
  Analysis_CmdType_t tCmdType;

  union
  {
    Analysis_RunCmd_ResourcesData_t ResourcesData;
    Analysis_RunCmd_ReceiveData_t ReceiveData;
  }payload;
  
}AnalysisCmd_t;
    

//function
int32_t Analy_App_CreateTask(uint32_t priority, uint16_t stack_size_words);

QueueHandle_t Analy_App_RunCmd_GetQueueHandle(void);
QueueHandle_t Analy_App_ReceiveCmd_GetQueueHandle(void);
    
#endif /* __ANALYSIS_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
