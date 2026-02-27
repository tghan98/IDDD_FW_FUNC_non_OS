
/**
  ******************************************************************************
  * @file           : 
  * @brief          : 
  ******************************************************************************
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
/* Includes ------------------------------------------------------------------*/
#include "IDDD_ADC_Manager.h"

//HW
//#include "PP_BD_v2_0_HW.h"

//Define 
#define ADC_MAN_ACCESS_WAIT_TIM_MSEC    2000
#define ADC_MAN_DMA_WAIT_TIM_MSEC       10000

/* Extern --------------------------------------------------------------------*/
extern ADC_HandleTypeDef hadc1;
extern DMA_HandleTypeDef hdma_adc1;


/* Private variables ---------------------------------------------------------*/

//OS Var
static SemaphoreHandle_t g_adc_mutex = NULL;
static SemaphoreHandle_t g_dma_complete_sem = NULL;

//Normal Var
static IDDD_ADC_Manager_Channel_t g_tADC_Mode;

/* Private function prototypes -----------------------------------------------*/
static int32_t IDDD_BAT_ADC_Init(void *p_HAL_Drv);
static int32_t IDDD_TRF_ADC_Init(void *p_HAL_Drv);

//Macro Function


/*Function -------------------------------------------------------------------*/
//-----------------------------------------------------------------------------
//ISR
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  
  if(g_tADC_Mode == ADC_MAN_CH_TRF)
  {
    if(hadc->Instance == ADC1)
    {
      TIM3->CNT = 0;
      TIM3->BDTR &= ~(TIM_BDTR_MOE);
      TIM3->CR1 &= ~(TIM_CR1_CEN);
      
      xSemaphoreGiveFromISR(g_dma_complete_sem, &xHigherPriorityTaskWoken);
      portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
      //g_dwIDDD_PD_ADC_CMP_Flag =  RESET;
    }
  }
}

//----------------------------------------------------------------------------

/**
  * @brief   ADC 매니저 초기화 (시스템 시작 시 1회 호출) 
  * @param  
  * @param   
  * @retval
  */
void IDDD_ADC_Manager_Init(void)
{
  if (g_adc_mutex == NULL) g_adc_mutex = xSemaphoreCreateMutex();
  
  if (g_dma_complete_sem == NULL) g_dma_complete_sem = xSemaphoreCreateBinary();
}

/**
  * @brief  지정된 채널의 ADC 값을 폴링 방식으로 읽어옵 
  * @param  channel : 읽어올 채널 (항상 ADC_MAN_CH_BAT): 
  * @param  p_adc_value : 결과를 저장할 포인터: 
  * @retval 0: 성공, 그 외: 실패
  */
int32_t IDDD_ADC_Manager_Read_Polling(IDDD_ADC_Manager_Channel_t channel, uint32_t* p_adc_value)
{
  int32_t dwCheck  = 0;
  
  if (g_adc_mutex == NULL || p_adc_value == NULL) return (-1);
  
  if (xSemaphoreTake(g_adc_mutex, ADC_MAN_ACCESS_WAIT_TIM_MSEC) == pdTRUE)
  {
    g_tADC_Mode = channel;
    
    //ADC Config Code
    dwCheck = IDDD_BAT_ADC_Init(&hadc1);
    if(dwCheck) 
    {
      g_tADC_Mode = ADC_MAN_CH_RELEASE;
      xSemaphoreGive(g_adc_mutex);
      return dwCheck;
    }
    
    //ADC Run
    dwCheck = HAL_ADC_Start(&hadc1);
    if(dwCheck) 
    {
      g_tADC_Mode = ADC_MAN_CH_RELEASE;
      xSemaphoreGive(g_adc_mutex);
      return dwCheck;
    }
    
    dwCheck = HAL_ADC_PollForConversion(&hadc1, 10);
    if(dwCheck) 
    {
      g_tADC_Mode = ADC_MAN_CH_RELEASE;
      xSemaphoreGive(g_adc_mutex);
      return dwCheck;
    }
    
    *p_adc_value = HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);
    
    g_tADC_Mode = ADC_MAN_CH_RELEASE;
    xSemaphoreGive(g_adc_mutex);
    return 0;
  }
  else
  {
    return (-5); //Time Out
  }
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_ADC_Manager_Read_DMA(IDDD_ADC_Manager_Channel_t channel, 
                                  uint32_t* p_data, uint32_t length)
{
  int32_t dwCheck  = 0;
  UBaseType_t xToken;
  
  if (g_adc_mutex == NULL || p_data == NULL || length == 0) return -1;
  
  //g_dma_complete_sem의 토큰이 없으면 토큰을 돌려줌
  //xToken = uxSemaphoreGetCount(g_dma_complete_sem);
  //if(xToken > 0) xSemaphoreTake(g_dma_complete_sem, 0);
  xQueueReset((QueueHandle_t)g_dma_complete_sem);
  
  if(xSemaphoreTake(g_adc_mutex, ADC_MAN_ACCESS_WAIT_TIM_MSEC) == pdTRUE)
  {
    g_tADC_Mode = channel;
    
    //ADC Config Code
    dwCheck = IDDD_TRF_ADC_Init(&hadc1);
    if(dwCheck) 
    {
      g_tADC_Mode = ADC_MAN_CH_RELEASE;
      xSemaphoreGive(g_adc_mutex);
      return dwCheck;
    }
    
    //ADC Run
    dwCheck = HAL_ADC_Start_DMA(&hadc1, p_data, length);
    if(dwCheck)
    {
      g_tADC_Mode = ADC_MAN_CH_RELEASE;
      xSemaphoreGive(g_adc_mutex);
      return -2;
    }
    
    xToken = xSemaphoreTake(g_dma_complete_sem, ADC_MAN_DMA_WAIT_TIM_MSEC);
    if(xToken == pdFALSE) 
    {
      dwCheck = (-3);
    }
    
    g_tADC_Mode = ADC_MAN_CH_RELEASE;
    
    //xSemaphoreGive(g_dma_complete_sem);
    HAL_ADC_Stop_DMA(&hadc1);
    xSemaphoreGive(g_adc_mutex);
  }
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_ADC_Manager_Mode_Read(IDDD_ADC_Manager_Channel_t *p_tMode)
{
  *p_tMode = g_tADC_Mode;
  
  return 0;
}


//------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t IDDD_BAT_ADC_Init(void *p_HAL_Drv)
{
  ADC_HandleTypeDef *phadc1 = (ADC_HandleTypeDef *)p_HAL_Drv;
  ADC_ChannelConfTypeDef sConfig = {0};
  int32_t dwCheck = 0;
  
  // ADC1 기본 설정
  phadc1->Instance = ADC1;
  phadc1->Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  phadc1->Init.Resolution = ADC_RESOLUTION_12B;
  phadc1->Init.DataAlign = ADC_DATAALIGN_RIGHT;
  phadc1->Init.ScanConvMode = ADC_SCAN_DISABLE;
  phadc1->Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  phadc1->Init.LowPowerAutoWait = DISABLE;
  phadc1->Init.LowPowerAutoPowerOff = DISABLE;
  phadc1->Init.ContinuousConvMode = DISABLE;
  phadc1->Init.NbrOfConversion = 1;
  phadc1->Init.DiscontinuousConvMode = DISABLE;
  phadc1->Init.ExternalTrigConv = ADC_SOFTWARE_START;  // 소프트웨어 트리거
  phadc1->Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  phadc1->Init.DMAContinuousRequests = DISABLE;
  phadc1->Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
  phadc1->Init.SamplingTimeCommon1 = ADC_SAMPLETIME_160CYCLES_5;
  phadc1->Init.SamplingTimeCommon2 = ADC_SAMPLETIME_1CYCLE_5;
  phadc1->Init.OversamplingMode = DISABLE;
  phadc1->Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;

  dwCheck = HAL_ADC_Init(phadc1);
  if(dwCheck) return dwCheck;
  
  // 채널4(PA0) 설정
  sConfig.Channel = ADC_CHANNEL_4;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;
  dwCheck = HAL_ADC_ConfigChannel(phadc1, &sConfig);
  if(dwCheck)
  {
    HAL_ADC_DeInit(phadc1);
    return dwCheck;
  }
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t IDDD_TRF_ADC_Init(void *p_HAL_Drv)
{
  ADC_HandleTypeDef *pHL_ADC = (ADC_HandleTypeDef *)p_HAL_Drv;
  ADC_ChannelConfTypeDef sConfig = {0};
  
  int32_t dwCheck = 0;

/** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  pHL_ADC->Instance = ADC1;
  pHL_ADC->Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  pHL_ADC->Init.Resolution = ADC_RESOLUTION_12B;
  pHL_ADC->Init.DataAlign = ADC_DATAALIGN_RIGHT;
  pHL_ADC->Init.ScanConvMode = ADC_SCAN_DISABLE;
  pHL_ADC->Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  pHL_ADC->Init.LowPowerAutoWait = DISABLE;
  pHL_ADC->Init.LowPowerAutoPowerOff = DISABLE;
  pHL_ADC->Init.ContinuousConvMode = DISABLE;
  pHL_ADC->Init.NbrOfConversion = 1;
  pHL_ADC->Init.DiscontinuousConvMode = DISABLE;
  pHL_ADC->Init.ExternalTrigConv = ADC_EXTERNALTRIG_EXT_IT11;
  pHL_ADC->Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
  pHL_ADC->Init.DMAContinuousRequests = DISABLE;
  pHL_ADC->Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
  pHL_ADC->Init.SamplingTimeCommon1 = ADC_SAMPLETIME_12CYCLES_5;
  pHL_ADC->Init.SamplingTimeCommon2 = ADC_SAMPLETIME_1CYCLE_5;
  pHL_ADC->Init.OversamplingMode = DISABLE;
  pHL_ADC->Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;
  
  dwCheck = HAL_ADC_Init(pHL_ADC);
  if(dwCheck) return dwCheck;

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;
  dwCheck = HAL_ADC_ConfigChannel(pHL_ADC, &sConfig);
  
  if(dwCheck)
  {
    HAL_ADC_DeInit(pHL_ADC);
    return dwCheck;
  }
  
  return dwCheck;  
}
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
