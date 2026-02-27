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

//------------------------------------------------------------------------------
#define ADC_MAN_SUCCESS                 (0)
#define ADC_MAN_SYSTEM_ERR              (-1)
#define ADC_MAN_BUSY                    (-2) // ADC가 다른 동작을 수행 중일 때  
#define ADC_MAN_NOT_READY       (-3) // 변환이 아직 완료되지 않았을 때
    
//------------------------------------------------------------------------------
typedef enum
{
  ADC_MAN_CH_NONE,      //채널 해제
  ADC_MAN_CH_BAT,       // 배터리 측정 채널 (폴링)
  ADC_MAN_CH_TRF,       // TRF 측정 채널 (DMA)
  
  ADC_MAX_CH_MAX
}IDDD_ADC_Manager_Channel_t;

typedef enum
{
  ADC_STATE_IDLE,
  ADC_STATE_CONVERTING,
  ADC_STATE_COMPLETE,
  
}IDDD_ADC_State_t;

//Function ----------------------------------------------------
void IDDD_ADC_Manager_Init(void);

// Polling 방식 함수
int32_t IDDD_ADC_Manager_Start_Polling(void);
int32_t IDDD_ADC_Manager_Get_Polling_Result(uint32_t* p_adc_value);

// DMA 방식 함수
int32_t IDDD_ADC_Manager_Start_DMA(uint32_t* p_data, uint32_t length);
int32_t IDDD_ADC_Manager_Check_DMA_Complete(void);

int32_t IDDD_ADC_Manager_Start_DMA_NonInitRun(uint32_t* p_data, uint32_t length);


// 상태 확인 함수
IDDD_ADC_State_t IDDD_ADC_Manager_Get_State(void);

#endif /* __IDDD_ADC_MANAGER_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
