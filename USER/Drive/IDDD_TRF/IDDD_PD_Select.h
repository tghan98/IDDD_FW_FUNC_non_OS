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
#ifndef __IDDD_PD_SELECT_H__
#define __IDDD_PD_SELECT_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"


enum OPT_PD_ADC_CH
{
  OPT_PD_ADC_CH1 = 0,
  OPT_PD_ADC_CH2,
  OPT_PD_ADC_CH3,
  OPT_PD_ADC_CH4,
  OPT_PD_ADC_CH5,
  OPT_PD_ADC_CH6,
  OPT_PD_ADC_CH7,
  OPT_PD_ADC_CH_REG,
  
  OPT_PD_ADC_CH_MAX
};


//Function ----------------------------------------------------

void IDDD_PD_ADC_Channel_Select(uint32_t dwCH);

#endif /* __IDDD_PD_SELECT_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
