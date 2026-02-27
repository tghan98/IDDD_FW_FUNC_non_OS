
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

//OS
static QueueHandle_t g_sq_man_if_queue_handle = NULL;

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
  if( SQ_App_CreateTask(SQ_MAN_APP_PRIO, SQ_MAN_APP_MEM) != 0) return -1; 
  
  g_sq_man_if_queue_handle = SQ_App_GetQueueHandle();
  if(g_sq_man_if_queue_handle == NULL) return -2;
  
  
  return 0;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SequenceManager_SendCmd(SequenceCmdType_t cmdtype, uint32_t *p_dwData)
{
  BaseType_t xToken;
  int32_t dwCheck = 0, dwCnt;
  SqManCmd_t tSendData;
  
  if(g_sq_man_if_queue_handle == NULL) return -1;
  
  tSendData.cmdType = cmdtype;
  
  for(dwCnt = 0; dwCnt < 4; dwCnt++)
  {
    tSendData.payload.ParamData.dwData[dwCnt] = p_dwData[dwCnt];
  }
  
  xToken = xQueueSend(g_sq_man_if_queue_handle, &tSendData, 0);
  if(xToken != pdPASS) return SQ_QUE_FULL;
  
  return dwCheck;
}

//------------------------------------------------------------------------------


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
