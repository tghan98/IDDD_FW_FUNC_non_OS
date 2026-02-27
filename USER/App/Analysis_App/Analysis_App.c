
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
#include <string.h> 

//HW
#include "User_HAL_Drv.h"
#include "IDDD_TRF.h"
#include "IDDD_ADC_Manager.h"

//Handle 
#include "SystemControl_Interface.h"


/* Const --------------------------------------------------------------------- */

#define ANALYSIS_CMD_QUE_SZ             10
#define ANALYSIS_OVER_SCAN_CNT          6
#define ANALYSIS_TRASH_DATA_CNT         3 // 버리는 데이터 개수 정의
#define ANALYSIS_APP_ERR                HW_Error_Analysis


//Typedef
typedef struct
{
  AnalysisCmd_t tCmdBuf[ANALYSIS_CMD_QUE_SZ];

  uint32_t dwCircHead;
  uint32_t dwCircTail;
  uint32_t dwQueCnt;
  
}Anlysis_App_Que_t;


/* Extern --------------------------------------------------------------------*/
extern TIM_HandleTypeDef htim3;


/* Private variables ---------------------------------------------------------*/

//Normal

static Analysis_App_State_t g_eAnalysisState;

static uint32_t g_analysis_scan_data_buf[30];

static Anlysis_App_Que_t g_tAnalysisCmdQueHandle;
static Anlysis_App_Que_t g_tAnalysisReceiveHandle;


/* Private function prototypes -----------------------------------------------*/


static void Analysis_Que_Init(void);

static int32_t AnalySis_Single_Scan_Start(Analysis_RunCmd_ResourcesData_t *p_ResourcesData);
static int32_t AnalySis_Single_Scan_CheckComplete(Analysis_RunCmd_ResourcesData_t *p_ResourcesData,
                                                  Analysis_RunCmd_ReceiveData_t   *p_ReceiveData);


int compare(const void* a,const void* b);

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  태스크와 큐를 생성합니다. L2 인터페이스에서 호출  
  * @param  priority: 생성할 태스크의 우선순위, stack_size_words: 태스크에 할당할 스택 크기 (워드 단위): 
  * @param  line: 
  * @retval 0: 성공, 그 외: 실패
  */
int32_t Analy_App_init(void)
{
  int32_t dwCheck = 0;
  
  Analysis_Que_Init();
  
  IDDD_ADC_Manager_Init();
  
  g_eAnalysisState = ANALY_STATE_INIT;
  
  return dwCheck;
}


//--------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Analy_App_Task(void)
{
  int32_t dwCheck = ANALYSIS_QUE_EMPTY;
  AnalysisCmd_t tRunCmd;
  static Analysis_RunCmd_ResourcesData_t tResourcesData;
  Analysis_RunCmd_ReceiveData_t tReceiveData = {0};
  
  switch(g_eAnalysisState)
  {
  case ANALY_STATE_INIT:
    
    g_eAnalysisState = ANALY_STATE_CMD_WAIT;
    //IDDD_ADC_Manager_Init();
    
    break;
    
  case ANALY_STATE_CMD_WAIT:
    
    dwCheck = Analysis_Cmd_Get(&tRunCmd);
    if(dwCheck == ANALYSIS_SUCCESS)
    {
      if(tRunCmd.tCmdType == AnalysisCmd_Single_Run)
      {
        //ANALYSIS_APP_ERR(1);
        tResourcesData = tRunCmd.payload.ResourcesData;
        g_eAnalysisState = ANALY_STATE_SINGLE_SCAN_START;
      }
    }
    
    break;
    
  case ANALY_STATE_SINGLE_SCAN_START:
    
    dwCheck = AnalySis_Single_Scan_Start(&tResourcesData);
    if(dwCheck == ANALYSIS_SUCCESS)
    {
       //ANALYSIS_APP_ERR(1);
       g_eAnalysisState = ANALY_STATE_SINGLE_SCAN_WAIT; // 대기 상태로 변경
    }
    if(dwCheck != ANALYSIS_BUSY)
    {
      //Error code
      ANALYSIS_APP_ERR(dwCheck);
      g_eAnalysisState = ANALY_STATE_CMD_WAIT;
    }
    
    break;
    
  case ANALY_STATE_SINGLE_SCAN_WAIT:
    
    //ANALYSIS_APP_ERR(1);
    
    dwCheck = AnalySis_Single_Scan_CheckComplete(&tResourcesData, &tReceiveData);
    if(dwCheck == ANALYSIS_SUCCESS)
    {
      //ANALYSIS_APP_ERR(1);
      // 성공 시 결과 Put 및 상태 변경
      tRunCmd.tCmdType = AnalysisReceiveCmd_Single_Complete;
      tRunCmd.payload.ReceiveData = tReceiveData;
      
      Analysis_Receive_Put(&tRunCmd);
      g_eAnalysisState = ANALY_STATE_CMD_WAIT;
    }
    else if(dwCheck != ANALYSIS_BUSY)
    {
      // 에러 처리
      ANALYSIS_APP_ERR(dwCheck);
      g_eAnalysisState = ANALY_STATE_CMD_WAIT;
    }
    
    // ANALYSIS_BUSY 상태이면 다음 Task 주기에서 다시 체크
    
    break;
    
  default:
    
    //No ACT.
    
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

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t AnalySis_Single_Scan_Start(Analysis_RunCmd_ResourcesData_t *p_ResourcesData)
{
  int32_t dwCheck = ANALYSIS_BUSY;
  IDDD_ADC_State_t ADC_State;
  //uint32_t dwCnt;
  
  if(p_ResourcesData == NULL) return ANALYSIS_SYSTEM_ERR;
  
  ADC_State = IDDD_ADC_Manager_Get_State();
  if(ADC_State == ADC_STATE_IDLE)
  {
    
    //for(dwCnt = 0; dwCnt < (ANALYSIS_SCAN_DATA_MAX + ANALYSIS_OVER_SCAN_CNT) ; dwCnt++)
    //{
    //  g_analysis_scan_data_buf[dwCnt] = 0;
    //}
    memset(g_analysis_scan_data_buf, 0, sizeof(g_analysis_scan_data_buf));
    
    
    if(p_ResourcesData->wScanCnt > ANALYSIS_SCAN_DATA_MAX) p_ResourcesData->wScanCnt = ANALYSIS_SCAN_DATA_MAX;
    if(p_ResourcesData->wScanCnt == 0) p_ResourcesData->wScanCnt = 1;
    if(p_ResourcesData->wADC_Trigger_Time == 0) p_ResourcesData->wADC_Trigger_Time = 5;
    
    p_ResourcesData->dwOPT_CH = 0;
    
    
    dwCheck = IDDD_TRF_Timer_Config(&htim3, p_ResourcesData->wLED_ON_Time, p_ResourcesData->wADC_Trigger_Time);
    if(dwCheck) return dwCheck;
    
    //IDDD_TRF_PWM_Channel_Enanle();
    //IDDD_TRF_PWM_Start();
    
    dwCheck = IDDD_LED_Current_Set(p_ResourcesData->wLED_Current);
    if(dwCheck) return dwCheck;
    
    IDDD_LED_Channel_Select(p_ResourcesData->dwOPT_CH);
    IDDD_PD_ADC_Channel_Select(p_ResourcesData->dwOPT_CH);
    
    //IDDD_TRF_PWM_Start();
    
    //dwCheck = IDDD_ADC_Manager_Start_DMA(g_analysis_scan_data_buf, 
    //(p_ResourcesData->wScanCnt + ANALYSIS_OVER_SCAN_CNT));
    //if(dwCheck) return dwCheck;
    //dwCheck = IDDD_ADC_Manager_Start_DMA_NonInitRun(g_analysis_scan_data_buf, 10);
    //if(dwCheck) return dwCheck;
    
    
    dwCheck = ANALYSIS_SUCCESS;
  }
  
  return dwCheck;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t AnalySis_Single_Scan_CheckComplete(Analysis_RunCmd_ResourcesData_t *p_ResourcesData,
                                                  Analysis_RunCmd_ReceiveData_t   *p_ReceiveData)
{
  int32_t dwCheck = ANALYSIS_BUSY;
  uint32_t dwCnt;
  
  dwCheck = IDDD_ADC_Manager_Check_DMA_Complete();
  if(dwCheck == ADC_MAN_SUCCESS)
  {
    IDDD_TRF_PWM_Stop();
    IDDD_LED_Channel_Select(OPT_LED_CH_OFF);
    IDDD_PD_ADC_Channel_Select(OPT_PD_ADC_CH_REG);
 
    p_ReceiveData->dwOPT_CH = p_ResourcesData->dwOPT_CH;
    p_ReceiveData->dwDataCnt = p_ResourcesData->wScanCnt; // 실제 유효 데이터 개수
    
    qsort(g_analysis_scan_data_buf, (p_ResourcesData->wScanCnt + ANALYSIS_OVER_SCAN_CNT),
          sizeof(uint32_t), compare);
    
    for(dwCnt = 0; dwCnt < p_ReceiveData->dwDataCnt ; dwCnt++)
    {
      // 이상치를 제외한 데이터만 복사 (예: 3개 제외)
      p_ReceiveData->dwScanDataBuf[dwCnt] = g_analysis_scan_data_buf[dwCnt + ANALYSIS_TRASH_DATA_CNT];
    }
    
    dwCheck = ANALYSIS_SUCCESS;
  }
  else if (dwCheck == ADC_MAN_NOT_READY) // 아직 진행 중일 경우
  {
    // ANALYSIS_BUSY를 반환하여 대기 상태를 유지합니다.
    dwCheck = ANALYSIS_BUSY;
  }
  
  return dwCheck;
}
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

//------------------------------------------------------------------------------
//static Anlysis_App_Que_t g_tAnalysisCmdQueHandle; static Anlysis_App_Que_t g_tAnalysisReceiveHandle;

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void Analysis_Que_Init(void)
{
  //Analysis App Use Cmd Que
  g_tAnalysisCmdQueHandle.dwCircHead = 0;
  g_tAnalysisCmdQueHandle.dwCircTail = 0;
  g_tAnalysisCmdQueHandle.dwQueCnt = 0;

  //Analysis App Result Receive Que
  g_tAnalysisReceiveHandle.dwCircHead = 0;
  g_tAnalysisReceiveHandle.dwCircTail = 0;
  g_tAnalysisReceiveHandle.dwQueCnt = 0;
  
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Analysis_Cmd_Put(AnalysisCmd_t *p_tPutCmd)
{
  if(p_tPutCmd == NULL) return ANALYSIS_SYSTEM_ERR;
  
  if(g_tAnalysisCmdQueHandle.dwQueCnt >= ANALYSIS_CMD_QUE_SZ) return ANALYSIS_QUE_FULL;
  
  g_tAnalysisCmdQueHandle.tCmdBuf[g_tAnalysisCmdQueHandle.dwCircHead] = *p_tPutCmd;
  
  g_tAnalysisCmdQueHandle.dwCircHead = 
    (g_tAnalysisCmdQueHandle.dwCircHead  + 1) % ANALYSIS_CMD_QUE_SZ;
 
  g_tAnalysisCmdQueHandle.dwQueCnt++;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Analysis_Cmd_Get(AnalysisCmd_t *p_tGetCmd)
{
  int32_t result = ANALYSIS_QUE_EMPTY;
  
  if(p_tGetCmd == NULL) return ANALYSIS_SYSTEM_ERR;
  
  if(g_tAnalysisCmdQueHandle.dwQueCnt > 0 )
  {
    
    *p_tGetCmd = g_tAnalysisCmdQueHandle.tCmdBuf[g_tAnalysisCmdQueHandle.dwCircTail];
    
    g_tAnalysisCmdQueHandle.dwCircTail 
      = ( g_tAnalysisCmdQueHandle.dwCircTail + 1) % ANALYSIS_CMD_QUE_SZ;
    
    g_tAnalysisCmdQueHandle.dwQueCnt--;
    
    result = 0;
  }
  
  return result;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Analysis_CmdQue_IsDataCnt(void)
{
  return g_tAnalysisCmdQueHandle.dwQueCnt;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Analysis_Receive_Put(AnalysisCmd_t *p_tPutCmd)
{
  if(p_tPutCmd == NULL) return ANALYSIS_SYSTEM_ERR;
  
  if(g_tAnalysisReceiveHandle.dwQueCnt >= ANALYSIS_CMD_QUE_SZ) return ANALYSIS_QUE_FULL;
  
  g_tAnalysisReceiveHandle.tCmdBuf[g_tAnalysisReceiveHandle.dwCircHead] = *p_tPutCmd;
  
  g_tAnalysisReceiveHandle.dwCircHead = 
    (g_tAnalysisReceiveHandle.dwCircHead  + 1) % ANALYSIS_CMD_QUE_SZ;
 
  g_tAnalysisReceiveHandle.dwQueCnt++;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Analysis_Receive_Get(AnalysisCmd_t *p_tGetCmd)
{
  int32_t result = ANALYSIS_QUE_EMPTY;
  
  if(p_tGetCmd == NULL) return ANALYSIS_SYSTEM_ERR;
  
  if(g_tAnalysisReceiveHandle.dwQueCnt > 0 )
  {
    
    *p_tGetCmd = g_tAnalysisReceiveHandle.tCmdBuf[g_tAnalysisReceiveHandle.dwCircTail];
    
    g_tAnalysisReceiveHandle.dwCircTail 
      = ( g_tAnalysisReceiveHandle.dwCircTail + 1) % ANALYSIS_CMD_QUE_SZ;
    
    g_tAnalysisReceiveHandle.dwQueCnt--;
    
    result = 0;
  }
  
  return result;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Analysis_ReceiveQue_IsDataCnt(void)
{
  return g_tAnalysisReceiveHandle.dwQueCnt;
}




/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */






/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
