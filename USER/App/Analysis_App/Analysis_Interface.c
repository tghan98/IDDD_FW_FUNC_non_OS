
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
  
  Analy_App_init();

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
  
  Cmd.tCmdType = AnalysisCmd_Single_Run;
  
  Cmd.payload.ResourcesData.dwOPT_CH = dwOPT_CH;
  Cmd.payload.ResourcesData.wScanCnt = wScanCnt;
  Cmd.payload.ResourcesData.wLED_ON_Time = wLED_ON_Time;
  Cmd.payload.ResourcesData.wADC_Trigger_Time = wADC_Trigger_Time;
  Cmd.payload.ResourcesData.wLED_Current = wLED_Current;
    
  // xQueueSend 대신 직접 구현하신 Analysis_Cmd_Put 함수를 사용
  return Analysis_Cmd_Put(&Cmd);
}

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Analysis_Receive_ScanData(uint32_t *p_dwOPT_Ch, uint32_t* p_dwReadCnt, 
                                  uint32_t *p_dwReadMemBlock)
{
  AnalysisCmd_t Cmd;
  uint32_t dwCnt;
  int32_t dwCheck = 0;
  
  // xQueueReceive 대신 직접 구현하신 Analysis_Receive_Get 함수를 사용
  dwCheck = Analysis_Receive_Get(&Cmd);
  if(dwCheck) return dwCheck;
  
  //if(dwReadCnt >= ANALYSIS_SCAN_DATA_MAX) dwReadCnt = ANALYSIS_SCAN_DATA_MAX;
  
  *p_dwOPT_Ch = Cmd.payload.ReceiveData.dwOPT_CH;
  *p_dwReadCnt = Cmd.payload.ReceiveData.dwDataCnt;

  for(dwCnt = 0; dwCnt < *p_dwReadCnt; dwCnt++)
  {
    p_dwReadMemBlock[dwCnt] = Cmd.payload.ReceiveData.dwScanDataBuf[dwCnt];
  }
  
  return ANALYSIS_SUCCESS;
}

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
void Analysis_Run(void)
{
  Analy_App_Task();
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



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
