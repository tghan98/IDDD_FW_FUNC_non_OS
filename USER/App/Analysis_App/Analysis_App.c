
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
#define ANALYSIS_TRASH_DATA_CNT         3 // 앞쪽 이상 데이터 제거 개수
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
  * @brief  �½�ũ�� ť�� �����մϴ�. L2 �������̽����� ȣ��  
  * @param  priority: ������ �½�ũ�� �켱����, stack_size_words: �½�ũ�� �Ҵ��� ���� ũ�� (���� ����): 
  * @param  line: 
  * @retval 0: ����, �� ��: ����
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
  * @brief  Analysis App 상태 머신 Task 함수. 주기적으로 호출되며 명령 수신, 스캔 시작, 완료 확인을 순서대로 처리한다.
  * @param  None
  * @retval ANALYSIS_SUCCESS: 처리 완료, ANALYSIS_BUSY: 처리 중, ANALYSIS_QUE_EMPTY: 대기 중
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
    IDDD_ADC_Manager_Init();
    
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
       g_eAnalysisState = ANALY_STATE_SINGLE_SCAN_WAIT; // 완료 확인 상태로 전이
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
      // 완료된 결과를 수신 큐에 저장한다.
      tRunCmd.tCmdType = AnalysisReceiveCmd_Single_Complete;
      tRunCmd.payload.ReceiveData = tReceiveData;
      
      Analysis_Receive_Put(&tRunCmd);
      g_eAnalysisState = ANALY_STATE_CMD_WAIT;
    }
    else if(dwCheck != ANALYSIS_BUSY)
    {
      // 에러 발생 시 상태를 초기 대기 상태로 되돌린다.
      ANALYSIS_APP_ERR(dwCheck);
      g_eAnalysisState = ANALY_STATE_CMD_WAIT;
    }
    
    // ANALYSIS_BUSY 이면 다음 Task 주기에서 다시 확인한다.
    
    break;
    
  default:
    
    //No ACT.
    
    break;
  }
  
  return dwCheck;
}

/**
  * @brief  단일 스캔 시작 함수. ADC가 IDLE 상태일 때 타이머, PWM, LED, ADC DMA를 설정하고 측정을 시작한다.
  * @param  p_ResourcesData: 스캔에 필요한 파라미터 (스캔 횟수, LED 전류, 타이밍 등)
  * @retval ANALYSIS_SUCCESS: 시작 성공, ANALYSIS_BUSY: ADC 사용 중, 그 외: 에러 코드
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
    
    IDDD_TRF_PWM_Channel_Enanle();
    IDDD_TRF_PWM_Start();
    
    dwCheck = IDDD_LED_Current_Set(p_ResourcesData->wLED_Current);
    if(dwCheck) return dwCheck;
    
    IDDD_LED_Channel_Select(p_ResourcesData->dwOPT_CH);
    IDDD_PD_ADC_Channel_Select(p_ResourcesData->dwOPT_CH);
    
    dwCheck = IDDD_ADC_Manager_Start_DMA(g_analysis_scan_data_buf, 
    (p_ResourcesData->wScanCnt + ANALYSIS_OVER_SCAN_CNT));
    if(dwCheck) return dwCheck;
    //dwCheck = IDDD_ADC_Manager_Start_DMA_NonInitRun(g_analysis_scan_data_buf, 10);
    //if(dwCheck) return dwCheck;
    
    
    dwCheck = ANALYSIS_SUCCESS;
  }
  
  return dwCheck;
}


/**
  * @brief  단일 스캔 완료 확인 함수. DMA 변환 완료 여부를 확인하고, 완료 시 PWM/LED를 정지하고 데이터를 정렬하여 결과 버퍼에 저장한다.
  * @param  p_ResourcesData: 스캔 파라미터 (스캔 횟수, 채널 정보 등)
  * @param  p_ReceiveData: 결과 데이터를 저장할 출력 버퍼
  * @retval ANALYSIS_SUCCESS: 완료, ANALYSIS_BUSY: 변환 진행 중, ADC_MAN_SYSTEM_ERR: 상태 오류
  */
static int32_t AnalySis_Single_Scan_CheckComplete(Analysis_RunCmd_ResourcesData_t *p_ResourcesData,
                                                  Analysis_RunCmd_ReceiveData_t   *p_ReceiveData)
{
  int32_t dwCheck = ANALYSIS_BUSY;
  uint32_t dwCnt;
  
  // ======================================
  // [1단계] DMA 변환 완료 여부 확인 (Driver)
  // ======================================
  dwCheck = IDDD_ADC_Manager_Check_DMA_Complete();
  
  if(dwCheck == ADC_MAN_SUCCESS)
  {
    // ======================================
    // [2단계] PWM 정지 (Driver)
    // ======================================
    IDDD_TRF_PWM_Stop();
    
    // ======================================
    // [3단계] LED 채널 OFF (Driver)
    // ======================================
    IDDD_LED_Channel_Select(OPT_LED_CH_OFF);
    
    // ======================================
    // [4단계] ADC 입력 복원 (Driver)
    // 측정 완료 후 ADC 입력을 기본 채널로 복원
    // ======================================
    IDDD_PD_ADC_Channel_Select(OPT_PD_ADC_CH_REG);
    
    // ======================================
    // [5단계] 메타데이터 저장 (App 계층)
    // ======================================
    // [5-1] 측정한 센서 채널 정보 저장
    p_ReceiveData->dwOPT_CH = p_ResourcesData->dwOPT_CH;
    
    // [5-2] 유효 데이터 개수 저장
    p_ReceiveData->dwDataCnt = p_ResourcesData->wScanCnt;
    
    // ======================================
    // [6단계] 데이터 정렬 (App 계층)
    // 오버샘플 포함 전체 버퍼를 오름차순으로 정렬
    // ======================================
    qsort(g_analysis_scan_data_buf, 
          (p_ResourcesData->wScanCnt + ANALYSIS_OVER_SCAN_CNT),
          sizeof(uint32_t), 
          compare);
    
    // ======================================
    // [7단계] 유효 데이터 복사 (App 계층)
    // 앞쪽 이상값(TRASH_DATA_CNT=3개) 건너뛰고
    // 유효한 데이터만 결과 버퍼에 복사
    // ======================================
    for(dwCnt = 0; dwCnt < p_ReceiveData->dwDataCnt; dwCnt++)
    {
      p_ReceiveData->dwScanDataBuf[dwCnt] = g_analysis_scan_data_buf[dwCnt + ANALYSIS_TRASH_DATA_CNT];
    }
    
    // 완료 상태
    dwCheck = ANALYSIS_SUCCESS;
  }
  else if (dwCheck == ADC_MAN_NOT_READY)
  {
    // ======================================
    // 아직 변환 진행 중 → 다음 주기에서 재확인
    // ======================================
    dwCheck = ANALYSIS_BUSY;
  }
  
  return dwCheck;
}
//------------------------------------------------------------------------------
/**
  * @brief  qsort용 uint32_t 오름차순 비교 함수.
  * @param  a: 비교할 첫 번째 값 포인터
  * @param  b: 비교할 두 번째 값 포인터
  * @retval -1: a < b, 0: a == b, 1: a > b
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


//------------------------------------------------------------------------------
//static Anlysis_App_Que_t g_tAnalysisCmdQueHandle; static Anlysis_App_Que_t g_tAnalysisReceiveHandle;

/**
  * @brief  명령 큐 및 수신 큐를 초기화한다. Head, Tail, 카운트를 모두 0으로 설정한다.
  * @param  None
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
  * @brief  명령 큐에 명령을 삽입한다. 외부에서 단일 스캔 실행 등의 명령을 전달할 때 사용한다.
  * @param  p_tPutCmd: 삽입할 명령 구조체 포인터
  * @retval 0: 성공, ANALYSIS_SYSTEM_ERR: NULL 입력, ANALYSIS_QUE_FULL: 큐 가득 참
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
  * @brief  명령 큐에서 명령을 꺼낸다. Task 함수 내부에서 다음 처리할 명령을 가져올 때 사용한다.
  * @param  p_tGetCmd: 꺼낸 명령을 저장할 구조체 포인터
  * @retval ANALYSIS_SUCCESS(0): 성공, ANALYSIS_SYSTEM_ERR: NULL 입력, ANALYSIS_QUE_EMPTY: 큐 비어 있음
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
  * @brief  명령 큐에 대기 중인 명령 개수를 반환한다.
  * @param  None
  * @retval 현재 큐에 들어 있는 명령 수
  */
int32_t Analysis_CmdQue_IsDataCnt(void)
{
  return g_tAnalysisCmdQueHandle.dwQueCnt;
}


/**
  * @brief  스캔 결과를 수신 큐에 삽입한다. 스캔 완료 후 결과 데이터를 외부로 전달하기 위해 사용한다.
  * @param  p_tPutCmd: 삽입할 결과 구조체 포인터
  * @retval 0: 성공, ANALYSIS_SYSTEM_ERR: NULL 입력, ANALYSIS_QUE_FULL: 큐 가득 참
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
  * @brief  수신 큐에서 스캔 결과를 꺼낸다. 외부 모듈에서 측정 결과를 읽어갈 때 사용한다.
  * @param  p_tGetCmd: 꺼낸 결과를 저장할 구조체 포인터
  * @retval ANALYSIS_SUCCESS(0): 성공, ANALYSIS_SYSTEM_ERR: NULL 입력, ANALYSIS_QUE_EMPTY: 큐 비어 있음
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
  * @brief  수신 큐에 대기 중인 결과 개수를 반환한다.
  * @param  None
  * @retval 현재 수신 큐에 들어 있는 데이터 수
  */
int32_t Analysis_ReceiveQue_IsDataCnt(void)
{
  return g_tAnalysisReceiveHandle.dwQueCnt;
}




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE***/
