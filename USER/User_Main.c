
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

//HW
// L0 - 하드웨어 및 공용 모듈
#include "User_HAL_Drv.h"

//Interface & Handle
// L2 - 각 기능 모듈의 인터페이스 헤더
#include "Analysis_Interface.h" 
#include "Display_Interface.h"
#include "Input_Interface.h"
#include "SequenceManager_Interface.h"
#include "Storage_Interface.h"
#include "SystemControl_Interface.h"
#include "SystemData.h"

#include "MainCom_Interface.h"


//-----------------------------------------------------------------------------
//define 

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS Val

/* Private function prototypes -----------------------------------------------*/


/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  사용자 애플리케이션의 메인 진입점 
  * @param  이 함수는 main()에서 RTOS 스케줄러가 시작되기 전에 호출: 
  * @param  line: 
  * @retval None
  */
int32_t User_Main_Init(void)
{
  int32_t dwCheck = 0;
  
  //Hardware
  hsHW_Config();
  
  //Interface
  Analysis_Interface_Init();
  Display_Interface_Init();
  IDDD_Input_Interface_Init();
  SequenceManager_Interface_Init();
  Storage_if_Init();
  SystemControl_Interface_Init();
  
  MainCom_If_Init();
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t User_Main_Run(void)
{
  int32_t dwCheck = 0;
  
  Analysis_Run();
  Display_Run();
  Input_Check_Run();
  Sequence_Manager_Run();
  SystemControl_Run();
  MainCom_Run();
    
  return dwCheck;  
}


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
