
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
#include "SequenceManager_App.h"

//HW
#include "User_HAL_Drv.h"

//Handle
#include "SystemData.h"    
#include "Display_Interface.h"
#include "Analysis_Interface.h"

#include "SystemControl_Interface.h"


/* Const --------------------------------------------------------------------- */

//OS
#define SQ_MAN_CMD_QUE_SZ       10

//Other
#define SQ_DISP_BLINK_TIME_MS   1000

//각 상태에 대해 개별적인 타임아웃 시간을 부여 하기 위한 설정, 현재 0이지면 테스트 진행 후  타임아웃 시간 부여 예정
#define SQ_IDLE_TIMEOUT_MIN        10
#define SQ_CODECHIP_TIMEOUT_MIN    5
#define SQ_CASSETTE_TIMEOUT_MIN    5
#define SQ_SAMPLE_TIMEOUT_MIN      5
#define SQ_INCUBAT_TIMEOUT_MIN     3
#define SQ_ANALY_TIMEOUT_MIN       1
#define SQ_RESEULT_TIMEOUT_MIN     3

#define SQ_MIN_TO_MSEC             (60 * 1000)

typedef enum
{
  SQ_DISP_STATE_IDLE,
  SQ_DISP_STATE_WAIT_CODECHIP,
  SQ_DISP_STATE_WAIT_CASSETTE,
  SQ_DISP_STATE_WAIT_SAMPLE,
  SQ_DISP_STATE_INCUBATING,
  SQ_DISP_STATE_ANALYZING,
  SQ_DISP_STATE_SHOW_RESEULT,
  
  SQ_DISP_STATE_MAX
}SqDispState_t;

typedef enum
{
  RES_STATE_NEG,
  RES_STATE_POS,
  RES_STATE_OFF,
  
  RES_MAX
}ResultDispState_t;


//Typedef
typedef struct
{
  SqManCmd_t tCmdBuf[SQ_MAN_CMD_QUE_SZ];

  uint32_t dwCircHead;
  uint32_t dwCircTail;
  uint32_t dwQueCnt;
  
}Sequence_App_Que_t;


/* Extern --------------------------------------------------------------------*/


#define SQ_MAN_APP_ERR                          HW_Error_Sequence
/* Private variables ---------------------------------------------------------*/

//Normal
// 현재 시퀀스의 상태를 저장하는 핵심 변수
static SequenceState_t g_current_state = SQ_STATE_IDLE;

// 현재 상태에서 머문 시간을 체크하기 위한 타이머 변수
static uint32_t g_state_timer_ms = 0;
static uint32_t current_timeout_ms = 0;

//Que
static Sequence_App_Que_t g_tSequenceCmdQueHandle;

/* Private function prototypes -----------------------------------------------*/

//static void Sq_Manager_Task(void *p_vParam);



//-----------------------------------------------------------------------------
//static int32_t Sq_Cmd_Run(SqManCmd_t *p_RunCmd);


//static int32_t HandleState_Idle(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_WaitCodeChip(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_WaitCassette(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_WaitSample(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_Incubating(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_Analyzing(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_ShowResult(SqManCmd_t *p_RunCmd);

static void Sequence_Que_Init(void);


static int32_t Sq_Display_Run(SequenceState_t tState);

static int32_t Flu_A_Result_Display_Run(uint32_t dwPosnNeg);
static int32_t Flu_B_Result_Display_Run(uint32_t dwPosnNeg);
static int32_t COVID_Result_Display_Run(uint32_t dwPosnNeg);
//------------------------------------------------------------------------------

static int32_t ProcessCommand(const SqManCmd_t *p_cmd);
static void ProcessTimeout(void);
static int32_t ChangeState(SequenceState_t new_state, const SqManCmd_t *p_cmd);

static void SqCurrentTimeOutCal(uint32_t dwTimeOut_Min);


/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Sequence_App_Init(void)
{
  int32_t dwCheck = SQ_APP_SUCCESS;
  
  Sequence_Que_Init();
  
  g_current_state = SQ_STATE_IDLE;
  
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
void Sq_Manager_Task(void)
{
  SqManCmd_t received_cmd;
  int32_t dwCheck = 0;
  
  // 1. 타임아웃 처리를 항상 먼저 수행
  ProcessTimeout();
  
  // 2. 큐에 커맨드가 있는지 확인하고 처리
  dwCheck = Sequence_Cmd_Get(&received_cmd);
  if(dwCheck == SQ_APP_SUCCESS)
  {
    ProcessCommand(&received_cmd);
  }
  
  switch(g_current_state)
  {
  case SQ_STATE_ANALYZING:
    {
#if 0
      uint32_t opt_ch, read_cnt = ANALYSIS_SCAN_DATA_MAX;
      uint32_t scan_data[ANALYSIS_SCAN_DATA_MAX];
      SqParam_t result;
      
      // Analysis App으로부터 결과 데이터가 있는지 확인
      if (Analysis_Receive_ScanData(&opt_ch, read_cnt, scan_data) == ANALYSIS_SUCCESS)
      {
        // 결과 데이터를 처리하고, 모든 분석이 끝났는지 확인
        // ... 데이터 처리 로직 ...
        //result_data[0] = RES_STATE_POS;
        //result_data[1] = RES_STATE_NEG; 
        //result_data[2] = RES_STATE_NEG;
        result.tIndex = RESULT_INDEX_FLU_A;
        result.dwData[result.tIndex] = RES_STATE_POS;
        
        SequenceManager_SendCmd(SEQ_CMD_EVENT_ANALYSIS_END, &result);
      }
#endif
    }
    
    break;
    
  default:
    break;
  }
  
}

//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t ProcessCommand(const SqManCmd_t *p_cmd)
{
  // ABORT 명령은 모든 상태에서 최우선으로 처리
  if(p_cmd->cmdType == SEQ_CMD_ABORT_SEQUENCE)
  {
    ChangeState(SQ_STATE_IDLE, p_cmd);
    
    //SequenceManager_SendCmd(SEQ_CMD_START_SEQUENCE, NULL);
    
    return 0;
  }
  
  
  switch(g_current_state)
  {
  case SQ_STATE_IDLE:
    if(p_cmd->cmdType == SEQ_CMD_START_SEQUENCE) ChangeState(SQ_STATE_WAIT_CODE_CHIP, p_cmd);
    break;
  case SQ_STATE_WAIT_CODE_CHIP:
    if(p_cmd->cmdType == SEQ_CMD_EVENT_CODE_CHIP_IN) ChangeState(SQ_STATE_WAIT_CASSETTE, p_cmd);
    break;
  case SQ_STATE_WAIT_CASSETTE:
    if(p_cmd->cmdType == SEQ_CMD_EVENT_CASSETTE_IN) ChangeState(SQ_STATE_WAIT_SAMPLE, p_cmd);
    break;
  case SQ_STATE_WAIT_SAMPLE:
    if(p_cmd->cmdType == SEQ_CMD_EVENT_SAMPLE_IN) ChangeState(SQ_STATE_INCUBATING, p_cmd);
    break;
  case SQ_STATE_INCUBATING:
    //상황에 따라서 SEQ_CMD_EVENT_INCUBATION_END 명령을 SystemControl App로 부터 받을 수 있음
    if(p_cmd->cmdType == SEQ_CMD_EVENT_INCUBATION_END) ChangeState(SQ_STATE_ANALYZING, p_cmd);
    break;
  case SQ_STATE_ANALYZING:
    if(p_cmd->cmdType == SEQ_CMD_EVENT_ANALYSIS_END) ChangeState(SQ_STATE_SHOWING_RESULT, p_cmd);
    break;
  case SQ_STATE_SHOWING_RESULT:
    break;      
  }
  
  return 0;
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

//-----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t ChangeState(SequenceState_t new_state, const SqManCmd_t *p_cmd)
{
  
  //if( (new_state < SQ_STATE_IDLE) && ( new_state >= SQ_STATE_MAX) ) new_state = SQ_STATE_IDLE;
  if( new_state >= SQ_STATE_MAX ) new_state = SQ_STATE_IDLE;
  
  g_current_state = new_state;
  g_state_timer_ms = 0; // 상태가 변경되면 항상 타이머를 리셋
  
  Sq_Display_Run(new_state);
  
  switch(new_state)
  {
  case SQ_STATE_IDLE:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_IDLE);
    SqCurrentTimeOutCal(SQ_IDLE_TIMEOUT_MIN);
    
    break;
    
  case SQ_STATE_WAIT_CODE_CHIP:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_COD_IN);
    SqCurrentTimeOutCal(SQ_CODECHIP_TIMEOUT_MIN);
    
    break;
    
  case SQ_STATE_WAIT_CASSETTE:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_CST_IN);
    SqCurrentTimeOutCal(SQ_CASSETTE_TIMEOUT_MIN);
    
    break;
    
  case SQ_STATE_WAIT_SAMPLE:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_SMPL_IN);
    SqCurrentTimeOutCal(SQ_SAMPLE_TIMEOUT_MIN);
    
    break;
    
  case SQ_STATE_INCUBATING:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_INCU_RN);
    SqCurrentTimeOutCal(SQ_INCUBAT_TIMEOUT_MIN);
    
    break;
    
  case SQ_STATE_ANALYZING:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_ANALYZING);
    SqCurrentTimeOutCal(SQ_ANALY_TIMEOUT_MIN);
    
    // 여기에 분석 시작 명령을 추가해야 합니다
    // 예시: 모든 채널을 순차적으로 분석 시작
    // Analysis_All_Run(SCAN_COUNT, LED_TIME, ...);
    // 또는 특정 채널 하나만 시작
    //Analysis_Single_Run(1, 10, 100, 120, 50);
    
    break;
    
  case SQ_STATE_SHOWING_RESULT:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_RES_RN);
    SqCurrentTimeOutCal(SQ_RESEULT_TIMEOUT_MIN);
    
    // p_cmd가 NULL이 아닐 때만 데이터에 접근하도록 보호
    if (p_cmd != NULL)
    {
      //p_cmd->payload.ParamData.dwData[0] = (uint32_t)staRES_NEG;
      //p_cmd->payload.ParamData.dwData[1] = (uint32_t)staRES_POS;
      //p_cmd->payload.ParamData.dwData[2] = (uint32_t)staRES_ALL;
      
      
      //SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_FLU_A_STA, p_cmd->payload.ParamData.dwData[0]);
      //SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_FLU_B_STA, p_cmd->payload.ParamData.dwData[1]);
      //SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_COVID_STA, p_cmd->payload.ParamData.dwData[2]);
    
      //Flu_A_Result_Display_Run(p_cmd->payload.ParamData.dwData[0]);
      //Flu_B_Result_Display_Run(p_cmd->payload.ParamData.dwData[1]);
      //COVID_Result_Display_Run(p_cmd->payload.ParamData.dwData[2]);
      
      
      uint32_t dwData[3];
      
      dwData[0] = (uint32_t)staRES_NEG;
      dwData[1] = (uint32_t)staRES_POS;
      dwData[2] = (uint32_t)staRES_ALL;
      
      
      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_FLU_A_STA, dwData[0]);
      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_FLU_B_STA, dwData[1]);
      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_COVID_STA, dwData[2]);
    
      Flu_A_Result_Display_Run(dwData[0]);
      Flu_B_Result_Display_Run(dwData[1]);
      COVID_Result_Display_Run(dwData[2]);

    }
    
    break;
    
  default:
    break;
  }
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void ProcessTimeout(void)
{
  static uint32_t dwLast_Run_Tick = 0;
  
  uint32_t current_tick = HAL_GetTick(); 
  uint32_t elapsed_ms;
  
  // 최초 실행 시 dwLast_Run_Tick을 현재 시간으로 초기화
  if(dwLast_Run_Tick == 0) dwLast_Run_Tick = current_tick;
  
  // 경과 시간 계산 (uint32_t의 overflow를 자연스럽게 처리)
  elapsed_ms = current_tick - dwLast_Run_Tick;
  
  //50 msec 보다 작으면 실힝 안함.
  if(elapsed_ms < 50 ) return;
  
  // 50msec 이상 경과했으므로, 마지막 실행 시간을 현재 시간으로 갱신
  dwLast_Run_Tick = current_tick;
  
  if(current_timeout_ms > 0)
  {
    g_state_timer_ms += elapsed_ms;
    
    if(g_state_timer_ms >= current_timeout_ms)
    {
      switch(g_current_state)
      {
      case SQ_STATE_INCUBATING:
        // ChangeState를 직접 호출하는 대신, "인큐베이션 종료" 이벤트를 스스로에게 보냅
        //ChangeState(SQ_STATE_ANALYZING, NULL);
        SequenceManager_SendCmd(SEQ_CMD_EVENT_INCUBATION_END, NULL);
        
        break;
        
      case SQ_STATE_SHOWING_RESULT:
        // 결과 표시 시간이 끝나면 IDLE 상태로 돌아가도록 ABORT 명령을 보낼
        //ChangeState(SQ_STATE_IDLE, NULL);
        SequenceManager_SendCmd(SEQ_CMD_ABORT_SEQUENCE, NULL);
        
        break;
        
      default:
        
        //[State Transition] IDLE 상태로 복귀
        //ChangeState(SQ_STATE_IDLE, NULL);
        SequenceManager_SendCmd(SEQ_CMD_ABORT_SEQUENCE, NULL);
        
        SystemControl_Cmd_PowerOff();
        // [Action] 타임아웃 발생! SystemControl에 알려서 전원 OFF 절차 시작
        // SystemControl_SendCmd(SYS_CMD_AUTO_POWER_OFF); // (예시)
        
        break;
      }
    }  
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
static int32_t Sq_Display_Run(SequenceState_t tState)
{
  int32_t dwCheck = 0;
  
  switch(tState)
  {
  case SQ_STATE_IDLE:

    Display_SetLedState(LED_ID_CODE_CHIP, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_CASSETTE_IN, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_SAMLE_WAIT, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_INCUBATION, LED_STATE_OFF, 0);
    
    Flu_A_Result_Display_Run(RES_STATE_OFF);
    Flu_B_Result_Display_Run(RES_STATE_OFF);
    COVID_Result_Display_Run(RES_STATE_OFF);
    
    break;

  case SQ_STATE_WAIT_CODE_CHIP:

    Display_SetLedState(LED_ID_CODE_CHIP, LED_STATE_BLINK, SQ_DISP_BLINK_TIME_MS);
    Display_SetLedState(LED_ID_CASSETTE_IN, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_SAMLE_WAIT, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_INCUBATION, LED_STATE_OFF, 0);

    break;
  case SQ_STATE_WAIT_CASSETTE:

    Display_SetLedState(LED_ID_CODE_CHIP, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_CASSETTE_IN, LED_STATE_BLINK, SQ_DISP_BLINK_TIME_MS);
    Display_SetLedState(LED_ID_SAMLE_WAIT, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_INCUBATION, LED_STATE_OFF, 0);

    break;

  case SQ_STATE_WAIT_SAMPLE:

    Display_SetLedState(LED_ID_CODE_CHIP, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_CASSETTE_IN, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_SAMLE_WAIT, LED_STATE_BLINK, SQ_DISP_BLINK_TIME_MS);
    Display_SetLedState(LED_ID_INCUBATION, LED_STATE_OFF, 0);

    break;
  case SQ_STATE_INCUBATING:

    Display_SetLedState(LED_ID_CODE_CHIP, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_CASSETTE_IN, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_SAMLE_WAIT, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_INCUBATION, LED_STATE_BLINK, SQ_DISP_BLINK_TIME_MS);

    break;
  case SQ_STATE_ANALYZING:

    Display_SetLedState(LED_ID_CODE_CHIP, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_CASSETTE_IN, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_SAMLE_WAIT, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_INCUBATION, LED_STATE_BLINK, 500);

    break;
    
  case SQ_STATE_SHOWING_RESULT:

    Display_SetLedState(LED_ID_CODE_CHIP, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_CASSETTE_IN, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_SAMLE_WAIT, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_INCUBATION, LED_STATE_ON, 0);
    
    break;
    
  //default:
    //break;
  }
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t Flu_A_Result_Display_Run(uint32_t dwPosnNeg)
{
  switch(dwPosnNeg)
  {
  case RES_STATE_NEG:
    
    Display_SetLedState(LED_ID_FLU_A_POS, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_FLU_A_NEG, LED_STATE_ON, 0);

    break;
    
  case RES_STATE_POS:

    Display_SetLedState(LED_ID_FLU_A_POS, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_FLU_A_NEG, LED_STATE_OFF, 0);

    break;
    
  default:
    
    Display_SetLedState(LED_ID_FLU_A_POS, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_FLU_A_NEG, LED_STATE_OFF, 0);
    
    break;
  }
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t Flu_B_Result_Display_Run(uint32_t dwPosnNeg)
{
  switch(dwPosnNeg)
  {
  case RES_STATE_NEG:
    
    Display_SetLedState(LED_ID_FLU_B_POS, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_FLU_B_NEG, LED_STATE_ON, 0);

    break;
    
  case RES_STATE_POS:

    Display_SetLedState(LED_ID_FLU_B_POS, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_FLU_B_NEG, LED_STATE_OFF, 0);

    break;
    
  default:
    
    Display_SetLedState(LED_ID_FLU_B_POS, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_FLU_B_NEG, LED_STATE_OFF, 0);
    
    break;
  }
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t COVID_Result_Display_Run(uint32_t dwPosnNeg)
{
  switch(dwPosnNeg)
  {
  case RES_STATE_NEG:
    
    Display_SetLedState(LED_ID_COVID_POS, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_COVID_NEG, LED_STATE_ON, 0);

    break;
    
  case RES_STATE_POS:

    Display_SetLedState(LED_ID_COVID_POS, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_COVID_NEG, LED_STATE_OFF, 0);

    break;
    
  default:
    
    Display_SetLedState(LED_ID_COVID_POS, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_COVID_NEG, LED_STATE_OFF, 0);
    
    break;
  }
  
  return 0;
}

/**
  * @brief  각 상태에 대해 개별적인 타임아웃 시간을 부여 하기 위한 설정, 현재 0이지면 테스트 진행 후  타임아웃 시간 부여 예정 
  * @note   각 상태에 대한 타임아웃 시간을 쉽게 부여 하기 위한 함수. 
  * @param  line: 
  * @retval None
  */
static void SqCurrentTimeOutCal(uint32_t dwTimeOut_Min)
{
  current_timeout_ms = dwTimeOut_Min * SQ_MIN_TO_MSEC;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

//------------------------------------------------------------------------------
//SQ Que Handle
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None Sequence_App_Que_t, g_tSequenceCmdQueHandle
  */
static void Sequence_Que_Init(void)
{
  g_tSequenceCmdQueHandle.dwCircHead = 0;
  g_tSequenceCmdQueHandle.dwCircTail = 0;
  g_tSequenceCmdQueHandle.dwQueCnt = 0;  
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Sequence_Cmd_Put(SqManCmd_t *p_tPutCmd)
{
  if(p_tPutCmd == NULL) return SQ_APP_SYSTEM_ERR;
  
  if(g_tSequenceCmdQueHandle.dwQueCnt >= SQ_MAN_CMD_QUE_SZ) return SQ_QUE_FULL;
  
  g_tSequenceCmdQueHandle.tCmdBuf[g_tSequenceCmdQueHandle.dwCircHead] = *p_tPutCmd;
  
  g_tSequenceCmdQueHandle.dwCircHead = 
    (g_tSequenceCmdQueHandle.dwCircHead  + 1) % SQ_MAN_CMD_QUE_SZ;
 
  g_tSequenceCmdQueHandle.dwQueCnt++;
  
  return 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Sequence_Cmd_Get(SqManCmd_t *p_tGetCmd)
{
  int32_t result = SQ_QUE_EMPTY;
  
  if(p_tGetCmd == NULL) return SQ_APP_SYSTEM_ERR;
  
  if(g_tSequenceCmdQueHandle.dwQueCnt > 0 )
  { 
    *p_tGetCmd = g_tSequenceCmdQueHandle.tCmdBuf[g_tSequenceCmdQueHandle.dwCircTail];
    
    g_tSequenceCmdQueHandle.dwCircTail 
      = ( g_tSequenceCmdQueHandle.dwCircTail + 1) % SQ_MAN_CMD_QUE_SZ;
    
    g_tSequenceCmdQueHandle.dwQueCnt--;
    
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
int32_t Sequence_CmdQue_IsDataCnt(void)
{
  return g_tSequenceCmdQueHandle.dwQueCnt;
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




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
