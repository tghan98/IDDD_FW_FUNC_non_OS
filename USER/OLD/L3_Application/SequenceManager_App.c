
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

//Handle
#include "SystemData.h"    
#include "Display_Interface.h"
//#include "Storage_Interface.h"
#include "Analysis_Interface.h"
    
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
#define SQ_ANALY_TIMEOUT_MIN       5
#define SQ_RESEULT_TIMEOUT_MIN     5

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

/* Extern --------------------------------------------------------------------*/


#define SQ_MAN_APP_ERR                          hsGlobalErrorBlocking_2nd
/* Private variables ---------------------------------------------------------*/

//OS
static QueueHandle_t g_sq_man_queue = NULL;
static TaskHandle_t  g_sq_man_task_handle = NULL;


//Normal
// 현재 시퀀스의 상태를 저장하는 핵심 변수
static SequenceState_t g_current_state = SQ_STATE_IDLE;

// 현재 상태에서 머문 시간을 체크하기 위한 타이머 변수
static uint32_t g_state_timer_ms = 0;
static uint32_t current_timeout_ms = 0;

/* Private function prototypes -----------------------------------------------*/

static void Sq_Manager_Task(void *p_vParam);



//-----------------------------------------------------------------------------
//static int32_t Sq_Cmd_Run(SqManCmd_t *p_RunCmd);


//static int32_t HandleState_Idle(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_WaitCodeChip(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_WaitCassette(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_WaitSample(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_Incubating(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_Analyzing(SqManCmd_t *p_RunCmd);
//static int32_t HandleState_ShowResult(SqManCmd_t *p_RunCmd);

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
int32_t SQ_App_CreateTask(uint32_t priority, uint16_t stack_size_words)
{
  BaseType_t status;
  
  g_sq_man_queue = xQueueCreate(SQ_MAN_CMD_QUE_SZ, sizeof(SqManCmd_t));
  if(g_sq_man_queue == NULL) return -1;

  status = xTaskCreate(Sq_Manager_Task, "SQManApp", stack_size_words, NULL, 
                       priority, &g_sq_man_task_handle);
  if(status != pdPASS) return -2;
  
  return 0;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
QueueHandle_t SQ_App_GetQueueHandle(void)
{
  return g_sq_man_queue;
}

//------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void Sq_Manager_Task(void *p_vParam)
{
  SqManCmd_t received_cmd;
  const TickType_t wait_ticks = pdMS_TO_TICKS(50); // 50ms 마다 타임아웃 체크
  
  ChangeState(SQ_STATE_IDLE, &received_cmd); // 초기 상태 설정
  
  for(;;)
  {
    // 1. 50ms 대기하며 새로운 명령이 오는지 확인
    if(xQueueReceive(g_sq_man_queue, &received_cmd, wait_ticks) == pdPASS)
    {
      // 2a. 명령을 받으면, 명령 처리 함수 호출
      ProcessCommand(&received_cmd);
    }
    else
    {
      // 2b. 명령 없이 50ms 타임아웃 발생 시, 타임아웃 처리 함수 호출
      ProcessTimeout();
    }
  }
}



//------------------------------------------------------------------------------
#if 0 //Code 수정 20250909 *****************************************************
static void Sq_Manager_Task(void *p_vParam)
{
  BaseType_t xToken;
  int32_t dwCheck = 0;
  SqManCmd_t received_cmd;
  TickType_t wait_ticks;
  
  wait_ticks = pdMS_TO_TICKS(50);
  
  for(;;)
  {
#if 0 //SQ_STATE_IDLE에서도 타임 아웃을 체크 해아 할 수 있음.
    if(g_current_state != SQ_STATE_IDLE)
    {
      wait_ticks = pdMS_TO_TICKS(50);
    }
    else
    {
      wait_ticks = portMAX_DELAY;
    }
#endif
    
    xToken = xQueueReceive(g_sq_man_queue, &received_cmd, wait_ticks);
    if(xToken == pdPASS)
    {
      dwCheck = Sq_Cmd_Run(&received_cmd);
      if(dwCheck) SQ_MAN_APP_ERR(dwCheck);
      
    }
    else
    {
      if(current_timeout_ms > 0)
      {
        g_state_timer_ms = g_state_timer_ms + 50;
        if(g_state_timer_ms >= current_timeout_ms)
        {
          if(g_current_state == SQ_STATE_INCUBATING)
          {
            // 반응 시간 종료! -> 분석 시작 명령
            SequenceManager_SendCmd(SEQ_CMD_EVENT_ANALYSIS_START, NULL);
          }
          else
          {
             g_current_state = SQ_STATE_IDLE;
             Sq_Display_Run(SQ_DISP_STATE_IDLE);
             g_state_timer_ms = 0;
            // 그 외 타임아웃은 자동 종료로 처리
            // SystemControl_SendCmd(SYS_CMD_AUTO_POWER_OFF);
          }//else
        }//if()
      }//if()
    }//else        
  }//for()
}
#endif //**********************************************************************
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
#if 0 //************************************************************************
static int32_t Sq_Cmd_Run(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  switch(g_current_state)
  {
  case SQ_STATE_IDLE:
    
    dwCheck = HandleState_Idle(p_RunCmd);
    
    break;
  case SQ_STATE_WAIT_CODE_CHIP:
    
    dwCheck = HandleState_WaitCodeChip(p_RunCmd);
    
    break;
  case SQ_STATE_WAIT_CASSETTE:
    
    dwCheck = HandleState_WaitCassette(p_RunCmd);
    
    break;
  case SQ_STATE_WAIT_SAMPLE:
    
    dwCheck = HandleState_WaitSample(p_RunCmd);
    
    break;
  case SQ_STATE_INCUBATING:
    
    dwCheck = HandleState_Incubating(p_RunCmd);
    
    break;
  case SQ_STATE_ANALYZING:
    
    dwCheck = HandleState_Analyzing(p_RunCmd);
    
    break;
  case SQ_STATE_SHOWING_RESULT:
    
    dwCheck = HandleState_ShowResult(p_RunCmd);
    
    break;
  default:
    
    g_current_state = SQ_STATE_IDLE; // 예외 처리
    
    Sq_Display_Run(SQ_DISP_STATE_IDLE);
    
    break;
  }
  
  return dwCheck;
}
#endif //***********************************************************************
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
    
    break;
    
  case SQ_STATE_SHOWING_RESULT:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_RES_RN);
    SqCurrentTimeOutCal(SQ_RESEULT_TIMEOUT_MIN);
    
    // p_cmd가 NULL이 아닐 때만 데이터에 접근하도록 보호
    if (p_cmd != NULL)
    {
      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_FLU_A_STA, p_cmd->payload.ParamData.dwData[0]);
      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_FLU_B_STA, p_cmd->payload.ParamData.dwData[1]);
      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_COVID_STA, p_cmd->payload.ParamData.dwData[2]);
    
    
      Flu_A_Result_Display_Run(p_cmd->payload.ParamData.dwData[0]);
      Flu_B_Result_Display_Run(p_cmd->payload.ParamData.dwData[1]);
      COVID_Result_Display_Run(p_cmd->payload.ParamData.dwData[2]);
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
  if(current_timeout_ms > 0)
  {
    g_state_timer_ms += 50;
    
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
        
        // [Action] 타임아웃 발생! SystemControl에 알려서 전원 OFF 절차 시작
        // SystemControl_SendCmd(SYS_CMD_AUTO_POWER_OFF); // (예시)
        
        break;
      }
    }  
  }
}


//------------------------------------------------------------------------------
#if 0 //************************************************************************
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t HandleState_Idle(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  if(p_RunCmd->cmdType == SEQ_CMD_START_SEQUENCE)
  {
    // [Action] DisplayApp에 "코드 칩 삽입 대기" LED 점멸 요청
    Sq_Display_Run(SQ_DISP_STATE_WAIT_CODECHIP);
    
    // [State Transition] 다음 상태로 전환
    g_current_state = SQ_STATE_WAIT_CODE_CHIP;
    
    current_timeout_ms = SQ_CODECHIP_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
  }
  
  return dwCheck;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t HandleState_WaitCodeChip(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  if(p_RunCmd->cmdType == SEQ_CMD_EVENT_CODE_CHIP_IN)
  {
    // [Action] 코드 칩 정보 읽기 (SystemData 또는 다른 모듈 호출)
    
    // [Action] DisplayApp에 "카세트 삽입 대기" LED 점멸 요청
    Sq_Display_Run(SQ_DISP_STATE_WAIT_CASSETTE);
    
    // [State Transition] 다음 상태로 전환
    g_current_state = SQ_STATE_WAIT_CASSETTE;
    
    current_timeout_ms = SQ_CASSETTE_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
  }
  else if(p_RunCmd->cmdType == SEQ_CMD_ABORT_SEQUENCE)
  {
    // [Action] 모든 LED 끄기 등 중단 처리
    Sq_Display_Run(SQ_DISP_STATE_IDLE);
    
    // [State Transition] IDLE 상태로 복귀
    g_current_state = SQ_STATE_IDLE;
    
    current_timeout_ms = SQ_IDLE_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;    
  }
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t HandleState_WaitCassette(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  if(p_RunCmd->cmdType == SEQ_CMD_EVENT_CASSETTE_IN)
  {
    Sq_Display_Run(SQ_DISP_STATE_WAIT_SAMPLE);
    
    g_current_state = SQ_STATE_WAIT_SAMPLE;
    
    current_timeout_ms = SQ_SAMPLE_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
  }
  else if(p_RunCmd->cmdType == SEQ_CMD_ABORT_SEQUENCE)
  {
    // [Action] 모든 LED 끄기 등 중단 처리
    Sq_Display_Run(SQ_DISP_STATE_IDLE);
    
    // [State Transition] IDLE 상태로 복귀
    g_current_state = SQ_STATE_IDLE;
    
    current_timeout_ms = SQ_IDLE_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
    
  }
  
  return dwCheck;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t HandleState_WaitSample(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  if(p_RunCmd->cmdType == SEQ_CMD_EVENT_SAMPLE_IN)
  {
    Sq_Display_Run(SQ_DISP_STATE_INCUBATING);
    
    g_current_state = SQ_STATE_INCUBATING;
    
    current_timeout_ms = SQ_INCUBAT_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
  }
  else if(p_RunCmd->cmdType == SEQ_CMD_ABORT_SEQUENCE)
  {
    // [Action] 모든 LED 끄기 등 중단 처리
    Sq_Display_Run(SQ_DISP_STATE_IDLE);
    
    // [State Transition] IDLE 상태로 복귀
    g_current_state = SQ_STATE_IDLE;

    current_timeout_ms = SQ_IDLE_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;

  }
  
  return dwCheck;
}

  
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t HandleState_Incubating(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  if(p_RunCmd->cmdType == SEQ_CMD_EVENT_ANALYSIS_START)
  {
    Sq_Display_Run(SQ_DISP_STATE_ANALYZING);
    
    g_current_state = SQ_STATE_ANALYZING;
    
    current_timeout_ms = SQ_ANALY_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
  }
  else if(p_RunCmd->cmdType == SEQ_CMD_ABORT_SEQUENCE)
  {
    // [Action] 모든 LED 끄기 등 중단 처리
    Sq_Display_Run(SQ_DISP_STATE_IDLE);
    
    // [State Transition] IDLE 상태로 복귀
    g_current_state = SQ_STATE_IDLE;
    
    current_timeout_ms = SQ_IDLE_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
    
  }
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t HandleState_Analyzing(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  if(p_RunCmd->cmdType == SEQ_CMD_EVENT_SHOW_RESULT_START)
  {
    Sq_Display_Run(SQ_DISP_STATE_SHOW_RESEULT);
    
    Flu_A_Result_Display_Run(p_RunCmd->payload.ParamData.dwData[0]);
    Flu_B_Result_Display_Run(p_RunCmd->payload.ParamData.dwData[1]);
    COVID_Result_Display_Run(p_RunCmd->payload.ParamData.dwData[2]);
    
    g_current_state = SQ_STATE_SHOWING_RESULT;
    
    current_timeout_ms = SQ_RESEULT_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
  }
  else if(p_RunCmd->cmdType == SEQ_CMD_ABORT_SEQUENCE)
  {
    // [Action] 모든 LED 끄기 등 중단 처리
    Sq_Display_Run(SQ_DISP_STATE_IDLE);
    
    // [State Transition] IDLE 상태로 복귀
    g_current_state = SQ_STATE_IDLE;
    
    current_timeout_ms = SQ_IDLE_TIMEOUT_MIN * 60 * 1000;
    g_state_timer_ms = 0;
    
  }
  
  return dwCheck;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t HandleState_ShowResult(SqManCmd_t *p_RunCmd)
{
  int32_t dwCheck = 0;
  
  Sq_Display_Run(SQ_DISP_STATE_IDLE);
  
  g_current_state = SQ_STATE_IDLE;

  current_timeout_ms = SQ_IDLE_TIMEOUT_MIN * 60 * 1000;
  g_state_timer_ms = 0;
  
  return dwCheck;
} 

#endif //***********************************************************************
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
  current_timeout_ms = dwTimeOut_Min * 60 * 1000;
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
