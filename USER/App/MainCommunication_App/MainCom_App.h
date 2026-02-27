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
#ifndef __MAIN_COM_APP_H__
#define __MAIN_COM_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "MainCom_Interface.h"

//------------------------------------------    



//------------------------------------------

// 1. MainCom의 상태(State) 정의
typedef enum
{
  MAIN_COM_STATE_INIT,                // BLE 전원 켜고 초기화 대기
  MAIN_COM_STATE_INIT_FAIL,           // 초기화 실패 상태
  MAIN_COM_STATE_CHECK_CONNECTION,    // BLE 연결 상태 확인
  //MAIN_COM_STATE_AT_MODE,             // AT 명령어 처리 모드 (연결 안됨)
  MAIN_COM_STATE_CMD_RX_MODE,            // 1. 명령어 수신 및 응답 준비 상태
  MAIN_COM_STATE_CMD_TX_START_MODE,      // 2. 응답 전송을 '시작'하는 상태
  MAIN_COM_STATE_CMD_TX_WAIT_MODE,      // 3. DMA 전송이 '완료'되기를 기다리는 상태
  MAIN_COM_STATE_MAX
}MainCom_State_t;

// 2. 명령어 처리를 위한 구조체 정의
#define MAX_CMD_ARGS 5 // 명령어의 최대 인자 개수 (예: 5개)

typedef struct
{
  char cmd_str[64];               // "ledpw"와 같은 명령어 문자열
  int args[MAX_CMD_ARGS];         // 정수형으로 변환된 인자들
  int arg_count;                  // 실제 파싱된 인자의 개수
}ParsedCommand_t;

// 3. 명령어와 핸들러 함수를 매핑하기 위한 구조체
// 함수 포인터를 사용
typedef struct
{
  const char* cmd_name;
  int32_t (*handler)(ParsedCommand_t* cmd);
}CommandHandler_t;


//function
int MainCom_App_Init(void);
    
void MainCom_App_Task(void);
void Main_Com_Task_Test(void);

int32_t MainCom_ExternUse_PrintOut(uint8_t *p_uStr, uint32_t dwLen);

#endif /* __MAIN_COM_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
