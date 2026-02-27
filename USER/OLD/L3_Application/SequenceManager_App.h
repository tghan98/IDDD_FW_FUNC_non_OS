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

#define SQ_MAN_APP_MEM         (128L)
#define SQ_MAN_APP_PRIO        (tskIDLE_PRIORITY + 2) // 6 5 4 3 |2| 1 0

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
        
//Cmd Use Data
typedef struct
{
  uint32_t dwData[4];
}SqParam_t;


// L3 태스크와 L2 인터페이스가 주고받을 명령 구조체
typedef struct
{
  SequenceCmdType_t cmdType;
  
  union
  {
    SqParam_t ParamData;
  }payload;
  
}SqManCmd_t;
    
    
//function
int32_t SQ_App_CreateTask(uint32_t priority, uint16_t stack_size_words);

QueueHandle_t SQ_App_GetQueueHandle(void);
        
#endif /* __SQ_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
