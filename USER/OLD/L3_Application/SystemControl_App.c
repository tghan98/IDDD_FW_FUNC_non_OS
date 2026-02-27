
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

//HW
#include "IDDD_LED_CTRL_Drv.h"

//Interface
#include "Input_Interface.h"
#include "SequenceManager_Interface.h"
#include "SystemData.h"
#include "hs_Button_Drv.h" // BtnEvent_t enum을 사용하기 위해 포함
#include "Display_Interface.h"
#include "Analysis_Interface.h" 
#include "Storage_Interface.h"

/* Const --------------------------------------------------------------------- */

//OS
#define SYS_CTRL_CMD_QUE_SZ             10


//Other
#define BLE_LED_BLINK_TIME_MS           1000
#define BAT_LED_BLINK_TIME_MS           1000

/* Extern --------------------------------------------------------------------*/



#define SYS_CTRL_APP_ERR                        hsGlobalErrorBlocking_2nd
/* Private variables ---------------------------------------------------------*/

//OS
static QueueHandle_t g_system_control_queue = NULL;
static TaskHandle_t  g_system_control_task_handle = NULL;

//Normal

/* Private function prototypes -----------------------------------------------*/

static void SystemControl_Task(void *p_vParam);


static int32_t SystemControl_Main_CmdRun(SystemControlCmd_t *p_tRunCmd);

static int32_t InputCmd_Process(void);



static int32_t Input_Button_Action(InputCmd_t *p_cmd);

static int32_t Input_CodeChipInsertRemove_Action(InputCmd_t *p_cmd);
static int32_t Input_CassetteInertRemove_Action(InputCmd_t *p_cmd);
static int32_t Input_BLE_Link_Action(InputCmd_t *p_cmd);
static int32_t Input_BAT_Action(InputCmd_t *p_cmd);



static int32_t SysCTRL_LED_Current_Setting(set_Led_Current_t *p_tSetData);
static int32_t SysCTRL_ScanRun(void);

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None SYS_CTRL_CMD_QUE_SZ
  */
int32_t SystemControl_App_CreateTask(uint32_t priority, uint16_t stack_size_words)
{
  BaseType_t status;
  
  g_system_control_queue = xQueueCreate(SYS_CTRL_CMD_QUE_SZ, sizeof(SystemControlCmd_t));
  if(g_system_control_queue == NULL) return -1;
  
  status = xTaskCreate(SystemControl_Task, "SysCtrlApp", stack_size_words, NULL, 
                       priority, &g_system_control_task_handle);
  if(status != pdPASS) return -2;
  
  return 0;
}
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
QueueHandle_t SysCTRL_App_GetQueueHandle(void)
{
  return g_system_control_queue;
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
static void SystemControl_Task(void *p_vParam)
{
  int32_t dwCheck = 0;
  SystemControlCmd_t MainRunCmd;
  
  for(;;)
  {
    //System Control Command Run 
    dwCheck = SystemControl_Main_CmdRun(&MainRunCmd);
    if(dwCheck) SYS_CTRL_APP_ERR(dwCheck);
    
    //Input & Sensor Processing 
    dwCheck = InputCmd_Process();
    if(dwCheck) SYS_CTRL_APP_ERR(dwCheck);
    
    vTaskDelay(pdMS_TO_TICKS(50));
  }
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
static int32_t SystemControl_Main_CmdRun(SystemControlCmd_t *p_tRunCmd)
{
  int32_t dwCheck = 0;
  
  while( xQueueReceive(g_system_control_queue, p_tRunCmd, 0) == pdPASS)
  {
    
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
      
      dwCheck = SysCTRL_ScanRun();
      
      break;
    case SYS_CMD_SAVE_SETTING_DATA:
      // Storage 모듈에 현재 설정 값을 EEPROM에 저장하도록 요청
      // 이 함수는 요청만 보내고 즉시 반환
      //Storage_SaveSettingData();
      
      break;
    case SYS_CMD_AUTO_POWER_OFF:
      
      // 시스템을 종료하는 최종 절차를 수행
      // 1. 모든 태스크에 종료 신호 전송
      // 2. 모든 LED 끄기
      // 3. 주변 장치 전원 차단
      // 4. Power Latch GPIO를 제어하여 시스템 전원 완전 차단
      // HW_PowerLatch_Off(); // (가상의 함수)
      
      break;
      
    default:
      break;
    }
    
  }
  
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
  InputCmd_t tGetCmd;
  int32_t dwCheck = 0;
  
  // 1. 큐에 쌓인 모든 입력 이벤트를 처리하기 위해 while 루프를 사용
  while( (dwCheck = IDDD_InputCmd_Get(&tGetCmd,0)) == 0)
  {
    switch(tGetCmd.dwCmd)
    {
    case cmdINPUT_BUTTON:
      
      //Input Button Act.
      Input_Button_Action(&tGetCmd);
            
      break;
    case cmdINPUT_CODECHIP:
      
      //Code Chip Insert Act.
      Input_CodeChipInsertRemove_Action(&tGetCmd);
      
      break;
    case cmdINPUT_CASSTTE:
      
      //Cassette Insert Act.
      Input_CassetteInertRemove_Action(&tGetCmd);
      
      
      break;
    case cmdINPUT_BLE_CONECT:
      
      //BLE Connection Act.
      Input_BLE_Link_Action(&tGetCmd);
      
      break;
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
      
      SystemControl_Cmd_PowerOff(NULL);
            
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
static int32_t Input_Button_Action(InputCmd_t *p_cmd)
{
  uint32_t dwCurrentSqState = 0; // 현재 시퀀스 상태를 저장할 변수
  
  //Button Press Act.
  switch((BtnEvent_t)p_cmd->dwData[0])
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
static int32_t Input_CodeChipInsertRemove_Action(InputCmd_t *p_cmd)
{
  uint32_t dwCurrentBleState = 0; 
  
  switch((BtnEvent_t)p_cmd->dwData[0])
  {
  case BTN_EVENT_PRESSED:
    
    // 짧게 눌렸을 때: 현재 시퀀스 상태를 확인하여 동작을 결정
    SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, &dwCurrentBleState);
    
    if(dwCurrentBleState == staSQ_COD_IN) SequenceManager_SendCmd(SEQ_CMD_EVENT_CODE_CHIP_IN, NULL);
    //그 외 다른 상태에서는 Short Press를 무시
    
    break;
  //  BTN_EVENT_SHORT_PRESS & BTN_EVENT_RELEASE일때는 Remove
  case BTN_EVENT_SHORT_PRESS:  
  case BTN_EVENT_RELEASE:
    SequenceManager_SendCmd(SEQ_CMD_ABORT_SEQUENCE, NULL);    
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
static int32_t Input_CassetteInertRemove_Action(InputCmd_t *p_cmd)
{
  uint32_t dwCurrentSqState = 0; // 현재 시퀀스 상태를 저장할 변수
  
  //Button Press Act.
  switch((BtnEvent_t)p_cmd->dwData[0])
  {
  case BTN_EVENT_PRESSED:

    // 짧게 눌렸을 때: 현재 시퀀스 상태를 확인하여 동작을 결정
    SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, &dwCurrentSqState);
    
    if(dwCurrentSqState == staSQ_CST_IN) SequenceManager_SendCmd(SEQ_CMD_EVENT_CASSETTE_IN, NULL);
    //그 외 다른 상태에서는 Short Press를 무시
    else;
    
    break;
  case BTN_EVENT_SHORT_PRESS:
  case BTN_EVENT_RELEASE:
    //카세트가 제거 됨
    SequenceManager_SendCmd(SEQ_CMD_ABORT_SEQUENCE, NULL);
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
static int32_t Input_BLE_Link_Action(InputCmd_t *p_cmd)
{
  //uint32_t dwCurrentBleState = 0; 
  
  switch((BtnEvent_t)p_cmd->dwData[0])
  {
  case BTN_EVENT_PRESSED:
    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BLE_STA, staBLE_CONEC);
    Display_SetLedState(LED_ID_BLE, LED_STATE_ON, 0);
    
    break;
  case BTN_EVENT_SHORT_PRESS:
  case BTN_EVENT_RELEASE:    
    SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_BLE_STA, staBLE_DISCON);
    Display_SetLedState(LED_ID_BLE, LED_STATE_BLINK, BLE_LED_BLINK_TIME_MS);
    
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
static int32_t Input_BAT_Action(InputCmd_t *p_cmd)
{
  switch((Battery_Level_t)p_cmd->dwData[0])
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
    
    SystemControl_Cmd_PowerOff(NULL);
    
    break;
  }
  
  return 0;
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
static int32_t SysCTRL_ScanRun(void)
{
  // SystemData에 저장된 파라미터들을 읽어와서 분석을 실행
  uint32_t opt_ch, led_on_time, adc_trigger_time, led_current;
  uint16_t scan_count = 20; // 스캔 횟수는 고정값 또는 설정값으로 변경 가능

  SystemData_Read(IDDD_DBA_REG_ADDRESS_RAM_SEL_OPT_CH, &opt_ch);
  SystemData_Read(IDDD_DBA_REG_LED_ON_TIME, &led_on_time);
  SystemData_Read(IDDD_DBA_REG_PD_SCAN_TIME, &adc_trigger_time); 
  SystemData_Read(IDDD_DBA_REG_ROM_LED1 + opt_ch, &led_current);
  
  // Analysis 모듈에 단일 스캔 실행을 명령
  Analysis_Single_Run(opt_ch, scan_count, led_on_time, adc_trigger_time, led_current);
  
  return 0;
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



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
