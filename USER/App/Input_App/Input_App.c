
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
#include "Input_App.h"
#include "string.h"

//HW
#include "User_HAL_Drv.h"
    
//Handle 
  
/* Const --------------------------------------------------------------------- */

#define INPUT_CMD_QUE_SZ                      (20L)

#define BAT_SCAN_CYCLE_MSEC                   (100L)  
    
//Other
// 배터리 레벨 ADC 값 정의 (12비트 ADC, Vref=3.3V 기준)
#define IDDD_BAT_3_VOLT                   2420  // 3.9V 이상일 때 (3칸)
#define IDDD_BAT_2_VOLT                   2296  // 3.7V 이상일 때 (2칸)
#define IDDD_BAT_1_VOLT                   2172  // 3.5V 이상일 때 (1칸)

// 배터리 강제 종료 ADC 값 정의 (3.3V 기준)
#define IDDD_BAT_FORCE_SHUTDOWN_VOLT      2048 // Corresponds to 3.3V   


//Typedef
typedef struct
{
  InputAppCmd_t tCmdBuf[INPUT_CMD_QUE_SZ];
  
  uint32_t dwCircHead;
  uint32_t dwCircTail;
  uint32_t dwQueCnt;
  
}InputAppCmdQue_t;


/* Extern --------------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/
//Normal
static InputAppCmdQue_t g_InputAppCmdQueHandle;

static ButtonAppState_t g_eBtnScanState;
static BatLvlScanAppState_t g_eBatLvlScanState;

static hsButton_t g_start_button;
static hsButton_t g_codechip_sensor;
static hsButton_t g_cassette_sensor;
//static hsButton_t g_BLE_Connect_Check;




/* Private function prototypes -----------------------------------------------*/


static void Input_Cmd_Que_Init(void);


static int32_t Input_Pin_Checker_App(void);
static int32_t Battery_Level_Run(void);


static int32_t Send_Input_Event(Input_Cmd_t cmd_type, void* p_payload);

// 중복 코드를 제거하기 위한 헬퍼 함수
static int32_t CheckAnd_ShortLong_SendEvent(hsButton_t* pButton, Input_Cmd_t cmd_type);
static int32_t CheckAnd_PressRelease_SendEvent(hsButton_t* pButton, Input_Cmd_t cmd_type);

//int32_t StartStopButton_Run(hsButton_t *p_Button_Drv, InputCmd_t *p_tCmd);
//int32_t CodeChipButton_Run(hsButton_t *p_Button_Drv, InputCmd_t *p_tCmd);
//int32_t CassetteButton_Run(hsButton_t *p_Button_Drv, InputCmd_t *p_tCmd);

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  InputApp의 태스크와 큐를 생성합니다. L2 인터페이스에서 호출 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Input_App_Init(void)
{
  int32_t dwCheck  = 0;
  
  Input_Cmd_Que_Init();
  
  g_eBtnScanState = BTN_STATE_INIT;
  g_eBatLvlScanState = BAT_SCAN_STATE_INIT;
  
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
void Input_App_Task(void)
{
  Input_Pin_Checker_App();
  
  //Battery_Level_Run();
  
}

/**
  * @brief  중복 코드를 제거한 헬퍼 함수 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t CheckAnd_ShortLong_SendEvent(hsButton_t* pButton, Input_Cmd_t cmd_type)
{
  // 전역 변수 대신 안전한 지역 변수 사용
  int32_t dwCheck;
  BtnEvent_t event = hsButton_Update_ShortLong(pButton);
  
  if (event != BTN_EVENT_NONE)
  {
  
    //dwCheck = Input_Cmd_Put(&tCmd);
    dwCheck = Send_Input_Event(cmd_type, &event);
    //INPUT_QUE_FULL은 치명적인 에러로 보지 않는다.
    if( (dwCheck != INPUT_APP_SUCCESS) && (dwCheck != INPUT_QUE_FULL) ) return dwCheck;
  
  }
  
  dwCheck = INPUT_APP_SUCCESS;
  
  return dwCheck;
}

/**
  * @brief  중복 코드를 제거한 헬퍼 함수 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t CheckAnd_PressRelease_SendEvent(hsButton_t* pButton, Input_Cmd_t cmd_type)
{
  // 전역 변수 대신 안전한 지역 변수 사용
  int32_t dwCheck;
  BtnEvent_t event = hsButton_Update_Pressed_Release(pButton);
  
  if (event != BTN_EVENT_NONE)
  {
  
    //dwCheck = Input_Cmd_Put(&tCmd);
    dwCheck = Send_Input_Event(cmd_type, &event);
    if(dwCheck) HW_LowCode_Error(dwCheck);
    //INPUT_QUE_FULL은 치명적인 에러로 보지 않는다.
    if( (dwCheck != INPUT_APP_SUCCESS) && (dwCheck != INPUT_QUE_FULL) ) return dwCheck;
  
  }
  
  dwCheck = INPUT_APP_SUCCESS;
  
  return dwCheck;
}


/**
  * @brief  Button App
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t Input_Pin_Checker_App(void)
{
  int32_t dwCheck = 0;
  //BtnEvent_t event;
  
  switch(g_eBtnScanState)
  {
  case BTN_STATE_INIT:
    
    hsButton_Init(&g_start_button,     PC_SW_SIG_GPIO_Port, PC_SW_SIG_Pin,   GPIO_PIN_SET, 3000);
    hsButton_Init(&g_codechip_sensor,  CC_IN_CK_GPIO_Port,  CC_IN_CK_Pin,    GPIO_PIN_RESET, 1000);
    hsButton_Init(&g_cassette_sensor,  INSERT_SW_GPIO_Port, INSERT_SW_Pin,   GPIO_PIN_SET, 500);
    //hsButton_Init(&g_BLE_Connect_Check,BLE_C_CK_GPIO_Port,  BLE_C_CK_Pin,    GPIO_PIN_SET, 500);
    
    g_eBtnScanState = BTN_STATE_SCAN;
    
    
    //event = BTN_EVENT_RELEASE;
    //Send_Input_Event(cmdINPUT_BLE_CONECT, &event);
    
    break;
    
  case BTN_STATE_SCAN:    
     // 헬퍼 함수를 사용하여 중복 제거 및 안전한 이벤트 처리
    CheckAnd_ShortLong_SendEvent(&g_start_button,    cmdINPUT_BUTTON);
    CheckAnd_PressRelease_SendEvent(&g_codechip_sensor, cmdINPUT_CODECHIP);
    CheckAnd_PressRelease_SendEvent(&g_cassette_sensor, cmdINPUT_CASSTTE);
    //CheckAnd_PressRelease_SendEvent(&g_BLE_Connect_Check, cmdINPUT_BLE_CONECT);
    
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
  * @retval None g_eBatLvlScanState, BAT_SCAN_CYCLE_MSEC
  */
static int32_t Battery_Level_Run(void)
{
  int32_t dwCheck = 0;
  uint32_t adc_value = 0;
  Battery_Level_t current_level;
  //InputAppCmd_t local_cmd;
  
  static uint32_t dwLast_Run_Tick = 0;
  
  // 이전에 전송한 배터리 레벨을 기억하기 위한 static 변수
  // 0xFF와 같이 유효하지 않은 값으로 초기화하여 처음에는 무조건 전송하도록 함
  static Battery_Level_t last_sent_level = BAT_LVL_MAX;
  
  uint32_t current_tick = HAL_GetTick();
  uint32_t elapsed_ms = current_tick - dwLast_Run_Tick;
  
  switch(g_eBatLvlScanState)
  {
  case BAT_SCAN_STATE_INIT:
    
    
    g_eBatLvlScanState = BAT_SCAN_STATE_START;
    //g_eBatLvlScanState = BAT_SCAN_STATE_INIT;
    
    break;
  case BAT_SCAN_STATE_START:
    
    if(elapsed_ms >= BAT_SCAN_CYCLE_MSEC)
    {
      dwCheck = IDDD_ADC_Manager_Start_Polling();
      if(dwCheck == ADC_MAN_SUCCESS)
      {
        g_eBatLvlScanState = BAT_SCAN_STATE_END;
        dwLast_Run_Tick = current_tick;
      }
    }
    
    break;
  case BAT_SCAN_STATE_END:
    
    dwCheck = IDDD_ADC_Manager_Get_Polling_Result(&adc_value);
    if(dwCheck == ADC_MAN_SUCCESS)
    {
      g_eBatLvlScanState = BAT_SCAN_STATE_START;
      
     if(adc_value < IDDD_BAT_FORCE_SHUTDOWN_VOLT)
     {
       //local_cmd.tCmdType = cmdINPUT_FORCE_SHUTDOWN;
       //Input_Cmd_Put(&local_cmd);
       Send_Input_Event(cmdINPUT_FORCE_SHUTDOWN, NULL);
     }
     else
     {
       if (adc_value >= IDDD_BAT_3_VOLT) current_level = BAT_LVL_3;
       else if (adc_value >= IDDD_BAT_2_VOLT) current_level = BAT_LVL_2;
       else if (adc_value >= IDDD_BAT_1_VOLT) current_level = BAT_LVL_1;
       else current_level = BAT_LVL_0;
       
       if(last_sent_level != current_level)
       {
         
         Send_Input_Event(cmdINPUT_BAT_LVL, &current_level);
         
         last_sent_level = current_level;
       }
     }
     
     g_eBatLvlScanState = BAT_SCAN_STATE_START;
     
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
static void Input_Cmd_Que_Init(void)
{
  g_InputAppCmdQueHandle.dwCircHead = 0;
  g_InputAppCmdQueHandle.dwCircTail = 0;
  g_InputAppCmdQueHandle.dwQueCnt = 0;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Input_Cmd_Put(InputAppCmd_t *p_tPutCmd)
{
  if(p_tPutCmd == NULL) return INPUT_APP_SYSTEM_ERR;
  
  if(g_InputAppCmdQueHandle.dwQueCnt >= INPUT_CMD_QUE_SZ) return INPUT_QUE_FULL;
  
  g_InputAppCmdQueHandle.tCmdBuf[g_InputAppCmdQueHandle.dwCircHead] = *p_tPutCmd;
  
  g_InputAppCmdQueHandle.dwCircHead = 
    (g_InputAppCmdQueHandle.dwCircHead  + 1) % INPUT_CMD_QUE_SZ;
 
  g_InputAppCmdQueHandle.dwQueCnt++;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t Send_Input_Event(Input_Cmd_t cmd_type, void* p_payload)
{
  InputAppCmd_t new_cmd;
  
  
  memset(&new_cmd.payload, 0, sizeof(new_cmd.payload)); // payload를 0으로 초기화
  new_cmd.tCmdType = cmd_type;
  
  if(p_payload != NULL)
  {
    switch (cmd_type)
    {
    case cmdINPUT_BUTTON:
      
      new_cmd.payload.eBtnEvent = *(BtnEvent_t*)p_payload;
      
      break;
      
    case cmdINPUT_CODECHIP:
    case cmdINPUT_CASSTTE:
    case cmdINPUT_BLE_CONECT:
      
      new_cmd.payload.eBtnEvent = *(BtnEvent_t*)p_payload;
      // payload의 eDeviceState 멤버에 값을 할당
      // hsButton_Update()가 BtnEvent_t를 반환하므로 타입 캐스팅이 필요할 수 있습
      switch(new_cmd.payload.eBtnEvent )
      {
      case BTN_EVENT_PRESSED:
        new_cmd.payload.eDeviceState = DEVICE_STATE_INSERTED;
        //HW_Test_Err_Input(1);
        
        break;
      case BTN_EVENT_RELEASE:
        new_cmd.payload.eDeviceState  = DEVICE_STATE_REMOVED;
        //HW_Test_Err_Input(2);
        break;
      default:
        break;
      }
      
      break;
    case cmdINPUT_BAT_LVL:
      new_cmd.payload.eBatEvent = *(Battery_Level_t*)p_payload;
      break; 
      
    default:
      
      //No ACT.
      //return INPUT_APP_SUCCESS;
      break;
    }
  
  }
  
  return Input_Cmd_Put(&new_cmd);
}




/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Input_Cmd_Get(InputAppCmd_t *p_tGetCmd)
{
  int32_t result = INPUT_QUE_EMPTY;
  
  if(p_tGetCmd == NULL) return INPUT_APP_SYSTEM_ERR;
  
  if(g_InputAppCmdQueHandle.dwQueCnt > 0 )
  {
    
    *p_tGetCmd = g_InputAppCmdQueHandle.tCmdBuf[g_InputAppCmdQueHandle.dwCircTail];
    
    g_InputAppCmdQueHandle.dwCircTail 
      = ( g_InputAppCmdQueHandle.dwCircTail + 1) % INPUT_CMD_QUE_SZ;
    
    g_InputAppCmdQueHandle.dwQueCnt--;
    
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
int32_t Input_CmdQue_IsDataCnt(void)
{
  return g_InputAppCmdQueHandle.dwQueCnt;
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
