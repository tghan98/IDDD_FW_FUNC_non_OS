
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
#include "Analysis_Interface.h"

//HW

//Interface & Handle

//App
#include "Analysis_App.h" // L3 App의 함수를 호출하기 위해 포함


//-----------------------------------------------------------------------------
//define 

//OS Config
QueueHandle_t g_analy_if_run_cmd_que_handle;
QueueHandle_t g_analy_if_receive_cmd_que_handle;

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS Val
// L2 인터페이스가 내부적으로 저장할 L3 큐 핸들

/* Private function prototypes -----------------------------------------------*/

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Analysis_Interface_Init(void)
{
  int32_t dwCheck = 0;
  
  if( Analy_App_CreateTask(ANALY_APP_PRIO, ANALY_APP_MEM) != 0) return (-1);
  
  g_analy_if_run_cmd_que_handle = Analy_App_RunCmd_GetQueueHandle();
  if(g_analy_if_run_cmd_que_handle == NULL) return (-2);
  
  g_analy_if_receive_cmd_que_handle = Analy_App_ReceiveCmd_GetQueueHandle();
  if(g_analy_if_receive_cmd_que_handle == NULL) return (-3);
  
  return dwCheck;
}


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Analysis_Single_Run(uint32_t dwOPT_CH, uint16_t wScanCnt, uint16_t wLED_ON_Time,
                            uint16_t wADC_Trigger_Time, uint16_t wLED_Current)
{
  AnalysisCmd_t Cmd;
  BaseType_t xToken;
  
  if(g_analy_if_run_cmd_que_handle == NULL) return -1;
  
  Cmd.tCmdType = AnalysisCmd_Single_Run;
  
  Cmd.payload.ResourcesData.dwOPT_CH = dwOPT_CH;
  Cmd.payload.ResourcesData.wScanCnt = wScanCnt;
  Cmd.payload.ResourcesData.wLED_ON_Time = wLED_ON_Time;
  Cmd.payload.ResourcesData.wADC_Trigger_Time = wADC_Trigger_Time;
  Cmd.payload.ResourcesData.wLED_Current = wLED_Current;
  
  xToken = xQueueSend(g_analy_if_run_cmd_que_handle, &Cmd, 0);
  if(xToken != pdPASS) return ANALYSIS_QUE_FULL;
  
  return 0;
}


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Analysis_All_Run(uint16_t wScanCnt, uint16_t wLED_ON_Time,
                            uint16_t wADC_Trigger_Time, uint16_t wLED_Current)
{
  AnalysisCmd_t Cmd;
  BaseType_t xToken;
  
  if(g_analy_if_run_cmd_que_handle == NULL) return -1;
  
  Cmd.tCmdType = AnalysisCmd_All_Run;
  
  //Cmd.payload.ResourcesData.dwOPT_CH = dwOPT_CH;
  Cmd.payload.ResourcesData.wScanCnt = wScanCnt;
  Cmd.payload.ResourcesData.wLED_ON_Time = wLED_ON_Time;
  Cmd.payload.ResourcesData.wADC_Trigger_Time = wADC_Trigger_Time;
  Cmd.payload.ResourcesData.wLED_Current = wLED_Current;
  
  xToken = xQueueSend(g_analy_if_run_cmd_que_handle, &Cmd, 0);
  if(xToken != pdPASS) return ANALYSIS_QUE_FULL;
  
  return 0;
}


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Analysis_Receive_ScanData(uint32_t *p_dwOPT_Ch, uint32_t dwReadCnt, 
                                  uint32_t *p_dwReadMemBlock)
{
  BaseType_t xToken;
  AnalysisCmd_t Cmd;
  uint32_t dwCnt;
  
  if(g_analy_if_receive_cmd_que_handle == NULL) return -1;
  
  xToken = xQueueReceive(g_analy_if_receive_cmd_que_handle, &Cmd, 0);
  if(xToken != pdPASS) return ANALYSIS_QUE_EMPTY;
  
  if(dwReadCnt >= ANALYSIS_SCAN_DATA_MAX) dwReadCnt = ANALYSIS_SCAN_DATA_MAX;
  
  *p_dwOPT_Ch = Cmd.payload.ReceiveData.dwOPT_CH;
  
  for(dwCnt = 0; dwCnt < dwReadCnt; dwCnt++)
  {
    p_dwReadMemBlock[dwCnt] = Cmd.payload.ReceiveData.dwScanDataBuf[dwCnt];
  }
  
  return 0;
}

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
