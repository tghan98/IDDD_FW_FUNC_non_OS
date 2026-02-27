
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
#include "IDDD_TRF.h"

//HW
//#include "PP_BD_v2_0_HW.h"

//Define 



/* Extern --------------------------------------------------------------------*/
extern TIM_HandleTypeDef htim3;


/* Private variables ---------------------------------------------------------*/

//Normal Var
static void * gp_vTimer_HAL_Drv;

/* Private function prototypes -----------------------------------------------*/



//Macro Function



/*Function -------------------------------------------------------------------*/

//----------------------------------------------------------------------------

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_TRF_Timer_Config(TIM_HandleTypeDef *p_Timer_HAL_Drv, uint32_t dwLED_ON_Time_us, 
                              uint32_t dwPD_ADC_Scan_Time_us)
{

}

#if 0
int32_t IDDD_TRF_Timer_Config(void *p_Timer_HAL_Drv, uint32_t dwLED_ON_Time_us, 
                              uint32_t dwPD_ADC_Scan_Time_us)
{
  TIM_HandleTypeDef *p_HAL_Time;
  
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  
  int32_t dwCheck = 0;
  
  if(p_Timer_HAL_Drv == NULL) return IDDD_TRF_SYSTEM_ERR;
  
  gp_vTimer_HAL_Drv = p_Timer_HAL_Drv;
  p_HAL_Time = p_Timer_HAL_Drv;
  
  p_HAL_Time->Instance = TIM3;
  p_HAL_Time->Init.Prescaler = 55;
  p_HAL_Time->Init.CounterMode = TIM_COUNTERMODE_UP;
  p_HAL_Time->Init.Period = 9999;
  p_HAL_Time->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  p_HAL_Time->Init.RepetitionCounter = 0;
  p_HAL_Time->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  dwCheck = HAL_TIM_Base_Init(p_HAL_Time);
  if(dwCheck) return dwCheck;
    
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  dwCheck = HAL_TIM_ConfigClockSource(p_HAL_Time, &sClockSourceConfig);
  if(dwCheck) return dwCheck;
  
  dwCheck = HAL_TIM_PWM_Init(p_HAL_Time);
  if(dwCheck) return dwCheck;
  
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  dwCheck = HAL_TIMEx_MasterConfigSynchronization(p_HAL_Time, &sMasterConfig);
  if(dwCheck) return dwCheck;
  
  //PWM CH1 Init
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = dwLED_ON_Time_us;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_LOW;
  sConfigOC.OCNPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_SET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  dwCheck = HAL_TIM_PWM_ConfigChannel(p_HAL_Time, &sConfigOC, TIM_CHANNEL_1);
  if(dwCheck) return dwCheck;
  
  //PWM CH2 Init
  sConfigOC.Pulse = dwPD_ADC_Scan_Time_us;
  dwCheck = HAL_TIM_PWM_ConfigChannel(p_HAL_Time, &sConfigOC, TIM_CHANNEL_2);
  if(dwCheck) return dwCheck;
  
  HAL_TIM_MspPostInit(p_HAL_Time);
  
  return dwCheck;
}
#endif


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_TRF_PWM_Start(void)
{
#if 0  
  TIM_HandleTypeDef *p_HAL_Time;
  
  if(gp_vTimer_HAL_Drv == NULL) return IDDD_TRF_SYSTEM_ERR;
  
  p_HAL_Time = gp_vTimer_HAL_Drv;
  
  p_HAL_Time->Instance->CNT = 0;
  
  __HAL_TIM_MOE_ENABLE(p_HAL_Time);
  __HAL_TIM_ENABLE(p_HAL_Time);
#endif  
  
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  //HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  //HAL_TIM_Base_Start(&htim3);
  
  return 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_TRF_PWM_Stop(void)
{
#if 0  
  TIM_HandleTypeDef *p_HAL_Time;
  
  if(gp_vTimer_HAL_Drv == NULL) return IDDD_TRF_SYSTEM_ERR;
  p_HAL_Time = gp_vTimer_HAL_Drv;
  
  p_HAL_Time->Instance->CNT = 0;
  p_HAL_Time->Instance->BDTR &= ~(TIM_BDTR_MOE);
  p_HAL_Time->Instance->CR1 &= ~(TIM_CR1_CEN);  
#endif
  
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
    
    TIM3->CNT = 0;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t IDDD_TRF_PWM_Channel_Enanle(void)
{
  TIM_HandleTypeDef *p_HAL_Time;
  
  if(gp_vTimer_HAL_Drv == NULL) return IDDD_TRF_SYSTEM_ERR;
  p_HAL_Time = gp_vTimer_HAL_Drv;

  TIM_CCxChannelCmd(p_HAL_Time->Instance, TIM_CHANNEL_1, TIM_CCx_ENABLE);
  TIM_CCxChannelCmd(p_HAL_Time->Instance, TIM_CHANNEL_2, TIM_CCx_ENABLE);
  
  return 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
