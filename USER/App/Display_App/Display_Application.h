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
    
// L2 인터페이스와 주고받을 명령 데이터 구조체
typedef struct
{
  LED_ID_t  led_id;
  LED_State_t new_state;
  uint16_t blink_period_ms;
}DisplayCmd_t;


//------------------------------------------


//function

int32_t Display_App_Init(void);
  
int32_t Display_Cmd_Put(DisplayCmd_t *p_tPutCmd);
int32_t Display_Cmd_Get(DisplayCmd_t *p_tGetCmd);
int32_t Display_CmdQue_IsDataCnt(void);

int32_t Display_App_State_Read(void);
void Display_App_State_Reset(void);


void DisplayApp_Task(void);


#endif /* __DISP_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
