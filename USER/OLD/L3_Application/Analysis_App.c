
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
#include "Analysis_App.h"

#include <stdlib.h>

//HW
#include "IDDD_LED_CTRL_Drv.h"
#include "IDDD_TRF_Timer_CTRL.h"
#include "IDDD_PD_Select.h"
#include "IDDD_ADC_Manager.h"

//Handle 
  
/* Const --------------------------------------------------------------------- */

//OS
#define ANALYSIS_CMD_QUE_SZ             10
#define ANALYSIS_OVER_SCAN_CNT          5
//Other

#define ANALYSIS_ERR                    hsGlobalErrorBlocking_2nd

/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS
// --- 내부 전용(static) 전용 변수 ---
static QueueHandle_t g_analysis_cmd_queue = NULL;
static QueueHandle_t g_analysis_receive_queue = NULL;

static TaskHandle_t  g_analysis_task_handle = NULL;

//Normal
uint32_t g_analysis_scan_data_buf[ANALYSIS_SCAN_DATA_MAX + ANALYSIS_OVER_SCAN_CNT];


/* Private function prototypes -----------------------------------------------*/
static void Analysis_App_Task(void *p_vParam);

static int32_t Analysis_App_CmdRun(AnalysisCmd_t *p_Cmd);

static int32_t Analysis_Single_Scan_Trf_Run(uint32_t dwScanCnt, uint32_t dwOPT_Ch, 
       uint32_t dwLED_ON_Tim, uint32_t dwADC_Trigger_Tim, uint32_t dwLEDCurrent);

int compare(const void* a,const void* b);
/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  태스크와 큐를 생성합니다. L2 인터페이스에서 호출  
  * @param  priority: 생성할 태스크의 우선순위, stack_size_words: 태스크에 할당할 스택 크기 (워드 단위): 
  * @param  line: 
  * @retval 0: 성공, 그 외: 실패
  */
int32_t Analy_App_CreateTask(uint32_t priority, uint16_t stack_size_words)
{
  BaseType_t status;
  
  g_analysis_cmd_queue = xQueueCreate(ANALYSIS_CMD_QUE_SZ, sizeof(AnalysisCmd_t));
  if(g_analysis_cmd_queue == NULL) return -1;
  g_analysis_receive_queue = xQueueCreate(ANALYSIS_CMD_QUE_SZ, sizeof(AnalysisCmd_t));
  if(g_analysis_receive_queue == NULL) return -2;
  
  status = xTaskCreate(Analysis_App_Task, "AnalysisApp", stack_size_words, 
                                  NULL, priority, &g_analysis_task_handle);
  if(status != pdPASS) return -3;
  
  return 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
QueueHandle_t Analy_App_RunCmd_GetQueueHandle(void)
{
  return g_analysis_cmd_queue;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
QueueHandle_t Analy_App_ReceiveCmd_GetQueueHandle(void)
{
  return g_analysis_receive_queue;
}

//--------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void Analysis_App_Task(void *p_vParam)
{
  int32_t dwCheck;
  AnalysisCmd_t RunCmd;
  
  IDDD_PD_ADC_Channel_Select(OPT_PD_ADC_CH_REG);
  IDDD_LED_Channel_Select(OPT_LED_CH_OFF);
  
  for(;;)
  {
    if(xQueueReceive(g_analysis_cmd_queue, &RunCmd, portMAX_DELAY) == pdPASS)
    {
      dwCheck = Analysis_App_CmdRun(&RunCmd);
      if(dwCheck)
      {
        //Error Code ANALYSIS_QUE_FULL
        if(dwCheck != ANALYSIS_QUE_FULL) ANALYSIS_ERR(dwCheck);
        
      }//if()
    
    }//if()
  
  }//for()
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
static int32_t Analysis_App_CmdRun(AnalysisCmd_t *p_Cmd)
{
  int32_t dwCheck = 0, dwCnt, dwCntMax;
  BaseType_t xToken;
  
  switch(p_Cmd->tCmdType)
  {
  case AnalysisCmd_Single_Run:
    
    dwCheck = Analysis_Single_Scan_Trf_Run(p_Cmd->payload.ResourcesData.wScanCnt, 
        p_Cmd->payload.ResourcesData.dwOPT_CH, p_Cmd->payload.ResourcesData.wLED_ON_Time,
        p_Cmd->payload.ResourcesData.wADC_Trigger_Time, p_Cmd->payload.ResourcesData.wLED_Current);
    if(dwCheck == 0)
    {
      dwCntMax = p_Cmd->payload.ResourcesData.wScanCnt;
      p_Cmd->payload.ReceiveData.dwOPT_CH = p_Cmd->payload.ResourcesData.dwOPT_CH;
      for(dwCnt = 0; dwCnt < dwCntMax ; dwCnt++)
      {
        p_Cmd->payload.ReceiveData.dwScanDataBuf[dwCnt] = g_analysis_scan_data_buf[dwCnt];
      }
      
      xToken = xQueueSend(g_analysis_receive_queue, p_Cmd, 0);
      if(xToken != pdPASS) return ANALYSIS_QUE_FULL;
      
    }
    
    
    break;
    
  default:
    break;
  }
  
  return dwCheck;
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
static int32_t Analysis_Single_Scan_Trf_Run(uint32_t dwScanCnt, uint32_t dwOPT_Ch, 
       uint32_t dwLED_ON_Tim, uint32_t dwADC_Trigger_Tim, uint32_t dwLEDCurrent)
{
  int32_t dwCheck = 0, dwCnt;
  uint32_t *p_dwData;
  
  for(dwCnt = 0; dwCnt < (ANALYSIS_SCAN_DATA_MAX + ANALYSIS_OVER_SCAN_CNT) ; dwCnt++)
  {
    g_analysis_scan_data_buf[dwCnt] = 0;
  }
  
  if(dwScanCnt > ANALYSIS_SCAN_DATA_MAX) dwScanCnt = ANALYSIS_SCAN_DATA_MAX;
  
  dwCheck = IDDD_TRF_Timer_Config(dwLED_ON_Tim, dwADC_Trigger_Tim);
  if(dwCheck) return dwCheck;
  
  dwCheck = IDDD_LED_Current_Set(dwLEDCurrent);
  if(dwCheck) return dwCheck;
  
  IDDD_LED_Channel_Select(dwOPT_Ch);
  IDDD_PD_ADC_Channel_Select(dwOPT_Ch);
  
  dwCheck = IDDD_ADC_Manager_Read_DMA(ADC_MAN_CH_TRF, g_analysis_scan_data_buf, 
                                      (dwScanCnt + ANALYSIS_OVER_SCAN_CNT) );
  
  if(dwCheck) return dwCheck;
  
  IDDD_TRF_PWM_Stop();
  
  IDDD_LED_Channel_Select(OPT_LED_CH_OFF);
  IDDD_PD_ADC_Channel_Select(OPT_PD_ADC_CH_REG);
  
  qsort(g_analysis_scan_data_buf, (dwScanCnt + ANALYSIS_OVER_SCAN_CNT), sizeof(uint32_t), compare);
  
  // 정렬된 데이터에서 최소값 3개, 최대값 2개를 제외하여 이상치를 제거
  p_dwData = &g_analysis_scan_data_buf[3];
  
  for(dwCnt = 0; dwCnt < dwScanCnt ; dwCnt++)
  {
    g_analysis_scan_data_buf[dwCnt] = p_dwData[dwCnt];
  }
  
  return dwCheck;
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
int compare(const void* a,const void* b)
{
  //return ( *((uint32_t *)a) - *((uint32_t *)b) );
  uint32_t val_a = *(const uint32_t*)a;
  uint32_t val_b = *(const uint32_t*)b;
  
  if (val_a < val_b) return -1;
  if (val_a > val_b) return 1;
  
  return 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
