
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
#include "MainCom_App.h"

#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdlib.h> // atoi 함수를 위해 추가

//HW
#include "BoTnLE525BLE_nonOS.h"
#include "BoTnLE525BLE_Port.h"
#include "User_HAL_Drv.h"

#include "IDDD_TRF.h"

//Interface & Handle
#include "SystemData.h"
#include "Storage_Interface.h"
#include "Display_Interface.h"
#include "SystemControl_Interface.h"


extern UART_HandleTypeDef huart1;

//-----------------------------------------------------------------------------
//define 

#define MAIN_COM_UART           huart1

#define MAIN_COM_RX_QUE_SZ      128
#define MAIN_COM_RX_BUF         64
#define MAIN_COM_TX_BUF         128



#define MAIN_COM_BAUDRATE       (19200)

#define BLE_LED_BLINK_TIME_MS           1000

#define MAIN_COM_INTER_CHAR_TIMEOUT_MS 5000 // 2초 (또는 5000으로 5초 설정도 가능)


//Typedef
typedef struct
{
  volatile uint8_t uRxBuf[MAIN_COM_RX_QUE_SZ];
  
  volatile uint32_t dwCircHead;
  volatile uint32_t dwCircTail;
  volatile uint32_t dwQueCnt;
  
}Main_Com_App_Rx_Que_t;


/* Extern --------------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/
#define MAIN_COM_APP_ERR                        HW_Error_MainCom       
#define MAIN_BLE_ERR                            HW_Error_BLE

/* Private variables ---------------------------------------------------------*/
//Normal val

static Main_Com_App_Rx_Que_t g_tMainComRxQueHandle;

static BoTnLE523_Drv_t g_BLE_Drive;

static BoTnLE_Conncet_State_t g_eBLE_Connect_State = BOTNLE_CON_STATE_DISCON;

static MainCom_State_t g_eMainCom_State;

static uint32_t g_dwMainComLastTick;
static uint32_t g_dwMainComOverRunTickTime = 500;

static uint32_t g_dwMainCom_App_Tx_Complete = 0;
static uint8_t g_uMainCom_App_TxBuff[MAIN_COM_TX_BUF];

static uint32_t g_dwMainCom_App_Rx_idx;
static uint8_t g_uMainCom_App_RxBuff[MAIN_COM_RX_BUF];

static ParsedCommand_t g_tParsed_cmd;

static uint32_t g_dwInterCharTimeoutTick = 0;



#define COMMAND_TABLE_SIZE (sizeof(g_command_table) / sizeof(CommandHandler_t))

/* Private function prototypes -----------------------------------------------*/

static int32_t MainCom_App_RxQue_Init(void);
static int32_t MainCom_App_RxQue_Put(uint8_t uRxData);
static int32_t MainCom_App_RxQue_Get(uint8_t *p_uRxData);
       int32_t MainCom_App_RxQue_IsDataCnt(void);


// 추가: 명령어 처리 관련 함수 프로토타입
static int32_t Parse_Main_Command(uint8_t* buffer, uint32_t len, ParsedCommand_t* parsed_cmd);
static int32_t Execute_Command(ParsedCommand_t* parsed_cmd);


static void MainCom_App_UART_RX_IRQ_Handle(void);
static void MainCom_App_UART_TX_IRQ_Handle(void);

static int32_t MainCom_App_Receive_Command_String(uint8_t *p_uRxBuf);
static int32_t MainCom_App_Send_Command_String(const char *p_uStr);

static int32_t Parse_Main_Command(uint8_t* buffer, uint32_t len, ParsedCommand_t* parsed_cmd);


// 추가: 명령어 핸들러 함수 프로토타입
static int32_t Handle_ledpw(ParsedCommand_t* cmd);
// ... 다른 명령어 핸들러들 ...
static int32_t Handle_optsel(ParsedCommand_t* cmd);
static int32_t Handle_trftim(ParsedCommand_t* cmd);
static int32_t Handle_rdledpw(ParsedCommand_t* cmd);
static int32_t Handle_rdtrftim(ParsedCommand_t* cmd);
static int32_t Handle_trfrun(ParsedCommand_t* cmd);
static int32_t Handle_trfsave(ParsedCommand_t* cmd);


// 추가: 명령어 테이블 정의
static const CommandHandler_t g_command_table[] = {
  {"ledpw", Handle_ledpw},
  // {"다른명령어", Handle_다른명령어},
  // ... 여기에 새로운 명령어를 계속 추가 ...
  {"optsel",    Handle_optsel},
  {"trftim",    Handle_trftim},
  {"rdledpw",   Handle_rdledpw},
  {"rdtrftim",  Handle_rdtrftim},
  {"trfrun",    Handle_trfrun},
  {"trfsave",   Handle_trfsave},
  
};


//Debuging Function
static int32_t MainCom_Rx_Data(void);


/* Interrupt  ----------------------------------------------------------------*/

/**
  * @brief  UART Callback Rx
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{ 
  if(huart->Instance == USART1)
  { 
    if(g_eBLE_Connect_State == BOTNLE_CON_STATE_DISCON)
    {
      BoTLE_UART_RX_IRQ_Handler();
    }
    else if(g_eBLE_Connect_State == BOTNLE_CON_STATE_CONECT)
    {
      MainCom_App_UART_RX_IRQ_Handle();
    }    
  }
  
  //MAIN_BLE_ERR(1);
}

/**
  * @brief  UART Callback Tx
  */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART1)
  {
    if(g_eBLE_Connect_State == BOTNLE_CON_STATE_DISCON)
    {
      BoTLE_UART_TX_IRQ_Handler();
    }
    else if(g_eBLE_Connect_State == BOTNLE_CON_STATE_CONECT)
    {
      MainCom_App_UART_TX_IRQ_Handle();
    }    
  }  
}


/*Function -------------------------------------------------------------------*/

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int MainCom_App_Init(void)
{
  int32_t dwCheck = 0;
  
  MainCom_App_RxQue_Init();
  
  //Main Com Config, BLE 드라이버 설정
  dwCheck = BotnLE_BLE_Config(&g_BLE_Drive, &MAIN_COM_UART, 19200);
  if(dwCheck) MAIN_COM_APP_ERR(dwCheck);
    
  // 상태 초기화
  g_eMainCom_State = MAIN_COM_STATE_INIT;
  g_eBLE_Connect_State = BOTNLE_CON_STATE_DISCON;
  
  dwCheck = port_hsBoTnL525BLE_UART_RX_Run(g_BLE_Drive.p_HAL_UART_Drv, &g_BLE_Drive.uRx_Byte, 1);
  if(dwCheck) MAIN_COM_APP_ERR(dwCheck);
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
#if 1
void MainCom_App_Task(void)
{
  int32_t dwCheck = 0;
  
  switch(g_eMainCom_State)
  {
  case MAIN_COM_STATE_INIT:
    
    if(g_dwMainComLastTick == 0) g_dwMainComLastTick = HAL_GetTick();
    
    if( (HAL_GetTick() - g_dwMainComLastTick) < g_dwMainComOverRunTickTime) break;
        
#if 1
    // 3. 요구사항: BoTnLE_Power_On() 실행
    dwCheck = BoTnLE_Power_On(&g_BLE_Drive);
    if(dwCheck == BOTNLE_SUCCESS)
    {
       // 성공 시, 연결 상태 확인으로 전환
      g_eMainCom_State = MAIN_COM_STATE_CHECK_CONNECTION;
      Display_SetLedState(LED_ID_BLE, LED_STATE_BLINK, BLE_LED_BLINK_TIME_MS);
      
      g_eBLE_Connect_State = BoTnLE_Conncet_Check(&g_BLE_Drive);
    }
    else
    {
      g_eMainCom_State = MAIN_COM_STATE_INIT_FAIL;
      MAIN_BLE_ERR(dwCheck);
    }
#endif
    
    break;
  case MAIN_COM_STATE_CHECK_CONNECTION:
    
    if( BoTnLE_Conncet_Check(&g_BLE_Drive) != g_eBLE_Connect_State)
    {
      g_eBLE_Connect_State = BoTnLE_Conncet_CurrentState_Read(&g_BLE_Drive);
      
      if(g_eBLE_Connect_State == BOTNLE_CON_STATE_CONECT)
      {
        Display_SetLedState(LED_ID_BLE, LED_STATE_ON, 0);
        
        MainCom_App_RxQue_Init();
        
        g_eMainCom_State = MAIN_COM_STATE_CMD_RX_MODE;
      }
      else
      {
        Display_SetLedState(LED_ID_BLE, LED_STATE_OFF, 0);
        BoTnLE_Power_OFF(&g_BLE_Drive);
        g_dwMainComOverRunTickTime = 250;
        g_dwMainComLastTick = HAL_GetTick();
                
        g_eMainCom_State = MAIN_COM_STATE_INIT;
        
      }
      
    }
    
    break;
  //case MAIN_COM_STATE_AT_MODE:
  //  break;
  case MAIN_COM_STATE_CMD_RX_MODE:
    
    // 역할: 오직 새로운 명령어를 수신하고, 파싱하고, 응답 버퍼를 준비하는 역할만 수행
    
    // 1. 연결 상태 확인
    if(BoTnLE_Conncet_Check(&g_BLE_Drive) != BOTNLE_CON_STATE_CONECT)
    {
      g_eMainCom_State = MAIN_COM_STATE_CHECK_CONNECTION;
      break;
    }
    
    // 2. 새로운 명령어 수신
    dwCheck = MainCom_App_Receive_Command_String(g_uMainCom_App_RxBuff);
    if(dwCheck == MAIN_COM_SUCCESS)
    {
      //MAIN_BLE_ERR(1);
      // 3. 파싱 및 핸들러 호출
      dwCheck = Parse_Main_Command(g_uMainCom_App_RxBuff, MAIN_COM_RX_BUF, &g_tParsed_cmd);
      if(dwCheck == MAIN_COM_SUCCESS)
      {
         // Execute_Command는 전역 TX 버퍼(g_uMainCom_App_TxBuff)에 응답 문자열을 준비만 함
        dwCheck = Execute_Command(&g_tParsed_cmd);
        if(dwCheck == MAIN_COM_SUCCESS)
        {
          // 4. 응답이 준비되었으므로, 이제 TX_MODE로 전환하여 전송을 시작함
          g_eMainCom_State = MAIN_COM_STATE_CMD_TX_START_MODE;
          //MAIN_BLE_ERR(1);
        }
      }
    }
    
    break;
  case MAIN_COM_STATE_CMD_TX_START_MODE:
    
    // 1. UART TX가 사용 가능한지 (이전 DMA가 끝났는지) 확인
    if(g_dwMainCom_App_Tx_Complete == 0)
    {
      dwCheck = MainCom_App_Send_Command_String((const char *)g_uMainCom_App_TxBuff);
      if(dwCheck == MAIN_COM_SUCCESS)
      {
        // 전송이 성공적으로 '시작'됨.
        //g_eMainCom_State = MAIN_COM_STATE_CMD_RX_MODE;
        // 이제 이 플래그가 0이 될 때까지 기다려야 함.
        g_eMainCom_State = MAIN_COM_STATE_CMD_TX_WAIT_MODE;
      }
      else
      {
        // 전송 시작 실패 시 에러 처리 또는 재시도 로직
        MAIN_COM_APP_ERR(dwCheck);
      }
    }
    
    // 3. 전송 완료 확인
  case MAIN_COM_STATE_CMD_TX_WAIT_MODE:
    
    // 역할: DMA 전송이 완료되기를 기다립니다. (g_dwMainCom_App_Tx_Complete 플래그 확인)
    // 이 상태에서는 절대로 새로운 전송을 시작하지 않음.
    if(g_dwMainCom_App_Tx_Complete == 0)
    {
      // TX 완료 콜백 인터럽트가 발생하여 플래그가 0으로 바뀌었습니다.
      // 전송이 끝났으므로, 다음 명령어를 받기 위해 RX_MODE로 안전하게 복귀
      g_eMainCom_State = MAIN_COM_STATE_CMD_RX_MODE;
    }
    //// 플래그가 1이면, 아직 전송 중이므로 아무것도 하지 않고 상태를 유지
    
    break;
  default:
    break;
  }
  
}
#endif


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void Main_Com_Task_Test(void)
{
  int32_t dwCheck = 0;
  
  switch(g_eMainCom_State)
  {
  case MAIN_COM_STATE_INIT:
    
    if(g_dwMainComLastTick == 0) g_dwMainComLastTick = HAL_GetTick();
    
    if( (HAL_GetTick() - g_dwMainComLastTick) < g_dwMainComOverRunTickTime) break;
        
    dwCheck = BoTnLE_Power_On_NonReceive(&g_BLE_Drive);
    if(dwCheck) HW_Error_BLEA(dwCheck);

    g_eMainCom_State = MAIN_COM_STATE_CHECK_CONNECTION;
    Display_SetLedState(LED_ID_BLE, LED_STATE_BLINK, BLE_LED_BLINK_TIME_MS);
    g_eBLE_Connect_State = BoTnLE_Conncet_Check(&g_BLE_Drive);
    
    break;
  case MAIN_COM_STATE_CHECK_CONNECTION:
    
    if( BoTnLE_Conncet_Check(&g_BLE_Drive) != g_eBLE_Connect_State)
    {
      g_eBLE_Connect_State = BoTnLE_Conncet_CurrentState_Read(&g_BLE_Drive);
      
      if(g_eBLE_Connect_State == BOTNLE_CON_STATE_CONECT)
      {
        Display_SetLedState(LED_ID_BLE, LED_STATE_ON, 0);
        
        g_eMainCom_State = MAIN_COM_STATE_CMD_RX_MODE;
      }
      else
      {
        Display_SetLedState(LED_ID_BLE, LED_STATE_OFF, 0);
        BoTnLE_Power_OFF(&g_BLE_Drive);
        g_dwMainComOverRunTickTime = 250;
        g_dwMainComLastTick = HAL_GetTick();
        
        __disable_irq();
        dwCheck = HAL_UART_AbortReceive_IT(g_BLE_Drive.p_HAL_UART_Drv);
        __enable_irq();
        if(dwCheck) HW_Error_BLEA(dwCheck);
        
        g_eMainCom_State = MAIN_COM_STATE_INIT;
        //g_eBLE_Connect_State = BOTNLE_CON_STATE_DISCON;
        
      }
      
    }
    
    break;
  case MAIN_COM_STATE_CMD_RX_MODE:
    
    // 1. 연결 상태 확인
    if(BoTnLE_Conncet_Check(&g_BLE_Drive) != BOTNLE_CON_STATE_CONECT)
    {
      g_eMainCom_State = MAIN_COM_STATE_CHECK_CONNECTION;
      break;
    }
    
    dwCheck = MainCom_Rx_Data();
    if(dwCheck == MAIN_COM_SUCCESS)
    {
      int32_t dwLen;
      
      dwLen = strlen((char const *)g_BLE_Drive.uRx_Buff);
      //HAL_UART_Transmit(UART_HandleTypeDef *huart, const uint8_t *pData, uint16_t Size, uint32_t Timeout);
      dwCheck = HAL_UART_Transmit(g_BLE_Drive.p_HAL_UART_Drv, g_BLE_Drive.uRx_Buff, dwLen, 1000);
      if(dwCheck) HW_Error_BLEA(dwCheck);
    }
    
    break;
  default:
    break;
  }
  
  
}

//-----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None pdTRUE 
  */

//-----------------------------------------------------------------------------

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None g_tMainComRxQueHandle
  */
static int32_t MainCom_App_RxQue_Init(void)
{
  g_tMainComRxQueHandle.dwCircHead = 0;
  g_tMainComRxQueHandle.dwCircTail = 0;
  g_tMainComRxQueHandle.dwQueCnt = 0;
  
  return 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t MainCom_App_RxQue_Put(uint8_t uRxData)
{  
  if(g_tMainComRxQueHandle.dwQueCnt >= MAIN_COM_RX_QUE_SZ) return MAIN_COM_RXQUE_FULL;
  
  g_tMainComRxQueHandle.uRxBuf[g_tMainComRxQueHandle.dwCircHead] = uRxData;
  
  g_tMainComRxQueHandle.dwCircHead = 
    (g_tMainComRxQueHandle.dwCircHead  + 1) % MAIN_COM_RX_QUE_SZ;
 
  g_tMainComRxQueHandle.dwQueCnt++;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t MainCom_App_RxQue_Get(uint8_t *p_uRxData)
{
  int32_t result = MAIN_COM_RXQUE_EMPTY;
  
  if(p_uRxData == NULL) return MAIN_COM_SYSTEM_ERR;
  
  if(g_tMainComRxQueHandle.dwQueCnt > 0 )
  {
    
    *p_uRxData = g_tMainComRxQueHandle.uRxBuf[g_tMainComRxQueHandle.dwCircTail];
    
    g_tMainComRxQueHandle.dwCircTail 
      = ( g_tMainComRxQueHandle.dwCircTail + 1) % MAIN_COM_RX_QUE_SZ;
    
    g_tMainComRxQueHandle.dwQueCnt--;
    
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
int32_t MainCom_App_RxQue_IsDataCnt(void)
{
  return g_tMainComRxQueHandle.dwQueCnt;
}
    


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
    

//----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void MainCom_App_UART_RX_IRQ_Handle(void)
{
  int32_t dwCheck = 0;
  
  __disable_irq();
  dwCheck = MainCom_App_RxQue_Put(g_BLE_Drive.uRx_Byte);
  __enable_irq();
  if(dwCheck)
  {
    //큐가 Full 상태는 크리티컬 에러로 보지 않는다.
    if(dwCheck != MAIN_COM_RXQUE_FULL) MAIN_COM_APP_ERR(dwCheck);
  }
  
  dwCheck = port_hsBoTnL525BLE_UART_RX_Run((void *)&MAIN_COM_UART, &(g_BLE_Drive.uRx_Byte), sizeof(uint8_t));
  if(dwCheck) MAIN_COM_APP_ERR(dwCheck);
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void MainCom_App_UART_TX_IRQ_Handle(void)
{
  __disable_irq();
  g_dwMainCom_App_Tx_Complete = 0;
  __enable_irq();
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static int32_t MainCom_App_Receive_Command_String(uint8_t *p_uRxBuf)
{
  int32_t dwCheck = MAIN_COM_RX_CMD_NOTHING;
  uint8_t temp_rx_data;
  bool is_receiving = (g_dwMainCom_App_Rx_idx > 0);
  
  
  // 1. 타임아웃 확인: 명령어 입력이 시작된 후 2초 이상 아무 입력이 없으면 초기화
  if (is_receiving && (HAL_GetTick() > g_dwInterCharTimeoutTick))
  {
     g_dwMainCom_App_Rx_idx = 0; // 수신 인덱스 초기화
  }
  
   // 2. 큐에서 데이터 가져오기 시도
  __disable_irq();
  dwCheck = MainCom_App_RxQue_Get(&temp_rx_data);
  __enable_irq();
  if(dwCheck != MAIN_COM_SUCCESS) return MAIN_COM_RX_CMD_NOTHING;
  
  // --- 큐에서 데이터를 1바이트 가져온 경우 ---
  // 3. 타임아웃 갱신: 키보드 입력이 한 글자라도 들어왔으므로, 타임아웃을 다시  설정
  g_dwInterCharTimeoutTick = HAL_GetTick() + MAIN_COM_INTER_CHAR_TIMEOUT_MS;
  
  // 4. 수신 시작 또는 진행 처리 (이하 로직은 이전 제안과 동일)
  if (!is_receiving)
  { 
    if (temp_rx_data != '>') return MAIN_COM_RX_CMD_NOTHING;
    memset(p_uRxBuf, 0, MAIN_COM_RX_BUF);
    g_dwMainCom_App_Rx_idx = 0;
    p_uRxBuf[g_dwMainCom_App_Rx_idx++] = temp_rx_data;
  }
  else
  {
    if (g_dwMainCom_App_Rx_idx < (MAIN_COM_RX_BUF - 1))
    {
      p_uRxBuf[g_dwMainCom_App_Rx_idx++] = temp_rx_data;
    }
    else
    {
      g_dwMainCom_App_Rx_idx = 0;
      return MAIN_COM_RX_CMD_NOTHING;
    }
    
    if (temp_rx_data == '\r')
    {
      g_dwMainCom_App_Rx_idx = 0;
      return MAIN_COM_SUCCESS;
    }
    
  }
  
  return MAIN_COM_RX_CMD_NOTHING;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
static int32_t MainCom_App_Send_Command_String(const char *p_uStr)
{
  int32_t dwCheck = 0;
  int32_t dwLen;
  
  if(p_uStr == NULL) return MAIN_COM_SYSTEM_ERR;
  
  if(g_dwMainCom_App_Tx_Complete) return  MAIN_COM_BUSY;
  
  __disable_irq();
  g_dwMainCom_App_Tx_Complete = 1;
  __enable_irq();
  
  dwLen = strlen(p_uStr);
  
  dwCheck = port_hsBoTnL525BLE_UART_TX_Run((void *)&MAIN_COM_UART, (uint8_t *)p_uStr, dwLen);
  if(dwCheck)
  {
    __disable_irq();
    g_dwMainCom_App_Tx_Complete = 0;
    __enable_irq();
    
    return dwCheck;
  }
  
  return MAIN_COM_SUCCESS;
}

/**
* @brief  수신된 문자열을 파싱하여 명령어와 인자로 분리 (범용 버전)
* @note   strtok을 사용하여 가변 인자를 처리합니다.
*/
static int32_t Parse_Main_Command(uint8_t* buffer, uint32_t len, ParsedCommand_t* parsed_cmd)
{
  char* token;
  char* context; // strtok_r의 상태를 저장할 포인터
  
  // 1. 시작 문자가 '>'인지 확인
  if (buffer[0] != '>') return MAIN_COM_RX_CMD_NOTHING;
  
  // 2. 파싱 전에 구조체를 깨끗하게 초기화
  memset(parsed_cmd, 0, sizeof(ParsedCommand_t));
  
  // 3. strtok으로 문자열을 토큰으로 분리. 구분자는 공백(" "), \r, \n 입니다.
  // 첫 번째 토큰(명령어)을 가져옵니다.
  token = strtok_r((char*)buffer + 1, " \r", &context);
  if(token == NULL) return MAIN_COM_RX_CMD_NOTHING;
  
  // 4. 첫 토큰을 명령어 문자열로 복사
  strncpy(parsed_cmd->cmd_str, token, sizeof(parsed_cmd->cmd_str) - 1);
  
  // 5. 다음 토큰부터는 인자(argument)이므로, 루프를 돌며 처리
  while(1)
  {
    token = strtok_r(NULL, " \r", &context);
    if (token == NULL) break; //더 이상 분리할 토큰이 없으면 루프 종료
    
     // 최대 인자 개수를 초과하지 않았는지 확인
    if (parsed_cmd->arg_count < MAX_CMD_ARGS)
    {
      // 문자열 토큰을 정수로 변환(atoi)하여 저장
       parsed_cmd->args[parsed_cmd->arg_count] = atoi(token);
       parsed_cmd->arg_count++;
    }
    else
    {
      // 최대 인자 개수를 초과하면 루프 종료
       break;
    }
    
  }
  
  return MAIN_COM_SUCCESS; // 파싱 성공
}


/**
* @brief  파싱된 명령어를 명령어 테이블에서 찾아 핸들러 실행
*/
static int32_t Execute_Command(ParsedCommand_t* parsed_cmd)
{
  int32_t dwCnt;
  
  for(dwCnt = 0; dwCnt < COMMAND_TABLE_SIZE; dwCnt++)
  {
    if (strcmp(parsed_cmd->cmd_str, g_command_table[dwCnt].cmd_name) == 0)
    {
      // 일치하는 명령어를 찾으면 핸들러 함수 호출
      return g_command_table[dwCnt].handler(parsed_cmd);
    }
  }
  
  return MAIN_COM_RX_CMD_NOTHING;  
}


/**
* @brief  "ledpw" 명령어 핸들러 (인자 2개) - 기존 코드와 동일
*/
static int32_t Handle_ledpw(ParsedCommand_t* cmd)
{
  int channel;
  int current;
    
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  // 1. 이 명령어는 인자가 2개
  if(cmd->arg_count != 2)
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s argcnt[%d](2)\r\n", cmd->cmd_str, cmd->arg_count);
        
    return MAIN_COM_SUCCESS;
  }
  
  channel = cmd->args[0];
  current = cmd->args[1];
  
  if( (channel == 0) && (channel > OPT_LED_CH_OFF))
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s Channel[%d](1~7)\r\n", cmd->cmd_str, channel);
        
    return MAIN_COM_SUCCESS;    
  }
  
  if(current >= 2000)
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s Current[%d](uA<3000)\r\n", cmd->cmd_str, current);
        
    return MAIN_COM_SUCCESS;    
  }
  
  SystemControl_Cmd_LED_PowerSet((uint16_t)(channel - 1), (uint16_t)current);
  
  snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<%s %d %d\r\n", cmd->cmd_str, channel, current);
  
  return MAIN_COM_SUCCESS;
}


/**
* @brief  "Handle_optsel" 명령어 핸들러 (인자 1개) - 기존 코드와 동일
*/
static int32_t Handle_optsel(ParsedCommand_t* cmd)
{
  int Optsel;
    
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  // 1. 이 명령어는 인자가 1개
  if(cmd->arg_count != 1)
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s argcnt[%d](1)\r\n", cmd->cmd_str, cmd->arg_count);
        
    return MAIN_COM_SUCCESS;
  }
  
  Optsel = cmd->args[0];
  
  if( (Optsel == 0) && (Optsel > OPT_LED_CH_OFF))
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s OptSel[%d](1~7)\r\n", cmd->cmd_str, Optsel);
        
    return MAIN_COM_SUCCESS;    
  }
  
  //SystemControl_Cmd_LED_PowerSet((uint16_t)channel, (uint16_t)current);
  SystemControl_Cmd_OPTChannelSet((uint32_t)(Optsel - 1));
  
  snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<%s %d\r\n", cmd->cmd_str, Optsel);
  
  return MAIN_COM_SUCCESS;
}

/**
* @brief  "Handle_optsel" 명령어 핸들러 (인자 1개) - 기존 코드와 동일
*/
static int32_t Handle_trftim(ParsedCommand_t* cmd)
{
  int LedOnTime, ADCTriggerTime;
    
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  // 1. 이 명령어는 인자가 2개
  if(cmd->arg_count != 2)
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s argcnt[%d](2)\r\n", cmd->cmd_str, cmd->arg_count);
        
    return MAIN_COM_SUCCESS;
  }
  
  LedOnTime = cmd->args[0];
  ADCTriggerTime = cmd->args[1];
  
  if( ((LedOnTime == 0) && (LedOnTime > 9990)) || ((ADCTriggerTime == 0) && (ADCTriggerTime > 9990)))
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, 
             "<ERROR:%s LedOnTime[%d](1~9990) ADCTriggerTime[%d](1~9990)\r\n",
             cmd->cmd_str, LedOnTime, ADCTriggerTime);
        
    return MAIN_COM_SUCCESS;    
  }
  
  SystemControl_Cmd_LED_On_TimeSet((uint32_t)LedOnTime);
  SystemControl_Cmd_ADC_TriggerSet((uint32_t)ADCTriggerTime);
  
  snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<%s %d %d\r\n", cmd->cmd_str, LedOnTime, ADCTriggerTime);
  
  return MAIN_COM_SUCCESS;
}

/**
* @brief  "Handle_rdledpw" 명령어 핸들러 (인자 0개)
*/
static int32_t Handle_rdledpw(ParsedCommand_t* cmd)
{
  int LEDCurrent[8], dwCnt, dwLen, dwIndex;
    
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  for(dwCnt = 0; dwCnt < OPT_LED_CH_OFF ; dwCnt++)
  {
    Storage_if_GetSetting(IDDD_DBA_REG_ROM_LED1+dwCnt, (uint32_t *)&LEDCurrent[dwCnt]);
  }
  
  snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<%s", cmd->cmd_str);
  
  dwIndex = 0;
  
  for(dwCnt  = 0; dwCnt < OPT_LED_CH_OFF; dwCnt++)
  {
    dwLen = strlen((char const *)g_uMainCom_App_TxBuff);
    
    dwIndex = dwIndex + dwLen;
    
    snprintf((char *)&g_uMainCom_App_TxBuff[dwLen], MAIN_COM_TX_BUF - dwIndex, " %d ", LEDCurrent[dwCnt]);
  }
  
  dwLen = strlen((char const *)g_uMainCom_App_TxBuff);
  dwIndex = dwIndex + dwLen;
  
  snprintf((char *)&g_uMainCom_App_TxBuff[dwLen], MAIN_COM_TX_BUF - dwIndex, "\r\n");
  
  return MAIN_COM_SUCCESS;
}


/**
* @brief  "Handle_rdtrftim" 명령어 핸들러 (인자 0개)
*/
static int32_t Handle_rdtrftim(ParsedCommand_t* cmd)
{
  int LED_On_Time, ADC_Trigger_Time;
    
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  Storage_if_GetSetting(IDDD_DBA_REG_LED_ON_TIME, (uint32_t *)&LED_On_Time);
  Storage_if_GetSetting(IDDD_DBA_REG_PD_SCAN_TIME, (uint32_t *)&ADC_Trigger_Time);
  
  snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<%s %d %d\r\n", cmd->cmd_str, LED_On_Time, ADC_Trigger_Time);  
  
  return MAIN_COM_SUCCESS;
}


/**
* @brief  "Handle_trfrun" 명령어 핸들러 (인자 0개)
*/
static int32_t Handle_trfrun(ParsedCommand_t* cmd)
{
  int ScanCnt;
  
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  // 1. 이 명령어는 인자가 1개
  if(cmd->arg_count != 1)
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s argcnt[%d](1)\r\n", cmd->cmd_str, cmd->arg_count);
        
    return MAIN_COM_SUCCESS;
  }
  
  ScanCnt = cmd->args[0];
  
  if(ScanCnt > 20)
  {
    snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<ERROR:%s ScanCnt[%d](MAX:20)\r\n", cmd->cmd_str, ScanCnt);
        
    return MAIN_COM_SUCCESS;    
  }
  
  
  SystemControl_Cmd_SingleTrfRun(ScanCnt);
  
  snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<%s %d\r\n", cmd->cmd_str, ScanCnt);
  
  return MAIN_COM_SUCCESS;
}

/**
* @brief  "Handle_trfsave" 명령어 핸들러 (인자 0개)
*/
static int32_t Handle_trfsave(ParsedCommand_t* cmd)
{
    
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  SystemControl_Cmd_SingleScanRun();
  
  snprintf((char *)g_uMainCom_App_TxBuff, MAIN_COM_TX_BUF, "<%s\r\n", cmd->cmd_str);  
  
  return MAIN_COM_SUCCESS;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   

static int32_t MainCom_Rx_Data(void)
{
  int32_t dwCheck = 0, dwCnt;
  uint8_t temp_rx_data;
  
  for(dwCnt = 0; dwCnt < BOTNLE523_RX_BUFF_SZ ; dwCnt++)
  {
    g_BLE_Drive.uRx_Buff[dwCnt] = 0;
  }
  
  for(dwCnt = 0;;dwCnt++)
  {
    __disable_irq();
    dwCheck = MainCom_App_RxQue_Get(&temp_rx_data);
    __enable_irq();
    if(dwCheck != MAIN_COM_SUCCESS) break;;
    
    g_BLE_Drive.uRx_Buff[dwCnt] = temp_rx_data;
  }
  
  if(dwCnt > 0) return MAIN_COM_SUCCESS;
  
  return MAIN_COM_RX_CMD_NOTHING;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
int32_t MainCom_ExternUse_PrintOut(uint8_t *p_uStr, uint32_t dwLen)
{
  uint32_t dwCnt;
  
  if(p_uStr == NULL) return MAIN_COM_SYSTEM_ERR;
  
  if( (g_eBLE_Connect_State == BOTNLE_CON_STATE_DISCON) || (g_eMainCom_State != MAIN_COM_STATE_CMD_RX_MODE))
  {
    return MAIN_COM_BUSY;
  }
  
  memset(g_uMainCom_App_TxBuff, 0, MAIN_COM_TX_BUF);
  
  for(dwCnt = 0; dwCnt < dwLen ; dwCnt++)
  {
    g_uMainCom_App_TxBuff[dwCnt] = p_uStr[dwCnt];
  }
  
  g_eMainCom_State = MAIN_COM_STATE_CMD_TX_START_MODE;
  
  return MAIN_COM_SUCCESS;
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
