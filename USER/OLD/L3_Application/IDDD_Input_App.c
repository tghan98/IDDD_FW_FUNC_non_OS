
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
#include "IDDD_Input_App.h"

//HW
#include "HS_Button_Drv.h"
#include "IDDD_ADC_Manager.h"

//Handle 
#include "Input_Interface.h"
  
/* Const --------------------------------------------------------------------- */

//OS
#define IDDD_INPUT_RUN_TICK_MS                (20L) //20msec
#define INPUT_CMD_QUE_SZ                      (10L)

//Other
// 배터리 레벨 ADC 값 정의 (12비트 ADC, Vref=3.3V 기준)
#define IDDD_BAT_3_VOLT                   2420  // 3.9V 이상일 때 (3칸)
#define IDDD_BAT_2_VOLT                   2296  // 3.7V 이상일 때 (2칸)
#define IDDD_BAT_1_VOLT                   2172  // 3.5V 이상일 때 (1칸)

// 배터리 강제 종료 ADC 값 정의 (3.3V 기준)
#define IDDD_BAT_FORCE_SHUTDOWN_VOLT      2048    



#define IDDD_INPUT_ERR                         hsGlobalErrorBlocking_2nd

/* Extern --------------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/

//OS
// --- 내부 전용(static) 전역 변수 ---
static TaskHandle_t  g_input_task_handle = NULL;
static QueueHandle_t g_input_queue = NULL; // L3가 큐를 직접 소유

//Normal
static hsButton_t g_start_button;
static hsButton_t g_codechip_sensor;
static hsButton_t g_cassette_sensor;

static hsButton_t g_BLE_Connect_Check;


/* Private function prototypes -----------------------------------------------*/
void IDDD_Input_Task(void *p_vParam);

// 중복 코드를 제거하기 위한 헬퍼 함수
static void CheckAndSendEvent(hsButton_t* pButton, Input_Cmd_t cmd_type);

int32_t Battery_Level_Run(void);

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
int32_t IDDD_Input_App_CreateTask(uint32_t priority, uint16_t stack_size_words)
{
  BaseType_t status;
  int32_t dwCheck = 0;
  
   // 1. 큐를 먼저 생성
  g_input_queue = xQueueCreate(INPUT_CMD_QUE_SZ, sizeof(InputCmd_t));
  if(g_input_queue == NULL) return -1;
  
  
  status =  xTaskCreate(IDDD_Input_Task, "InputApp", stack_size_words, NULL, 
                        priority, &g_input_task_handle);
  if(status != pdPASS) return -2;
  
  return dwCheck;
}

/**
  * @brief  생성된 큐의 핸들을 반환합니다. L2 인터페이스에서 사용 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
QueueHandle_t IDDD_Input_App_GetQueueHandle(void)
{
  return g_input_queue;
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
void IDDD_Input_Task(void *p_vParam)
{
  int32_t dwCheck = 0;
  
   hsButton_Init(&g_start_button,     PC_SW_SIG_GPIO_Port, PC_SW_SIG_Pin,   GPIO_PIN_SET, 3000);
   hsButton_Init(&g_codechip_sensor,  CC_IN_CK_GPIO_Port,  CC_IN_CK_Pin,    GPIO_PIN_RESET, 500);
   hsButton_Init(&g_cassette_sensor,  INSERT_SW_GPIO_Port, INSERT_SW_Pin,   GPIO_PIN_SET, 500);
   hsButton_Init(&g_BLE_Connect_Check,BLE_C_CK_GPIO_Port,  BLE_C_CK_Pin,    GPIO_PIN_SET, 500);
   
  for(;;)
  {
     // 헬퍼 함수를 사용하여 중복 제거 및 안전한 이벤트 처리
    CheckAndSendEvent(&g_start_button,    cmdINPUT_BUTTON);
    CheckAndSendEvent(&g_codechip_sensor, cmdINPUT_CODECHIP);
    CheckAndSendEvent(&g_cassette_sensor, cmdINPUT_CASSTTE);
    CheckAndSendEvent(&g_BLE_Connect_Check, cmdINPUT_BLE_CONECT);
    
    // TODO: 배터리 레벨 체크 로직 추가
    // dwCheck = Battery_Level_Run(&g_tSendCmd);
    // if(dwCheck) IDDD_INPUT_ERR(dwCheck);
    dwCheck = Battery_Level_Run();
    if(dwCheck != 0 && dwCheck != OS_QUE_FULL) // 큐 Full 에러는 치명적이지 않으므로 제외
    {
      IDDD_INPUT_ERR(dwCheck);
    }
    
    vTaskDelay(pdMS_TO_TICKS(IDDD_INPUT_RUN_TICK_MS));
 
  }
}

//------------------------------------------------------------------------------
/**
  * @brief  중복 코드를 제거한 헬퍼 함수 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void CheckAndSendEvent(hsButton_t* pButton, Input_Cmd_t cmd_type)
{
  // 전역 변수 대신 안전한 지역 변수 사용
  int32_t dwCheck = 0;
  InputCmd_t local_cmd;
  BtnEvent_t event = hsButton_Update(pButton);
  
  if (event != BTN_EVENT_NONE)
  {
    local_cmd.dwCmd = cmd_type;
    local_cmd.dwData[0] = event;
    local_cmd.dwData[1] = 0;
    local_cmd.dwData[2] = 0;
    local_cmd.dwData[3] = 0;
    
    // L2 인터페이스의 Send 함수를 통해 큐에 전송
    dwCheck = IDDD_InputCmd_Send(&local_cmd, 0);
    if(dwCheck)
    {
      // 큐가 가득 찼을 때의 에러 처리 로직
      // 예: 디버그 메시지 출력, 에러 상태 전파 등
      // printf("Input command queue is full. Event dropped.\r\n");
      IDDD_INPUT_ERR(dwCheck); // 기존 코드의 에러 처리 방식을 활용
    }
  }
  
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Battery_Level_Run(void)
{
  int32_t dwCheck = 0;
  uint32_t adc_value = 0;
  Battery_Level_t current_level;
  InputCmd_t local_cmd;
  
  // 이전에 전송한 배터리 레벨을 기억하기 위한 static 변수
  // 0xFF와 같이 유효하지 않은 값으로 초기화하여 처음에는 무조건 전송하도록 함
  static Battery_Level_t last_sent_level = BAT_LVL_MAX;
  
  // 1. ADC 매니저를 통해 배터리의 ADC 값을 안전하게 읽어옵니다
  dwCheck = IDDD_ADC_Manager_Read_Polling(ADC_MAN_CH_BAT, &adc_value);
  if(dwCheck) return dwCheck;
  
  // 2. 강제 종료 전압을 최우선으로 확인합니다
  if(adc_value < IDDD_BAT_FORCE_SHUTDOWN_VOLT)
  {
    local_cmd.dwCmd = cmdINPUT_FORCE_SHUTDOWN;
    
    // 이 명령은 데이터가 필요 없습
    local_cmd.dwData[0] = 0;
    
    // SystemControl_Task로 강제 종료 명령을 즉시 전송
    IDDD_InputCmd_Send(&local_cmd, 0);
    
    // 강제 종료 명령을 보냄, 더 이상 다른 레벨 체크는 무의미
    // 즉시 함수를 종료
     return 0;
  }
  
  // 3. 읽어온 ADC 값으로 현재 배터리 레벨을 판단
  if (adc_value >= IDDD_BAT_3_VOLT) current_level = BAT_LVL_3;
  else if (adc_value >= IDDD_BAT_2_VOLT) current_level = BAT_LVL_2;
  else if (adc_value >= IDDD_BAT_1_VOLT) current_level = BAT_LVL_1;
  else current_level = BAT_LVL_0;
  
   // 4. 이전에 보낸 레벨과 현재 레벨이 다를 경우에만 이벤트를 전송
  if(last_sent_level != current_level)
  {
    local_cmd.dwCmd = cmdINPUT_BAT_LVL;
    local_cmd.dwData[0] = current_level; // 판단된 레벨을 데이터로 전송
    local_cmd.dwData[1] = 0;
    local_cmd.dwData[2] = 0;
    local_cmd.dwData[3] = 0;
    
     //5. Input 인터페이스를 통해 SystemControl로 명령을 전송
    dwCheck = IDDD_InputCmd_Send(&local_cmd, 0);
    if (dwCheck == 0) last_sent_level = current_level; //  전송에 성공했을 때만 마지막 레벨을 업데이트
    else
    {
      IDDD_INPUT_ERR(dwCheck);
    }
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
