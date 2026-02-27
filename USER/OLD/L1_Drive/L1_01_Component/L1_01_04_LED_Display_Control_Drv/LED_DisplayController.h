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
#ifndef __LED_DISP_CTRL_DRV_H__
#define __LED_DISP_CTRL_DRV_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "LED_DisplayController_Config.h"
    
//Typedef -----------------------------------------------------

//Function ----------------------------------------------------
int32_t LedDisplayController_Init(void);

int32_t LedDisplayController_SetTargetState(LED_ID_t led_id, LED_State_t nState, uint16_t blink_period_ms);

void LedDisplayController_Render(uint32_t elapsed_ms);


#endif /* __LED_DISP_CTRL_DRV_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
