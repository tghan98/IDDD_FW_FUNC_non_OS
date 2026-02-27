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
#define DISP_APP_SUCCESS        (0)
#define DISP_APP_SYSTEM_ERR     (-1)    
    
#define DISP_CMD_QUE_FULL       (-10)    
#define DISP_CMD_QUE_EMPTY      (-11)    
    
//------------------------------------------

typedef enum
{
  DISP_APP_STATE_INIT,
  DISP_APP_STATE_CMD_RUN,
  DISP_APP_STATE_ERR,
  
  DISP_APP_STATE_MAX
}Display_App_State_t;
    

//function
int32_t Display_Interface_Init(void);
int32_t Display_SetLedState(LED_ID_t led_id, LED_State_t state, uint16_t blink_period_ms);

int32_t Display_State_Read(void);
void Display_Reset(void);

void Display_Run(void);


//LED Control Cmd Que Handle

#endif /* __DISP_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

