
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
#include "IDDD_PD_Select.h"

//HW
//#include "PP_BD_v2_0_HW.h"

//Define 

/* Extern --------------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/

//OS Var


//Normal Var

/* Private function prototypes -----------------------------------------------*/



//Macro Function


/*Function -------------------------------------------------------------------*/
//-----------------------------------------------------------------------------
//ISR

//----------------------------------------------------------------------------
//Normal


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void IDDD_PD_ADC_Channel_Select(uint32_t dwCH)
{
  if(dwCH >= OPT_PD_ADC_CH_REG) dwCH = OPT_PD_ADC_CH_REG;
  
  switch(dwCH)
  {
  case OPT_PD_ADC_CH1:
    
    OPT_PD_SEL1_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL3_Pin;
    
    break;
  case OPT_PD_ADC_CH2:

    OPT_PD_SEL1_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL3_Pin;

    break;
  case OPT_PD_ADC_CH3:

    OPT_PD_SEL1_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL3_Pin;

    break;
  case OPT_PD_ADC_CH4:

    OPT_PD_SEL1_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL3_Pin;

    break;
  case OPT_PD_ADC_CH5:

    OPT_PD_SEL1_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL3_Pin;

    break;
  case OPT_PD_ADC_CH6:

    OPT_PD_SEL1_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL3_Pin;

    break;
  case OPT_PD_ADC_CH7:

    OPT_PD_SEL1_GPIO_Port->BRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL3_Pin;

    break;
  default:

    OPT_PD_SEL1_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL1_Pin;
    OPT_PD_SEL2_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL2_Pin;
    OPT_PD_SEL3_GPIO_Port->BSRR = (uint32_t)OPT_PD_SEL3_Pin;

    break;
  }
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
