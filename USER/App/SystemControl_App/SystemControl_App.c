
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
#include "SystemControl_App.h"

#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdlib.h> // atoi 함수를 위해 추가

//HW
#include "IDDD_LED_CTRL_Drv.h"
#include "User_HAL_Drv.h"

//Interface
#include "Input_Interface.h"
#include "SequenceManager_Interface.h"
#include "SystemData.h"
#include "hs_Button_Drv.h" // BtnEvent_t enum을 사용하기 위해 포함
#include "Display_Interface.h"
#include "Analysis_Interface.h" 
#include "Storage_Interface.h"

#include "MainCom_Interface.h"
  
  
/* Const --------------------------------------------------------------------- */

//OS
#define SYS_CTRL_CMD_QUE_SZ             10


//Other
#define BAT_LED_BLINK_TIME_MS           1000


#define DEFAULT_SCAN_COUNT 20

#define PW_RISINGZ_TIME_MSEC            250
/* Extern --------------------------------------------------------------------*/



#define SYS_CTRL_APP_ERR                        HW_Error_SystemControl



//Typedef
typedef struct
{
  SystemControlCmd_t tCmdBuf[SYS_CTRL_CMD_QUE_SZ];

  uint32_t dwCircHead;
  uint32_t dwCircTail;
  uint32_t dwQueCnt;
  
}SystemControl_App_Que_t;


/* Private variables ---------------------------------------------------------*/

//Normal
static SystemControl_App_Que_t g_SytemControlCmdQueHandle;

static SystemControl_Power_State_t g_eSystemControlPowerState;
static uint32_t g_dwSystemControlLastTick;

/* Private function prototypes -----------------------------------------------*/

static void SystemControl_App_Que_Init(void);


static int32_t SystemControl_Main_CmdRun(SystemControlCmd_t *p_tRunCmd);

static int32_t InputCmd_Process(void);



static int32_t Input_Button_Action(InputAppCmd_t *p_cmd);

static int32_t Input_CodeChipInsertRemove_Action(InputAppCmd_t *p_cmd);
static int32_t Input_CassetteInertRemove_Action(InputAppCmd_t *p_cmd);

//static int32_t Input_BLE_Link_Action(InputAppCmd_t *p_cmd);

static int32_t Input_BAT_Action(InputAppCmd_t *p_cmd);


static void Power_Action(uint32_t dwONnOFF);


static int32_t SysCTRL_LED_Current_Setting(set_Led_Current_t *p_tSetData);
static int32_t SysCTRL_ScanRun(uint32_t dwScanCnt);


static void SystemControlPowerSequence(void);

static int32_t SingleScanResult_Printf(void);


/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None SYS_CTRL_CMD_QUE_SZ
  */
int32_t SystemControl_App_Init(void)
{
  int32_t dwCheck  = SYS_CTRL_APP_SUCCESS;
  
  SystemControl_App_Que_Init();
  
  Storage_if_LoadConfiguration();
  
  MainCom_If_Init();
  
  HW_PW_OnOff(ON);
  g_eSystemControlPowerState = SYSTEMCTRL_PW_STATE_RISING;
    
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


//------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void SystemControl_Task(void)
{
  SystemControlCmd_t MainRunCmd;
  int32_t dwCheck = 0;
  
  dwCheck = SystemControl_Main_CmdRun(&MainRunCmd);
  if(dwCheck) SYS_CTRL_APP_ERR(dwCheck);
  
  dwCheck = InputCmd_Process();
  if(dwCheck) SYS_CTRL_APP_ERR(dwCheck);
  
  SystemControlPowerSequence();
  
  SingleScanResult_Printf();
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
static SystemControl_Power_State_t g_eSystemControlPowerState;
static uint32_t g_dwSystemControlLastTick;

  */
static void SystemControlPowerSequence(void)
{
  uint32_t current_tick;
  uint32_t elapsed_ms;
  
  if(g_eSystemControlPowerState == SYSTEMCTRL_PW_STATE_RISING)
  {
    current_tick = HAL_GetTick();
  
    if(g_dwSystemControlLastTick == 0) g_dwSystemControlLastTick = current_tick;
    
    elapsed_ms = current_tick - g_dwSystemControlLastTick;
    
    if(elapsed_ms > PW_RISINGZ_TIME_MSEC)
    {
      g_eSystemControlPowerState = SYSTEMCTRL_PW_STATE_ON;
      
      g_dwSystemControlLastTick = current_tick;
      
      Power_Action(ON);
      //HW_BLE_Power_ONnOFF(ON);
    }
  }
  
}


//------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t SystemControl_Main_CmdRun(SystemControlCmd_t *p_tRunCmd)
{
  int32_t dwCheck = 0;
  
  //while( xQueueReceive(g_system_control_queue, p_tRunCmd, 0) == pdPASS)
  while(1)
  {
    
    dwCheck = SystemControl_App_Cmd_Get(p_tRunCmd);
    if(dwCheck) break;
    
    switch(p_tRunCmd->cmdType)
    {
    case SYS_CMD_SET_LED_CURRENT:
      
      dwCheck = SysCTRL_LED_Current_Setting( &(p_tRunCmd->payload.setLEDCurrent_Data) );
      
      break;
    case SYS_CMD_SET_LED_ON_TIME:
      
      SystemData_Write(IDDD_DBA_REG_LED_ON_TIME, p_tRunCmd->payload.dwLED_On_Time);
      
      break;
      
    case SYS_CMD_SET_ADC_TRIGGER_TIME:
      
      SystemData_Write(IDDD_DBA_REG_PD_SCAN_TIME, p_tRunCmd->payload.dwADC_Trigger_Time);
      
      break;
      
    case SYS_CMD_SET_OPT_CHANNEL_SELECT:
      
      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SEL_OPT_CH, p_tRunCmd->payload.dwOptChannel);
      
      break;
    case SYS_CMD_RUN_SINGLE_SCAN:
      
      dwCheck = SysCTRL_ScanRun(p_tRunCmd->payload.dwScanCnt);
      
      break;
    case SYS_CMD_SAVE_SETTING_DATA:
      // Storage 모듈에 현재 설정 값을 EEPROM에 저장하도록 요청
      // 이 함수는 요청만 보내고 즉시 반환
      //Storage_SaveSettingData();
      Storage_if_SaveConfiguration();
      
      break;
    case SYS_CMD_AUTO_POWER_OFF:
      
      // 시스템을 종료하는 최종 절차를 수행
      // 1. 모든 태스크에 종료 신호 전송
      // 2. 모든 LED 끄기
      // 3. 주변 장치 전원 차단
      // 4. Power Latch GPIO를 제어하여 시스템 전원 완전 차단
      // HW_PowerLatch_Off(); // (가상의 함수)
      g_eSystemControlPowerState = SYSTEMCTRL_PW_STATE_OFF;
      Power_Action(OFF);
      HW_PW_OnOff(OFF);
      
      break;
      
    default:
      break;
    }
    
  }
  
  if(dwCheck == SYS_CTRL_QUE_EMPTY) dwCheck = SYS_CTRL_APP_SUCCESS;
  
  return dwCheck;
}



/**
  * @brief  Input_App으로부터 들어온 이벤트를 처리 
  * @note  SystemControl_Task의 메인 루프에서 주기적으로 호출
  * @param  line: 
  * @retval 0: 성공, 그 외: 에러
  */
static int32_t InputCmd_Process(void)
{
  InputAppCmd_t tGetCmd;
  int32_t dwCheck = 0;
  
  // 1. 큐에 쌓인 모든 입력 이벤트를 처리하기 위해 while 루프를 사용
  
  while(1)
  {
    dwCheck = InputCmd_Get(&tGetCmd);
    if(dwCheck) break;
    
    switch(tGetCmd.tCmdType)
    {
    case cmdINPUT_BUTTON:
      
      //Input Button Act.
      if(g_eSystemControlPowerState != SYSTEMCTRL_PW_STATE_ON) break; 
      Input_Button_Action(&tGetCmd);
      
      break;
    case cmdINPUT_CODECHIP:
      
      //Code Chip Insert Act.
      if(g_eSystemControlPowerState != SYSTEMCTRL_PW_STATE_ON) break; 
      Input_CodeChipInsertRemove_Action(&tGetCmd);
      
      break;
    case cmdINPUT_CASSTTE:
      
      //Cassette Insert Act.
      Input_CassetteInertRemove_Action(&tGetCmd);
      
      
      break;
    //case cmdINPUT_BLE_CONECT:
      
      //BLE Connection Act.
    //  Input_BLE_Link_Action(&tGetCmd);
      
    //  break;
    case cmdINPUT_BAT_LVL:
      
      //BAT Level Act.
      Input_BAT_Action(&tGetCmd);
      
      break;
    case cmdINPUT_FORCE_SHUTDOWN:
      
      //BAT Low Level Shutdown Act
      Display_SetLedState(LED_ID_BAT_3, LED_STATE_OFF, 0);
      Display_SetLedState(LED_ID_BAT_2, LED_STATE_OFF, 0);
      Display_SetLedState(LED_ID_BAT_1, LED_STATE_OFF, 0);

      SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BAT_STA, staBAT_OFF);
      
      SystemControl_Cmd_PowerOff();
            
      break;
    default:
      break;
    }
  }
  
  if(dwCheck == INPUT_QUE_EMPTY) dwCheck = 0;
  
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
static int32_t Input_Button_Action(InputAppCmd_t *p_cmd)
{
  uint32_t dwCurrentSqState = 0; // 현재 시퀀스 상태를 저장할 변수
  
  //Button Press Act.
  switch(p_cmd->payload.eBtnEvent)
  {
  case BTN_EVENT_SHORT_PRESS:

    // 짧게 눌렸을 때: 현재 시퀀스 상태를 확인하여 동작을 결정
    SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, &dwCurrentSqState);
    
    
    switch(dwCurrentSqState)
    {
    case staSQ_IDLE:
      SequenceManager_SendCmd(SEQ_CMD_START_SEQUENCE, NULL);
      break;
    case staSQ_COD_IN:
      SequenceManager_SendCmd(SEQ_CMD_EVENT_CODE_CHIP_IN, NULL);
      break;
    case staSQ_CST_IN:
      SequenceManager_SendCmd(SEQ_CMD_EVENT_CASSETTE_IN, NULL);
      break;
    case staSQ_SMPL_IN:
      SequenceManager_SendCmd(SEQ_CMD_EVENT_SAMPLE_IN, NULL);
      break;
    case staSQ_INCU_RN:
      SequenceManager_SendCmd(SEQ_CMD_EVENT_INCUBATION_END, NULL);
      break;
    case staSQ_ANALYZING:
      SequenceManager_SendCmd(SEQ_CMD_EVENT_ANALYSIS_END, NULL);
      break;
    case staSQ_RES_RN:
      SequenceManager_SendCmd(SEQ_CMD_ABORT_SEQUENCE, NULL);
      break;
    default:
      break;
    }
        
    break;
  case BTN_EVENT_LONG_PRESS:
    
    // 길게 눌렸을 때: 시스템 강제 종료 로직을 수행
    // 예: Power_Latch_Off();
    SystemControl_Cmd_PowerOff();
    
    break;
  default:
    break;
  }
  
  return 0;
}

#if 0
static int32_t Input_Button_Action(InputAppCmd_t *p_cmd)
{
  uint32_t dwCurrentSqState = 0; // 현재 시퀀스 상태를 저장할 변수
  
  //Button Press Act.
  switch(p_cmd->payload.eBtnEvent)
  {
  case BTN_EVENT_SHORT_PRESS:

    // 짧게 눌렸을 때: 현재 시퀀스 상태를 확인하여 동작을 결정
    SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, &dwCurrentSqState);
    
    // 샘플 주입 대기 상태에서 버튼이 눌리면 -> 인큐베이션 시작
    if(dwCurrentSqState == staSQ_SMPL_IN) SequenceManager_SendCmd(SEQ_CMD_EVENT_SAMPLE_IN, NULL);
    // IDLE 상태에서 버튼이 눌리면 -> 새로운 시퀀스 시작
    else if(dwCurrentSqState == staSQ_IDLE) SequenceManager_SendCmd(SEQ_CMD_START_SEQUENCE, NULL);
    //그 외 다른 상태에서는 Short Press를 무시
    else;
    
    break;
  case BTN_EVENT_LONG_PRESS:
    
    // 길게 눌렸을 때: 시스템 강제 종료 로직을 수행
    // 예: Power_Latch_Off();
    SystemControl_Cmd_PowerOff();
    
    break;
  default:
    break;
  }
  
  return 0;
}
#endif

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t Input_CodeChipInsertRemove_Action(InputAppCmd_t *p_cmd)
{
  uint32_t dwCurrentSqState = 0; 

  // 짧게 눌렸을 때: 현재 시퀀스 상태를 확인하여 동작을 결정
  SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, &dwCurrentSqState);
  
  switch(p_cmd->payload.eDeviceState)
  {
  case DEVICE_STATE_INSERTED:
    
    
    if(dwCurrentSqState == staSQ_COD_IN) SequenceManager_SendCmd(SEQ_CMD_EVENT_CODE_CHIP_IN, NULL);
    //그 외 다른 상태에서는 Short Press를 무시
    //HW_Test_Err_Input(1);
    
    break;
  case DEVICE_STATE_REMOVED:
    
    if(dwCurrentSqState != staSQ_IDLE)
    {
      SequenceManager_SendCmd(SEQ_CMD_ABORT_SEQUENCE, NULL);    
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
static int32_t Input_CassetteInertRemove_Action(InputAppCmd_t *p_cmd)
{
  uint32_t dwCurrentSqState = 0; // 현재 시퀀스 상태를 저장할 변수
  
  // 짧게 눌렸을 때: 현재 시퀀스 상태를 확인하여 동작을 결정
  SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, &dwCurrentSqState);

  //Button Press Act.
  switch(p_cmd->payload.eDeviceState)
  {
  case DEVICE_STATE_INSERTED:    
    if(dwCurrentSqState == staSQ_CST_IN) SequenceManager_SendCmd(SEQ_CMD_EVENT_CASSETTE_IN, NULL);
    //그 외 다른 상태에서는 Short Press를 무시
    
    //HW_Test_Err_Input(2);
    
    break;
    
  case DEVICE_STATE_REMOVED:
    //카세트가 제거 됨
    
    if(dwCurrentSqState != staSQ_IDLE) SequenceManager_SendCmd(SEQ_CMD_ABORT_SEQUENCE, NULL);
    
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

#if 0
static int32_t Input_BLE_Link_Action(InputAppCmd_t *p_cmd)
{
  //uint32_t dwCurrentBleState = 0; 
  
  switch(p_cmd->payload.eDeviceState)
  {
  case DEVICE_STATE_INSERTED:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BLE_STA, staBLE_CONEC);
    Display_SetLedState(LED_ID_BLE, LED_STATE_ON, 0);
    
    break;
  case DEVICE_STATE_REMOVED:
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BLE_STA, staBLE_DISCON);
    Display_SetLedState(LED_ID_BLE, LED_STATE_BLINK, BLE_LED_BLINK_TIME_MS);
    
    break;
    
  default:
    break;
  }
  
  
  return 0;
}
#endif

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t Input_BAT_Action(InputAppCmd_t *p_cmd)
{
  switch(p_cmd->payload.eBatEvent)
  {
  case BAT_LVL_3:
    
    Display_SetLedState(LED_ID_BAT_3, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_BAT_2, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_BAT_1, LED_STATE_ON, 0);
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BAT_STA, staBAT_3);
    
    break;
  case BAT_LVL_2:

    Display_SetLedState(LED_ID_BAT_3, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_BAT_2, LED_STATE_ON, 0);
    Display_SetLedState(LED_ID_BAT_1, LED_STATE_ON, 0);
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BAT_STA, staBAT_2);

    break;
  case BAT_LVL_1:

    Display_SetLedState(LED_ID_BAT_3, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_BAT_2, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_BAT_1, LED_STATE_ON, 0);
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BAT_STA, staBAT_1);

    break;
  case BAT_LVL_0:
    
    Display_SetLedState(LED_ID_BAT_3, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_BAT_2, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_BAT_1, LED_STATE_BLINK, BAT_LED_BLINK_TIME_MS);
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BAT_STA, staBAT_BLNK_1);
    
    break;
  default:

    Display_SetLedState(LED_ID_BAT_3, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_BAT_2, LED_STATE_OFF, 0);
    Display_SetLedState(LED_ID_BAT_1, LED_STATE_OFF, 0);

    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BAT_STA, staBAT_OFF);
    
    SystemControl_Cmd_PowerOff();
    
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
static void Power_Action(uint32_t dwONnOFF)
{
  if(dwONnOFF)
  {
    Display_SetLedState(LED_ID_POWER, LED_STATE_ON, 0);
  }
  else
  {
    Display_SetLedState(LED_ID_POWER, LED_STATE_OFF, 0);
  }
  
}



//-----------------------------------------------------------------------------
//System Control Cmd 
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t SysCTRL_LED_Current_Setting(set_Led_Current_t *p_tSetData)
{
  uint16_t wAddress;
  int32_t dwCheck = 0;
  // LED 전류 값을 SystemData의 ROM 캐시에 기록
  // 실제 저장은 SYS_CMD_SAVE_SETTING_DATA 명령으로 수행
  
  wAddress = IDDD_DBA_REG_ROM_LED1 + p_tSetData->wLED_ID;
  
  dwCheck = SystemData_Write(wAddress, (uint32_t)p_tSetData->wLED_Current);
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t SysCTRL_ScanRun(uint32_t dwScanCnt)
{
  // SystemData에 저장된 파라미터들을 읽어와서 분석을 실행
  uint32_t opt_ch, led_on_time, adc_trigger_time, led_current;
  uint16_t scan_count = dwScanCnt; // 스캔 횟수는 고정값 또는 설정값으로 변경 가능

  SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SEL_OPT_CH, &opt_ch);
  SystemData_Read(IDDD_DBA_REG_LED_ON_TIME, &led_on_time);
  SystemData_Read(IDDD_DBA_REG_PD_SCAN_TIME, &adc_trigger_time); 
  SystemData_Read(IDDD_DBA_REG_ROM_LED1 + opt_ch, &led_current);
  
  // Analysis 모듈에 단일 스캔 실행을 명령
  Analysis_Single_Run(opt_ch, scan_count, led_on_time, adc_trigger_time, led_current);
  
  return 0;
}


//------------------------------------------------------------------------------
//Single Scan Result -----------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
int32_t Analysis_Receive_ScanData(uint32_t *p_dwOPT_Ch, uint32_t *p_dwReadCnt, 
                                  uint32_t *p_dwReadMemBlock);


  */
static int32_t SingleScanResult_Printf(void)
{
  int32_t dwCheck = 0;
  uint32_t dwOPT_CH, dwScanCnt, dwLen, dwCnt;
  uint32_t dwDataBuf[30];
  static Result_Print_State_t eResultPrintState = RESULT_PRINT_STATE_CMD_WAIT;
  static char ResultStr[128];
  
  switch(eResultPrintState)
  {
  case RESULT_PRINT_STATE_CMD_WAIT:

    dwCheck = Analysis_Receive_ScanData(&dwOPT_CH, &dwScanCnt, dwDataBuf);
    if(dwCheck == ANALYSIS_SUCCESS)
    {
      memset(ResultStr, 0, sizeof(ResultStr));
      
      snprintf((char *)ResultStr, 128,                  "<trfrun Result: OPT_CH[%d] ScanCnt[%d]\r\n", dwOPT_CH, dwScanCnt);
      
      for(dwCnt = 0; dwCnt < dwScanCnt ; dwCnt++)
      {
        dwLen = strlen(ResultStr);
        snprintf((char *)&ResultStr[dwLen], 128,        "Num[%2d] : %d\r\n", dwCnt+1, dwDataBuf[dwCnt]);
      }
      
      eResultPrintState = RESULT_PRINT_STATE_START;
    }
    
    break;
  case RESULT_PRINT_STATE_START:
    
    dwLen = strlen(ResultStr);
    
    dwCheck = MainCom_If_Print((uint8_t *)ResultStr, dwLen);
    if(dwCheck == MAIN_COM_SUCCESS)
    {
      eResultPrintState = RESULT_PRINT_STATE_CMD_WAIT;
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

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */



//------------------------------------------------------------------------------
//g_SytemControlCmdQueHandle, SystemControlCmd_t, SYS_CTRL_CMD_QUE_SZ
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void SystemControl_App_Que_Init(void)
{
  //Analysis App Use Cmd Que
  g_SytemControlCmdQueHandle.dwCircHead = 0;
  g_SytemControlCmdQueHandle.dwCircTail = 0;
  g_SytemControlCmdQueHandle.dwQueCnt = 0;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_App_Cmd_Put(SystemControlCmd_t *p_tPutCmd)
{
  if(p_tPutCmd == NULL) return SYS_CTRL_APP_SYSTEM_ERR;
  
  if(g_SytemControlCmdQueHandle.dwQueCnt >= SYS_CTRL_CMD_QUE_SZ) return SYS_CTRL_QUE_FULL;
  
  g_SytemControlCmdQueHandle.tCmdBuf[g_SytemControlCmdQueHandle.dwCircHead] = *p_tPutCmd;
  
  g_SytemControlCmdQueHandle.dwCircHead = 
    (g_SytemControlCmdQueHandle.dwCircHead  + 1) % SYS_CTRL_CMD_QUE_SZ;
 
  g_SytemControlCmdQueHandle.dwQueCnt++;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_App_Cmd_Get(SystemControlCmd_t *p_tGetCmd)
{
  int32_t result = SYS_CTRL_QUE_EMPTY;
  
  if(p_tGetCmd == NULL) return SYS_CTRL_APP_SYSTEM_ERR;
  
  if(g_SytemControlCmdQueHandle.dwQueCnt > 0 )
  {
    
    *p_tGetCmd = g_SytemControlCmdQueHandle.tCmdBuf[g_SytemControlCmdQueHandle.dwCircTail];
    
    g_SytemControlCmdQueHandle.dwCircTail 
      = ( g_SytemControlCmdQueHandle.dwCircTail + 1) % SYS_CTRL_CMD_QUE_SZ;
    
    g_SytemControlCmdQueHandle.dwQueCnt--;
    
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
int32_t SystemControl_App_CmdQue_IsDataCnt(void)
{
  return g_SytemControlCmdQueHandle.dwQueCnt;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
