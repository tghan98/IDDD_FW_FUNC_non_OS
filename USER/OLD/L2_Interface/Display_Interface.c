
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

//OS Val
    
// L2 인터페이스 모듈 내부에서만 사용할 static 전역 변수로 큐 핸들을 선언합니다.    
QueueHandle_t g_xDispQueHandle = NULL;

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
   // 1. L3의 태스크와 큐를 생성하도록 지시
  if(DisplayApp_CreateTask(DISP_APP_PRIO, DISP_APP_MEM) != 0 ) return (-1);
  
  // 2. 생성된 큐의 핸들을 한번만 가져와서 내부 변수에 저장
  g_xDispQueHandle = DisplayApp_GetQueueHandle();
  if(g_xDispQueHandle == NULL ) return (-2); //// 큐 핸들을 가져오기 실패
  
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

  // 초기화가 제대로 되었는지 내부 핸들만 확인
  if (g_xDispQueHandle == NULL) 
  {
    // Display 모듈이 초기화되지 않음
    return (-1);
  }
  
   // 저장해둔 핸들을 사용하여 큐로 명령을 보냄
  if (xQueueSend(g_xDispQueHandle, &cmd, 0) != pdPASS) return (-2);
  
  return 0; // 성공
}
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

