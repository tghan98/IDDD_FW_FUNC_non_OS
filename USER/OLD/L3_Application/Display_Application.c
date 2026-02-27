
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
#include "Display_Application.h"

//HW & Drive
#include "LED_DisplayController.h"

//Interface & Handle
//#include "Display_Interface.h"

//-----------------------------------------------------------------------------
//define 

//OS Config
#define DISP_APP_CMD_QUE_SZ     (10L)

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS Val
static QueueHandle_t g_display_queue = NULL;
static TaskHandle_t  g_display_task_handle = NULL;

void *g_vDISP_Param;

//Other

//Mecro 
#define DISP_ERROR                      hsGlobalErrorBlocking_2nd

/* Private function prototypes -----------------------------------------------*/
void DisplayApp_Task(void *p_vParam);


/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  This  L2 인터페이스가 호출할 태스크 및 큐 생성 함수
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t DisplayApp_CreateTask(uint32_t priority, uint16_t stack_size_words)
{
  BaseType_t status;

  // 10개의 명령을 저장할 수 있는 큐를 생성합니다., DISP_APP_CMD_QUE_SZ
  g_display_queue = xQueueCreate(DISP_APP_CMD_QUE_SZ, sizeof(DisplayCmd_t));
  if(g_display_queue == NULL) return (-1); //큐 생성 실패 

  status = xTaskCreate(DisplayApp_Task, "DisplayApp", stack_size_words, NULL, 
                       priority, &g_display_task_handle);
  if (status != pdPASS) return -2; // 태스크 생성 실패
  
  return 0;
}

/**
  * @brief   L2 인터페이스가 호출할 큐 핸들 반환 함수 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
QueueHandle_t DisplayApp_GetQueueHandle(void)
{
  return g_display_queue;
}

//-----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void DisplayApp_Task(void *p_vParam)
{
  const uint16_t RENDER_TICK_MS = 50;
  DisplayCmd_t tRunCmd;
  
  //수동적 컴포넌트 초기화
  LedDisplayController_Init(); 
  
  
  for(;;)
  {
    // if -> while 로 변경하여 큐가 빌 때까지 모든 메시지를 처리
     // 큐가 비어있으면 루프는 실행되지 않고 바로 넘어감
    while( xQueueReceive(g_display_queue, &tRunCmd, 0) == pdPASS)
    {
       // 2. 큐에서 꺼내온 명령으로 L1 드라이버의 목표 상태를 변경
      LedDisplayController_SetTargetState(tRunCmd.led_id, tRunCmd.new_state, 
                                          tRunCmd.blink_period_ms);
    }     
    
     // 3. 모든 상태 변경이 끝난 후, 최종 상태를 한번만 렌더링
    LedDisplayController_Render(RENDER_TICK_MS);
    
     // 4. 다음 주기를 위해 대기
    vTaskDelay(RENDER_TICK_MS);
  }    
}


//-----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None pdTRUE 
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
