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
#ifndef __HS_BUTTON_H__
#define __HS_BUTTON_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    

//define
#define DEBOUNCE_TIME_MS        (100L) //디바운싱 시간 (ms)
#define LONG_PRESS_TIME_MS      (1000L) // 롱 프레스 인식 시간 (ms)

//Typedef -----------------------------------------------------

// 버튼 이벤트 타입 정의
typedef enum
{
  BTN_EVENT_NONE,
  BTN_EVENT_PRESSED,             // --- 추가: 눌리는 순간 발생
  BTN_EVENT_SHORT_PRESS,
  BTN_EVENT_LONG_PRESS,
  BTN_EVENT_RELEASE,
  
  BTN_EVENT_MAX
}BtnEvent_t;

// 내부 버튼 상태 (State Machine)
typedef enum
{
  BTN_STATE_IDLE,
  BTN_STATE_DEBOUNCING,
  BTN_STATE_PRESSED,
  BTN_STATE_LONG_PRESS_DETECTED,
  
  BTN_STATE_MAX
}ButtonState_t;

// 버튼 객체 구조체
typedef struct
{
  GPIO_TypeDef*   port;
  uint16_t        pin;
  
  ButtonState_t   state;
  
  uint32_t        press_start_time;
  uint32_t        debounce_start_time;
  uint32_t        dwLongPressTime;
   // 버튼이 Active Low (눌렀을 때 0) 인지 Active High (눌렀을 때 1) 인지 설정
  GPIO_PinState   active_state;
  
}hsButton_t;


//Function ----------------------------------------------------

void hsButton_Init(hsButton_t* btn, GPIO_TypeDef* port, 
                   uint16_t pin, GPIO_PinState active_state, uint32_t dwLongPressTime);

BtnEvent_t hsButton_Update_ShortLong(hsButton_t* btn);
BtnEvent_t hsButton_Update_Pressed_Release(hsButton_t* btn);

#endif /* __HS_BUTTON_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
