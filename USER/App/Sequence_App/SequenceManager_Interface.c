
/**
  ******************************************************************************
  * @file           : 
  * @brief          : 
  ******************************************************************************
  * 0 to 10 are reserved with special registers.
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
#include "SequenceManager_Interface.h"

//HW

//Handle 

//
#include "SequenceManager_App.h"
  
/* Const --------------------------------------------------------------------- */

//Other


/* Extern --------------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/

//OS

//Normal

/* Private function prototypes -----------------------------------------------*/

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SequenceManager_Interface_Init(void)
{
  
  Sequence_App_Init();
  
  return 0;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SequenceManager_SendCmd(SequenceCmdType_t cmdtype, SqParam_t *p_tData)
{
  SqManCmd_t tSendData;
    
  tSendData.cmdType = cmdtype;
  
  if(p_tData != NULL)
  {
    tSendData.payload.ParamData = *p_tData;
  }
  else
  {
    tSendData.payload.ParamData.tIndex = RESULT_INDEX_MAX;
  }
  
  return Sequence_Cmd_Put(&tSendData);
}

//------------------------------------------------------------------------------

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void Sequence_Manager_Run(void)
{
  Sq_Manager_Task();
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



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
