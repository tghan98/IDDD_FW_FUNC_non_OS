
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
#include "HS_Button_Drv.h"

//HW

//Define 

/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//Normal Var

/* Private function prototypes -----------------------------------------------*/

//Macro Function


/*Function -------------------------------------------------------------------*/

//----------------------------------------------------------------------------



/**
  * @brief  버튼 객체를 초기화
  * @param  btn 초기화할 버튼 객체의 포인터, port 버튼의 GPIO 포트, 
  * @param  pin 버튼의 GPIO 핀, active_state 버튼이 눌렸을 때의 상태 (GPIO_PIN_RESET for Active-Low, GPIO_PIN_SET for Active-High)
  * @retval 
  */
void hsButton_Init(hsButton_t* btn, GPIO_TypeDef* port, uint16_t pin, GPIO_PinState active_state, uint32_t dwLongPressTime)
{
  btn->port = port;
  btn->pin = pin;
  
  btn->state = BTN_STATE_IDLE;
  btn->press_start_time = 0;
  btn->debounce_start_time = 0;
  btn->active_state = active_state;
  btn->dwLongPressTime = dwLongPressTime;
}

/**
  * @brief   버튼의 상태를 주기적으로 업데이트하고 이벤트를 반환,  이 함수는 FreeRTOS 태스크 등에서 주기적으로 (예: 20ms 마다) 호출
  * @param   btn 업데이트할 버튼 객체의 포인터
  * @param 
  * @retval 발생한 버튼 이벤트 (BtnEvent_t)
  */
BtnEvent_t hsButton_Update_ShortLong(hsButton_t* btn)
{
  BtnEvent_t event = BTN_EVENT_NONE;
  GPIO_PinState current_pin_state = HAL_GPIO_ReadPin(btn->port, btn->pin);
  
  switch (btn->state)
  {
  case BTN_STATE_IDLE:
   
    if(current_pin_state == btn->active_state)
    {
      btn->state = BTN_STATE_DEBOUNCING;
      btn->debounce_start_time = HAL_GetTick();
    }
    
   break;
   
  case BTN_STATE_DEBOUNCING:
   
    if(HAL_GetTick() - btn->debounce_start_time >= DEBOUNCE_TIME_MS)
    {
      if(current_pin_state == btn->active_state)
      {
        btn->state = BTN_STATE_PRESSED;
        btn->press_start_time = HAL_GetTick();
        //event = BTN_EVENT_PRESSED; // <<<--- PRESSED 이벤트 발생
      }
      else
      {
        btn->state = BTN_STATE_IDLE;
      }
    }
    
    break;
   
  case BTN_STATE_PRESSED:
    
    if(current_pin_state != btn->active_state) // 버튼이 떼어졌다면
    {
      btn->state = BTN_STATE_IDLE;
      event = BTN_EVENT_SHORT_PRESS;
    }
    else if(HAL_GetTick() - btn->press_start_time >= btn->dwLongPressTime)
    {
       btn->state = BTN_STATE_LONG_PRESS_DETECTED;
       event = BTN_EVENT_LONG_PRESS;
    }
    
   break;
  case BTN_STATE_LONG_PRESS_DETECTED:
    
    if(current_pin_state != btn->active_state) // 버튼이 떼어졌다면
    {
      btn->state = BTN_STATE_IDLE;
      event = BTN_EVENT_RELEASE;
    }
    
   break;
   
  default:
    
    btn->state = BTN_STATE_IDLE;
    
   break;
  }
   
   return event;
}

/**
  * @brief   
  * @param  
  * @param 
  * @retval 
  */

BtnEvent_t hsButton_Update_Pressed_Release(hsButton_t* btn)
{
  BtnEvent_t event = BTN_EVENT_NONE;
  GPIO_PinState current_pin_state = HAL_GPIO_ReadPin(btn->port, btn->pin);
  
  switch (btn->state)
  {
  case BTN_STATE_IDLE:
   
    if(current_pin_state == btn->active_state)
    {
      btn->state = BTN_STATE_DEBOUNCING;
      btn->debounce_start_time = HAL_GetTick();
    }
    
   break;
   
  case BTN_STATE_DEBOUNCING:
   
    if(HAL_GetTick() - btn->debounce_start_time >= DEBOUNCE_TIME_MS)
    {
      if(current_pin_state == btn->active_state)
      {
        btn->state = BTN_STATE_PRESSED;
        btn->press_start_time = HAL_GetTick();
        event = BTN_EVENT_PRESSED; // <<<--- PRESSED 이벤트 발생
      }
      else
      {
        btn->state = BTN_STATE_IDLE;
      }
    }
    
    break;
   
  case BTN_STATE_PRESSED:
    
    if(current_pin_state != btn->active_state) // 버튼이 떼어졌다면
    {
      btn->state = BTN_STATE_IDLE;
      event = BTN_EVENT_RELEASE;
    }
    
   break;
   
  default:
    
    btn->state = BTN_STATE_IDLE;
    
   break;
  }
   
   return event;
}


/******************************************************************************
Use Ex:
static hsButton_t user_button;

void InputTask(void *argument)
{
  BtnEvent_t event 
  // 1. 버튼 객체 초기화
  // 예시: USER_BTN_GPIO_Port, USER_BTN_Pin, 눌렀을 때 LOW가 되는 Active-Low 방식
  // CubeMX에서 설정한 GPIO 이름과 핀 번호를 사용하세요.
  
  hsButton_Init(&user_button, USER_BTN_GPIO_Port, USER_BTN_Pin, GPIO_PIN_RESET);
  printf("Input Task Started\r\n");

  f(;;)
  {
    // 2. 버튼 상태 업데이트
    event = hsButton_Update(&user_button);

    switch(event != BTN_EVENT_NONE)
    {
      case BTN_EVENT_SHORT_PRESS:
        printf("User Button: Short Press Detected!\r\n");
        // 여기에 Short Press 시 수행할 동작 추가
        // 예: HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
      break;
      
      case BTN_EVENT_LONG_PRESS:
        printf("User Button: Long Press Detected!\r\n");
        // 여기에 Long Press 시 수행할 동작 추가
        // 예: 시스템 설정 모드 진입 등
      break;
      
      case  BTN_EVENT_RELEASE:
        printf("User Button: Released after long press.\r\n");
        
      break;

      default:
      break;
    }
    
     // 4. 태스크 지연
     // 20ms 주기로 폴링하여 CPU 사용량을 줄입니다.
    vTaskDelay(pdMS_TO_TICKS(20));

  }

}





*******************************************************************************/



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
