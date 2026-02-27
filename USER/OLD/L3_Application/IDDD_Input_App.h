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
#ifndef __IDDD_INPUT_APP_H__
#define __IDDD_INPUT_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    
//------------------------------------------    
#define IDDD_INPUT_APP_MEM      (128L) ////128 x 4 = 512 Byte
#define IDDD_INPUT_APP_PRIO     (tskIDLE_PRIORITY + 5) // 6 |5| 4 3 2 1 0

//------------------------------------------


//function

int32_t IDDD_Input_App_CreateTask(uint32_t priority, uint16_t stack_size_words);

QueueHandle_t IDDD_Input_App_GetQueueHandle(void);

//int32_t IDDD_RunCommand_App_Config(void);
    
    
#endif /* __IDDD_INPUT_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
