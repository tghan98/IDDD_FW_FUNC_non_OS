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

//------------------------------------------
typedef enum
{
  ANALY_STATE_INIT,
  ANALY_STATE_CMD_WAIT,
  
  //Single Scan State
  ANALY_STATE_SINGLE_SCAN_START,
  ANALY_STATE_SINGLE_SCAN_WAIT,
  //ANALY_STATE_ALL_SCAN,  
  
  ANALY_STATE_MAX
}Analysis_App_State_t;
    
typedef enum
{
  ANALY_SINGLE_SCAN_STATE_START,
  ANALY_SINGLE_SCAN_STATE_END,
}Analysis_SingleScanState_t;

    
//function

int32_t Analy_App_init(void);

int32_t Analysis_Cmd_Put(AnalysisCmd_t *p_tPutCmd);
int32_t Analysis_Cmd_Get(AnalysisCmd_t *p_tGetCmd);
int32_t Analysis_CmdQue_IsDataCnt(void);

int32_t Analysis_Receive_Put(AnalysisCmd_t *p_tPutCmd);
int32_t Analysis_Receive_Get(AnalysisCmd_t *p_tGetCmd);
int32_t Analysis_ReceiveQue_IsDataCnt(void);


int32_t Analy_App_Task(void);



#endif /* __ANALYSIS_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
