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
#ifndef __IDDD_TRF_TIMER_CTRL_DRV_H__
#define __IDDD_TRF_TIMER_CTRL_DRV_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

    
//Function ----------------------------------------------------

int32_t IDDD_TRF_Timer_Config(void *p_Timer_HAL_Drv, uint32_t dwLED_ON_Time_us, 
                              uint32_t dwPD_ADC_Scan_Time_us);

int32_t IDDD_TRF_PWM_Start(void);
int32_t IDDD_TRF_PWM_Stop(void);
int32_t IDDD_TRF_PWM_Channel_Enanle(void);



#endif /* __IDDD_TRF_TIMER_CTRL_DRV_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
