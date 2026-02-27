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
#ifndef __DISP_APP_H__
#define __DISP_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

// L1 드라이버의 설정을 포함하여 LED ID와 상태 enum을 사용
#include "LED_DisplayController_Config.h"    
//------------------------------------------

#define DISP_APP_MEM            (128L)
#define DISP_APP_PRIO           (tskIDLE_PRIORITY + 3)     // 6 5 4 |3| 2 1 0


// L2 인터페이스와 주고받을 명령 데이터 구조체
typedef struct
{
  LED_ID_t  led_id;
  LED_State_t new_state;
  uint16_t blink_period_ms;
}DisplayCmd_t;


//------------------------------------------


//function
//int32_t IDDD_Display_App_Config(void);
int32_t DisplayApp_CreateTask(uint32_t priority, uint16_t stack_size_words);

QueueHandle_t DisplayApp_GetQueueHandle(void); 

#endif /* __DISP_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
