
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
#include "LED_DisplayController.h"

//HW

//Define 

/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
// 각 LED의 내부 상태를 관리하는 제어 블록 구조체 
typedef struct
{
  
  LED_State_t nState;
  uint16_t wBlink_period_ms;
  uint16_t wBlink_timer;
  
}LED_Control_t;


static LED_Control_t g_tLED_Controls[LED_ID_TOTAL_COUNT];

// Render 함수가 마지막으로 실행된 시간을 저장하기 위한 변수
static uint32_t g_dwLast_render_tick = 0;


/* Private function prototypes -----------------------------------------------*/
static void HW_LedOn(LED_ID_t led_id);
static void HW_LedOff(LED_ID_t led_id);

//Macro Function


/*Function -------------------------------------------------------------------*/

//----------------------------------------------------------------------------

/**
  * @brief  LedController 컴포넌트를 초기화
  * @param  None 
  * @param  None 
  * @retval 0: 성공, 그 외: 실패
  */
int32_t LedDisplayController_Init(void)
{
  int32_t dwCheck = 0;
  uint32_t dwCnt;
  
  
  for(dwCnt = 0; dwCnt < LED_ID_TOTAL_COUNT; dwCnt++)
  {
    g_tLED_Controls[dwCnt].nState               = LED_STATE_OFF;
    g_tLED_Controls[dwCnt].wBlink_period_ms     = RESET;
    g_tLED_Controls[dwCnt].wBlink_timer         = RESET;
  }
  
  // Render를 위한 Tick 변수 초기화
  g_dwLast_render_tick = HAL_GetTick();
  
  return dwCheck;
}


/**
  * @brief  특정 LED의 목표 상태를 직접 설정, 이 함수는 태스크로부터 안전하지 않으므로, 단일 태스크에서만 호출하거나 뮤텍스보호
  * @param  led_id: 상태를 변경할 LED의 ID,  state: 새로운 목표 상태 (ON, OFF, BLINK)
  * @param  blink_period_ms: BLINK 상태일 경우의 점멸 주기 (ms). ON/OFF일 경우 무시됨.
  * @retval 0: 성공, 그 외: 실패
  */
int32_t LedDisplayController_SetTargetState(LED_ID_t led_id, LED_State_t nState, uint16_t blink_period_ms)
{
  int32_t dwCheck = 0;
  
  //if(led_id>= LED_ID_TOTAL_COUNT) return DAT_ERR_PARAM_OVER;
  if(led_id>= LED_ID_TOTAL_COUNT) return (-1); //의존성 문제로 구체적인 값을 넣을 것
  
  g_tLED_Controls[led_id].nState = nState;
  
  if(nState == LED_STATE_BLINK)
  {
    g_tLED_Controls[led_id].wBlink_period_ms = blink_period_ms;
  }
  else
  {
    g_tLED_Controls[led_id].wBlink_period_ms = RESET;
  }
  
  //상태 변경 시 타이머를 초기화하여 즉시 반영되도록 함
  g_tLED_Controls[led_id].wBlink_timer = RESET;
  
  return dwCheck;
}

/**
  * @brief  모든 LED의 현재 상태를 실제 하드웨어에 렌더링(반영)
  * @param  이 함수는 상위 애플리케이션의 태스크 루프에서 주기적으로 호출
  * @param  elapsed_ms: 이전에 이 함수가 호출된 후 경과한 시간 (ms)
  * @retval None
  */
void LedDisplayController_Render(void)
{
  uint32_t dwCnt;
  
  // 1. 현재 Tick을 가져와 경과 시간(elapsed_ms) 계산
  uint32_t current_tick = HAL_GetTick();
  uint32_t elapsed_ms = current_tick - g_dwLast_render_tick;
  
  
  // 2. 경과 시간이 0이면 아무것도 하지 않고 리턴 (너무 자주 호출되는 것 방지)
  if(elapsed_ms == 0) return;
  
  // 3. 다음 계산을 위해 마지막 실행 시간 업데이트
  g_dwLast_render_tick = current_tick;
  
  for(dwCnt = 0; dwCnt < LED_ID_TOTAL_COUNT ; dwCnt++)
  {
    
    LED_Control_t *p_LED = &g_tLED_Controls[dwCnt];
    
    switch(p_LED->nState)
    {
    case LED_STATE_ON:
      
      HW_LedOn((LED_ID_t)dwCnt);
      
      break;
      
    case LED_STATE_OFF:
      
      HW_LedOff((LED_ID_t)dwCnt);
      
      break;
      
    case LED_STATE_BLINK:
      
      // 4. 파라미터 대신 내부적으로 계산한 elapsed_ms 사용
      p_LED->wBlink_timer += elapsed_ms;
      
      // 타이머가 주기를 초과했을 때, 0으로 리셋하는 대신 나머지 연산(%)을 사용하면
      // 자잘한 시간 손실을 보정하여 더 정확한 주기를 유지할 수 있습니다. (개선 제안)
      if(p_LED->wBlink_timer >= p_LED->wBlink_period_ms)
      {
        //p_LED->wBlink_timer = RESET;
        p_LED->wBlink_timer = p_LED->wBlink_timer % p_LED->wBlink_period_ms;
      }
      
      if( p_LED->wBlink_timer < (p_LED->wBlink_period_ms / 2) )
      {
        HW_LedOn((LED_ID_t)dwCnt);
      }
      else
      {
        HW_LedOff((LED_ID_t)dwCnt);
      }
      
      break;
      
    default:
      
      //No Act
      
      break;
      
    }//switch()
  }//for()
}


//------------------------------------------------------------------------------
/**
  * @brief  지정된 ID의 LED를 켭니다 
  * @param  led_id: 켜고자 하는 LED의 ID (LedId_t) 
  * @param  line: 
  * @retval None
  */
static void HW_LedOn(LED_ID_t led_id)
{
  // ID가 유효한 범위 내에 있는지 확인 (안전장치)
  if( led_id < LED_ID_TOTAL_COUNT )
  {
    // 매핑 테이블에서 해당 ID의 GPIO 포트와 핀 정보를 찾아 LED를 켭니다.
    // LED가 Active High일 경우 ON
    LED_Disp_Gpio_map[led_id].port->BSRR = (uint32_t)LED_Disp_Gpio_map[led_id].pin;
  }
}


/**
  * @brief  지정된 ID의 LED를 끕 
  * @param  led_id: 끄고자 하는 LED의 ID (LedId_t)
  * @param  line: 
  * @retval None
  */
static void HW_LedOff(LED_ID_t led_id)
{
  // ID가 유효한 범위 내에 있는지 확인 (안전장치)
  if(led_id < LED_ID_TOTAL_COUNT)
  {
    // 매핑 테이블에서 해당 ID의 GPIO 포트와 핀 정보를 찾아 LED를 끕니다.
    LED_Disp_Gpio_map[led_id].port->BRR = (uint32_t)LED_Disp_Gpio_map[led_id].pin;
  }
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

/* *****************************************************************************

USE Ex)

 // L3 애플리케이션 레벨에서 사용할 명령 큐와 태스크 핸들
static QueueHandle_t g_app_display_queue = NULL;
static TaskHandle_t  g_app_display_task_handle = NULL;

// L3 애플리케이션의 Display Task
static void Display_App_Task(void *params)
{
  const uint16_t RENDER_TICK_MS = 50;

  // 1. 수동적 컴포넌트 초기화
  LedController_Init();
  
  for(;;)
  {
    // 2. 애플리케이션 큐에서 명령 수신
    DisplayCommand_t cmd; // (이 구조체는 L3 레벨에서 별도 정의)
    if (xQueueReceive(g_app_display_queue, &cmd, 0) == pdPASS)
    {
      // 3. 수신한 명령으로 수동적 컴포넌트의 상태 변경
      LedDisplayController_SetTargetState(cmd.led_Id, cmd.newState, cmd.blink_period_ms);
    }

    // 4. 수동적 컴포넌트의 렌더링 함수를 주기적으로 호출
    LedDisplayController_Render(RENDER_TICK_MS);
    
    // 5. 주기적 대기
    vTaskDelay(pdMS_TO_TICKS(RENDER_TICK_MS));
  }
}


***************************************************************************** */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
