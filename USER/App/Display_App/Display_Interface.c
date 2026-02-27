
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
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "Display_Interface.h"

//HW

//Interface & Handle
//#include "IDDD_DBA_RAM_Interface.h"
//#include "LED_DisplayController.h"

//App
#include "Display_Application.h"

//-----------------------------------------------------------------------------
//define 

//OS Config

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/


/* Private function prototypes -----------------------------------------------*/

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  Display 시스템을 초기화합니다. (내부적으로 L3 태스크를 생성)
  * @param  file: 
  * @param  line: 
  * @retval 0: 성공, 그 외: 실패
  */
int32_t Display_Interface_Init(void)
{
  Display_App_Init();
  
  return 0;
}

//------------------------------------------------------------------------------
/**
  * @brief  특정 LED의 상태를 변경하도록 명령합니다. (비동기 방식)
  * @param  led_id: 제어할 LED의 ID
  * @param  state: 목표 상태 (LED_STATE_ON, LED_STATE_OFF, LED_STATE_BLINK)
  * @retval None
  */
int32_t Display_SetLedState(LED_ID_t led_id, LED_State_t state, uint16_t blink_period_ms)
{
  DisplayCmd_t cmd = 
  {
    .led_id             = led_id,
    .new_state          = state,
    .blink_period_ms    = blink_period_ms
  };
  
  int32_t dwCheck = DISP_CMD_QUE_FULL;
  
  dwCheck = Display_Cmd_Put(&cmd);
  if(dwCheck == DISP_APP_SYSTEM_ERR) return dwCheck;
    
  return 0; // 성공
}
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Display_State_Read(void)
{
  return Display_App_State_Read();
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
void Display_Reset(void)
{
  Display_App_State_Reset();
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
void Display_Run(void)
{
  DisplayApp_Task();
}



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

