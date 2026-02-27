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
#ifndef __SQ_APP_H__
#define __SQ_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
 
#include "SequenceManager_Interface.h"
    
//------------------------------------------    

//------------------------------------------

// SequenceManager가 가질 수 있는 내부 상태 정의
typedef enum
{
  SQ_STATE_IDLE,
  SQ_STATE_WAIT_CODE_CHIP,
  SQ_STATE_WAIT_CASSETTE,
  SQ_STATE_WAIT_SAMPLE,
  SQ_STATE_INCUBATING,
  SQ_STATE_ANALYZING,
  SQ_STATE_SHOWING_RESULT,
  
  SQ_STATE_MAX
}SequenceState_t;
            
    
//function

int32_t Sequence_App_Init(void);
  
int32_t Sequence_Cmd_Put(SqManCmd_t *p_tPutCmd);
int32_t Sequence_Cmd_Get(SqManCmd_t *p_tGetCmd);
int32_t Sequence_CmdQue_IsDataCnt(void);

void Sq_Manager_Task(void);

#endif /* __SQ_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
