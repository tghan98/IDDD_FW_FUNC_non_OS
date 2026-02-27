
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
#include "MainCom_Interface.h"

//HW

//Interface & Handle

#include "MainCom_App.h"

//-----------------------------------------------------------------------------
//define 

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/



/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void MainCom_If_Init(void)
{
  MainCom_App_Init();
}
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void MainCom_Run(void)
{
#if 1
  MainCom_App_Task();
#endif
  
#if 0
  Main_Com_Task_Test();
#endif

  
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
//-----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None pdTRUE 
  */
int32_t MainCom_If_Print(uint8_t *p_uStr, uint32_t dwLen)
{
  return MainCom_ExternUse_PrintOut(p_uStr, dwLen);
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

//----------------------------------------------------------------------------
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
