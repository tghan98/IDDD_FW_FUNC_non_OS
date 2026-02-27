
/**
  ******************************************************************************
  * @file           : 
  * @brief          : 
  ******************************************************************************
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
/* Includes ------------------------------------------------------------------*/
#include "User_Main.h"

#include "hsDEBUG_UART_CLI_App.h"
//HW
// L0 - 하드웨어 및 공용 모듈
//main.h에선 include  
//#include "Common_HAL.h"
//#include "hsDebug_MSG.h"

//Interface & Handle
// L2 - 각 기능 모듈의 인터페이스 헤더
#include "SystemData.h"
#include "Storage_Interface.h"
#include "Display_Interface.h"
#include "Input_Interface.h"
#include "Analysis_Interface.h"
#include "SequenceManager_Interface.h"

#include "hsDEBUG_UART_CLI_App.h"

//-----------------------------------------------------------------------------
//define 

//OS Config

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

#define MAIN_ERR                                HW_LowCode_Error
/* Private variables ---------------------------------------------------------*/

//OS Val

/* Private function prototypes -----------------------------------------------*/
static void UserSystem_Init(void);


/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  사용자 애플리케이션의 메인 진입점 
  * @param  이 함수는 main()에서 RTOS 스케줄러가 시작되기 전에 호출: 
  * @param  line: 
  * @retval None
  */
int32_t User_Main(void)
{
  int32_t dwCheck = 0;
  
   // 1. 시스템의 모든 소프트웨어 모듈을 초기화
  UserSystem_Init();
  
  //2. (필요시) 다른 전역적인 초기화 수행
  
  return dwCheck;
}

/**
  * @brief  모든 소프트웨어 애플리케이션 모듈을 초기화 
  * @param  초기화 순서는 모듈 간의 의존성을 고려하여 매우 중요: 
  * @param  line: 
  * @retval None
  */
static void UserSystem_Init(void)
{
  int32_t dwCheck = 0;
  
  // --- 1단계: 가장 낮은 레벨의 드라이버 및 공용 모듈 초기화
  dwCheck = hsHW_Config(); // HAL 드라이버 핸들 재매핑 등 하드웨어 관련 설정
  if(dwCheck) MAIN_ERR(dwCheck);
  
  //dwCheck = hsDEBUG_UART_CLI_App_Config(); // 디버그 CLI 기능 초기화 (메시지 출력용)
  //if(dwCheck) MAIN_ERR(dwCheck);
  
  // --- 2단계: 시스템의 핵심 데이터 관리 모듈 초기화 ---
  SystemData_Init();
  
  // --- 3단계: 스토리지 모듈 초기화 및 설정 값 로딩 ---
  // EEPROM에서 설정 값을 읽어 SystemData의 RAM 캐시에 로드하는 작업이 선행
  dwCheck = Storage_Interface_Init(); // Storage 태스크 생성
  if(dwCheck) MAIN_ERR(dwCheck);
  
  dwCheck = Storage_LoadConfiguration();
  if(dwCheck) MAIN_ERR(dwCheck);
  
  // --- 4단계: 나머지 모든 애플리케이션 모듈 초기화 --
  dwCheck = Display_Interface_Init();
  if(dwCheck) MAIN_ERR(dwCheck);
  
  dwCheck = IDDD_Input_Interface_Init();
  if(dwCheck) MAIN_ERR(dwCheck);
  
  dwCheck = Analysis_Interface_Init();
  if(dwCheck) MAIN_ERR(dwCheck);
  
  dwCheck = SequenceManager_Interface_Init();
  if(dwCheck) MAIN_ERR(dwCheck);
  
  //Main_Com_App_Config() 코딩 안됨,  CLI가 대신함.
  //dwCheck = Main_Com_App_Config();
  //if(dwCheck) MAIN_ERR(dwCheck);
  
  
  dwCheck = hsDEBUG_UART_CLI_App_Config();
  if(dwCheck) MAIN_ERR(dwCheck);
  
  //hsDEBUG_UART_CLI_App_Config()에서 hsDebug_MSG_Config() 호출 함.
  //hsDebug_MSG_Config((void *)hsDEBUG_UART_TX_String);
  
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
//-----------------------------------------------------------------------------

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

//----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
    
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
