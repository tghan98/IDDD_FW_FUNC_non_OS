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
#ifndef __DISP_IF_H__
#define __DISP_IF_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "LED_DisplayController_Config.h"

//------------------------------------------    

//------------------------------------------


//function
int32_t Display_Interface_Init(void);
int32_t Display_SetLedState(LED_ID_t led_id, LED_State_t state, uint16_t blink_period_ms);

//LED Control Cmd Que Handle

#endif /* __DISP_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

