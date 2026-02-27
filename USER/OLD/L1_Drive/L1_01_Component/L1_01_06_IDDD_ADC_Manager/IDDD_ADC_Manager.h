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
#ifndef __IDDD_ADC_MANAGER_H__
#define __IDDD_ADC_MANAGER_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

typedef enum
{
  ADC_MAN_CH_RELEASE,   //채널 해제
  ADC_MAN_CH_BAT, // 배터리 측정 채널 (폴링)
  ADC_MAN_CH_TRF, // TRF 측정 채널 (DMA)
  
  ADC_MAX_CH_MAX
}IDDD_ADC_Manager_Channel_t;

//Function ----------------------------------------------------
void IDDD_ADC_Manager_Init(void);

int32_t IDDD_ADC_Manager_Read_Polling(IDDD_ADC_Manager_Channel_t channel
                                      , uint32_t* p_adc_value);

int32_t IDDD_ADC_Manager_Read_DMA(IDDD_ADC_Manager_Channel_t channel, 
                                  uint32_t* p_data, uint32_t length);

int32_t IDDD_ADC_Manager_Mode_Read(IDDD_ADC_Manager_Channel_t *p_tMode);

#endif /* __IDDD_ADC_MANAGER_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
