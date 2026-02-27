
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
#include "SystemControl_Interface.h"

//HW

//Handle 

//App
#include "SystemControl_App.h"

/* Const --------------------------------------------------------------------- */

//OS

//Other

/* Extern --------------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/

//OS
static QueueHandle_t g_system_control_if_queue_handle = NULL;

//Normal

/* Private function prototypes -----------------------------------------------*/


/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/


/**
  * @brief  SystemControl 시스템을 초기화합니다. (내부적으로 L3 태스크를 생성) 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Interface_Init(void)
{
  if (SystemControl_App_CreateTask(SYS_CTRL_APP_PRIO, SYS_CTRL_APP_MEM) != 0) return -1;
  
  g_system_control_if_queue_handle = SysCTRL_App_GetQueueHandle();
  if(g_system_control_if_queue_handle == NULL) return -2;
  
  return 0;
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
int32_t SystemControl_Cmd_PowerOff(uint32_t *p_dwPowerOffData)
{
  BaseType_t xToken;
  int32_t dwCheck = 0;
  SystemControlCmd_t tSendData;
  
  if(g_system_control_if_queue_handle == NULL) return -1;
  
  tSendData.cmdType = SYS_CMD_AUTO_POWER_OFF;
  tSendData.payload.p_dwPowerOffData = p_dwPowerOffData;
  
  xToken = xQueueSend(g_system_control_if_queue_handle, &tSendData, 0);
  if(xToken != pdPASS) return SYS_CTRL_QUE_FULL;
  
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
