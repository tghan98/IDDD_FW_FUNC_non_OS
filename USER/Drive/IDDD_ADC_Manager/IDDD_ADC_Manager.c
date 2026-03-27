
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
#include "User_HAL_Drv.h"

//Define 

/* Extern --------------------------------------------------------------------*/
extern ADC_HandleTypeDef hadc1;
extern DMA_HandleTypeDef hdma_adc1;
extern TIM_HandleTypeDef htim3;

/* Private variables ---------------------------------------------------------*/


//Normal Var

static volatile IDDD_ADC_Manager_Channel_t g_eCurrentADC_Mode = ADC_MAN_CH_NONE;
static volatile IDDD_ADC_State_t g_eADC_State = ADC_STATE_IDLE;
static volatile uint32_t g_bIsDmaConvCplt = 0;

/* Private function prototypes -----------------------------------------------*/
static int32_t IDDD_BAT_ADC_Init(void *p_HAL_Drv);
static int32_t IDDD_TRF_ADC_Init(void *p_HAL_Drv);

//Macro Function


/*Function -------------------------------------------------------------------*/
//-----------------------------------------------------------------------------
//ISR
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
  
  //HW_Error_Handle(1);
  
  if(g_eCurrentADC_Mode == ADC_MAN_CH_TRF)
  {
    if(hadc->Instance == ADC1)
    {
#if 0
      TIM3->CNT = 0;
      TIM3->BDTR &= ~(TIM_BDTR_MOE);
      TIM3->CR1 &= ~(TIM_CR1_CEN);
#endif
      
      HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
      HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
      
      TIM3->CNT = 0;
      
      //g_tADC_State = staADC_COMPLETE;
      g_bIsDmaConvCplt = 1;
    }
  }
}

//----------------------------------------------------------------------------

/**
  * @brief   ADC �Ŵ��� �ʱ�ȭ (�ý��� ���� �� 1ȸ ȣ��) 
  * @param  
  * @param   
  * @retval
  */
void IDDD_ADC_Manager_Init(void)
{
  g_eCurrentADC_Mode = ADC_MAN_CH_NONE;
  g_eADC_State = ADC_STATE_IDLE;
  g_bIsDmaConvCplt = 0;
  
  IDDD_TRF_ADC_Init(&hadc1);
}

/**
  * @brief  ������ ä���� ADC ���� ���� ������� �о�� 
  * @param  channel : �о�� ä�� (�׻� ADC_MAN_CH_BAT): 
  * @param  p_adc_value : ����� ������ ������: 
  * @retval 0: ����, �� ��: ����
  */
int32_t IDDD_ADC_Manager_Start_Polling(void)
{
  int32_t i32Check = ADC_MAN_SUCCESS;
  
  //g_eADC_State�� ADC_STATE_IDLE�� �ƴϸ� ADC_MAN_BUSY ���� 
  //__disable_irq();
  if (g_eADC_State != ADC_STATE_IDLE)
  {
    //__enable_irq();
    return ADC_MAN_BUSY;
  }
  
  //g_eADC_State = ADC_STATE_CONVERTING;
  //__enable_irq();
  
#if 0  
  if(g_eCurrentADC_Mode != ADC_MAN_CH_BAT)
  {
    i32Check = IDDD_BAT_ADC_Init(&hadc1);
    if(i32Check != ADC_MAN_SUCCESS)
    {
      g_eADC_State = ADC_STATE_IDLE;
      return i32Check;
    }
    
    __disable_irq();
    g_eCurrentADC_Mode = ADC_MAN_CH_BAT;
    __enable_irq();
  }
#endif
  
  i32Check = IDDD_BAT_ADC_Init(&hadc1);
  if(i32Check != ADC_MAN_SUCCESS)
  {
    //g_eADC_State = ADC_STATE_IDLE;
    return i32Check;
  }
  
  
  i32Check = HAL_ADC_Start(&hadc1);
  if(i32Check)
  {
    //g_eADC_State = ADC_STATE_IDLE;
   return i32Check;
  }
  
  __disable_irq();
  g_eADC_State = ADC_STATE_CONVERTING;
  g_eCurrentADC_Mode = ADC_MAN_CH_BAT;
  __enable_irq();
  
  return i32Check;
  
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_ADC_Manager_Get_Polling_Result(uint32_t* p_adc_value)
{
  if(p_adc_value == NULL) return ADC_MAN_SYSTEM_ERR;
  
  if (g_eADC_State != ADC_STATE_CONVERTING || g_eCurrentADC_Mode != ADC_MAN_CH_BAT)
  {
    return ADC_MAN_SYSTEM_ERR;
  }
  
  if (hadc1.Instance->ISR & ADC_FLAG_EOC)
  {
    *p_adc_value = HAL_ADC_GetValue(&hadc1);
    
    
    HAL_ADC_DeInit(&hadc1);
    
    __disable_irq();
    g_eADC_State = ADC_STATE_IDLE;
    g_eCurrentADC_Mode = ADC_MAN_CH_NONE;
    __enable_irq();
    
    return ADC_MAN_SUCCESS;
  }
  
  return ADC_MAN_NOT_READY;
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
int32_t IDDD_ADC_Manager_Start_DMA(uint32_t* p_data, uint32_t length)
{
  int32_t i32Check = ADC_MAN_SUCCESS;
  
  if(p_data == NULL || length == 0) return ADC_MAN_SYSTEM_ERR;
  
  //__disable_irq();
  if (g_eADC_State != ADC_STATE_IDLE)
  {
    //__enable_irq();
    return ADC_MAN_BUSY;
  }
  
#if 0  

  __disable_irq();
  g_bIsDmaConvCplt = 0;
  __enable_irq();
  
  //if (g_eCurrentADC_Mode != ADC_MAN_CH_TRF)
  if(1)
  {
    i32Check = IDDD_TRF_ADC_Init(&hadc1);
    if(i32Check)
    {
      __disable_irq();
      g_eADC_State = ADC_STATE_IDLE;
      __enable_irq();
      
      return i32Check;
    }
    
    __disable_irq();
    g_eCurrentADC_Mode = ADC_MAN_CH_TRF;
    __enable_irq();
    
  }
#endif  
  
  i32Check = IDDD_TRF_ADC_Init(&hadc1);
  if(i32Check)
  {
    //g_eADC_State = ADC_STATE_IDLE;
    return i32Check;
  }
  
  i32Check = HAL_ADC_Start_DMA(&hadc1, p_data, length);
  if(i32Check)
  {
    //__disable_irq();
    // g_eADC_State = ADC_STATE_IDLE;
    // __enable_irq();
     return i32Check;
  }
  
  __disable_irq();
  g_eADC_State = ADC_STATE_CONVERTING;
  g_eCurrentADC_Mode = ADC_MAN_CH_TRF;
  g_bIsDmaConvCplt = 0;
  __enable_irq();
  
  return i32Check;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_ADC_Manager_Start_DMA_NonInitRun(uint32_t* p_data, uint32_t length)
{
  int32_t i32Check = ADC_MAN_SUCCESS;
  
  if(p_data == NULL || length == 0) return ADC_MAN_SYSTEM_ERR;
  
  //__disable_irq();
  if (g_eADC_State != ADC_STATE_IDLE)
  {
    //__enable_irq();
    return ADC_MAN_BUSY;
  }
    
  i32Check = HAL_ADC_Start_DMA(&hadc1, p_data, length);
  if(i32Check)
  {
    //__disable_irq();
    // g_eADC_State = ADC_STATE_IDLE;
    // __enable_irq();
     return i32Check;
  }
  
  __disable_irq();
  g_eADC_State = ADC_STATE_CONVERTING;
  g_eCurrentADC_Mode = ADC_MAN_CH_TRF;
  g_bIsDmaConvCplt = 0;
  __enable_irq();
  
  return i32Check;
}




/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_ADC_Manager_Check_DMA_Complete(void)
{
  if(g_eADC_State != ADC_STATE_CONVERTING || g_eCurrentADC_Mode != ADC_MAN_CH_TRF)
  {
    return ADC_MAN_SYSTEM_ERR;
  }
  
  if(g_bIsDmaConvCplt)
  {
    HAL_ADC_Stop_DMA(&hadc1);
    
    //HAL_ADC_DeInit(&hadc1);
    
    __disable_irq();
    g_eADC_State = ADC_STATE_IDLE;
    g_eCurrentADC_Mode = ADC_MAN_CH_NONE;
    __enable_irq();
    
    return ADC_MAN_SUCCESS;
  }
  
  return ADC_MAN_NOT_READY;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
IDDD_ADC_State_t IDDD_ADC_Manager_Get_State(void)
{
  return g_eADC_State;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */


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
  
  // 채널 4(PA0) 설정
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
  pHL_ADC->Init.SamplingTimeCommon1 = ADC_SAMPLETIME_3CYCLES_5;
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
    //HW_Error_Handle(1);
    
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
