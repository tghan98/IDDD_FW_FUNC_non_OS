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
#ifndef __SQ_IF_H__
#define __SQ_IF_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    
//------------------------------------------    
#define SQ_QUE_FULL               (-10)    
#define SQ_QUE_EMPTY              (-11)    
    
//------------------------------------------
// SystemControl이 SequenceManager에 내릴 수 있는 명령의 종류
typedef enum
{
  // SystemControl이 직접 내리는 명령
  SEQ_CMD_START_SEQUENCE,       // 전체 검사 시퀀스를 시작하라는 명령
  SEQ_CMD_ABORT_SEQUENCE,       // 현재 시퀀스를 중단하라는 명령
  
  // InputApp으로부터 전달된 이벤트를 SystemControl이 해석하여 보내는 명령
  SEQ_CMD_EVENT_CODE_CHIP_IN,
  SEQ_CMD_EVENT_CASSETTE_IN,
  SEQ_CMD_EVENT_SAMPLE_IN,      // 버튼 숏 프레스
  //SEQ_CMD_EVENT_ANALYSIS_START,
  //SEQ_CMD_EVENT_SHOW_RESULT_START,
  
  // SequenceManager가 스스로에게 보내거나 다른 모듈이 보낼 수 있는 명령
  SEQ_CMD_EVENT_INCUBATION_END, // 인큐베이션 시간 종료 이벤트
  SEQ_CMD_EVENT_ANALYSIS_END,   // 분석 완료 이벤트
  
  SEQ_CMD_MAX
}SequenceCmdType_t;


//function
// 인터페이스 초기화 함수
int32_t SequenceManager_Interface_Init(void);

// SystemControl이 SequenceManager에 명령을 보내기 위한 함수
int32_t SequenceManager_SendCmd(SequenceCmdType_t cmdtype, uint32_t *p_dwData);

    
#endif /* __SQ_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
