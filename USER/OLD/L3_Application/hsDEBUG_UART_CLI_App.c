/**
  ******************************************************************************
  * @file     
  * @author  
  * @version   
  * @date    
  * @brief   
  ******************************************************************************
  * @attention
  *
  *
  *
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "hsDEBUG_UART_CLI_App.h"

//HW Config
#include "port_hsDEBUG_UART_CLI_App.h"

#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "stdbool.h"
#include "stdlib.h"

#include "FreeRTOS_CLI.h"    

#include "BoTnLE525BLE_Drv.h"
        
//Public 


//Extern variable
extern const CLI_Command_Definition_t xCommandList[];

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

#define BLE_CON_CK                              0

//OS
#define hsDEBUG_UART_CLI_RX_APP_MEM              256 // 256 x 4 = 1024 Byte
#define hsDEBUG_UART_CLI_RX_APP_PRIO             (tskIDLE_PRIORITY + 1)  // 6 5 4 3 2 |1| 0 

#define hsDEBUG_UART_CLI_TX_CMPLT_TIME          100

//Normal
#define MAX_INPUT_LENGTH                        50

#define hsDEBUG_UART_RX_QUE_SZ                  128
#define hsDEBUG_UART_TX_QUE_SZ                  128

#define CLI_TX_BUFFER_SIZE                      (hsDEBUG_UART_TX_QUE_SZ + 20)

/* Private macro -------------------------------------------------------------*/
#define hsDEBUG_ERROR_HANDLE            hsGlobalErrorBlocking_2nd
#define hsDEBUG_LOW_LEVEL_ERR_HANDLE    HW_LowCode_Error
    
/* Private variables ---------------------------------------------------------*/
//OS
//SemaphoreHandle_t       g_xSemaDEBUG_UART_CLI_TX_CMLT_Signel;

//QueueHandle_t           g_xQueDEBUG_UART_CLI_TX_DAT_Handle;
//QueueHandle_t           g_xQueDEBUG_UART_CLI_RX_DAT_Handle;

//TaskHandle_t            g_xDEBUG_UART_CLI_TX_App_Task;
//TaskHandle_t            g_xDEBUG_UART_CLI_RX_App_Task;

//-----------------------------------------------------------------
// 신규
static SemaphoreHandle_t g_tx_complete_signal; // TX 완료 신호용 세마포어
static QueueHandle_t     g_rx_char_queue;      // ISR -> Task, 1바이트 문자 수신용 큐
static QueueHandle_t     g_async_tx_queue;     // 다른 Task -> Task, 비동기 메시지 출력용 큐
static TaskHandle_t      g_cli_task_handle;      // 단일 CLI 태스크 핸들

// CLI 처리용 버퍼
static char g_input_buffer[MAX_INPUT_LENGTH];
static char g_output_buffer[configCOMMAND_INT_MAX_OUTPUT_SIZE];
static uint8_t g_input_buffer_idx = 0;

static uint8_t g_cli_puts_Buffer[hsDEBUG_UART_TX_QUE_SZ + 20];
static uint8_t g_cli_async_buffer[hsDEBUG_UART_TX_QUE_SZ + 1];
//static char g_cli_tx_buffer[CLI_TX_BUFFER_SIZE];

//Normal

//DEBUG
static uint8_t g_uDEBUG_RD_RX_DAT;

static Rework_PP_Drv_t *p_tDEBUG_UART_PP_DRV;

//uint8_t g_DEBUG_UART_TX_OUT_Mem[hsDEBUG_UART_TX_QUE_SZ];

static BoTnLE523_Drv_t g_tBLE_Drv;
//static uint8_t g_uBLE_Read_Rx_Buff[BOTNLE523_RX_BUFF_SZ];

//CLI
//int8_t cRxedChar;
//char cOutputBuffer[configCOMMAND_INT_MAX_OUTPUT_SIZE], pcInputString[MAX_INPUT_LENGTH];

const char * cli_prompt = "\nHS> ";

/* CLI escape sequences*/
//uint8_t backspace[] = "\b \b";
//uint8_t backspace_tt[] = " \b";


/* Private function prototypes -----------------------------------------------*/
//void hsDEBUG_UART_CLI_TX_App(void *p_vParam);
//void hsDEBUG_UART_CLI_RX_App(void *p_vParam);


//DEBUG Func

int32_t hsDEBUG_UART_TX_String(char *p_uStringData);

//CLI Func
//void vRegisterCLICommands(void);
//void cliWrite(const char *str);
//void CLI_HandleNewline(const char *const pcInputString, char *cOutputBuffer, uint8_t *cInputIndex);
//void CLI_HandleBackspace(uint8_t *cInputIndex, char *pcInputString);
//void CLI_HandleCharacterInput(uint8_t *cInputIndex, char *pcInputString);


//----------------------------------------------------------------
static void CLI_App_Task(void *p_vParam);
static void CLI_puts(const char *str); // 새로운 동기식 출력 함수


void vRegisterCLICommands(void);

/* Private functions ---------------------------------------------------------*/

//extern Function
// Implemented externally, but need to be declared for the logic
extern void BoTLE_UART_TX_IRQ_Handler(uint32_t dwPortNum);
extern void BoTLE_UART_RX_IRQ_Handler(uint32_t dwPortNum);
extern int32_t HW_ReadPin_BLE_ConnectStatus(void);

//------------------------------------------------------------------------------
//IRQ Callback Function 
/**
  * @brief  
  * @param  None
  * @retval None
  */
void hsDEBUG_UART_CLI_TX_DMA_CMPLT_Callback(uint32_t dwPortNum)
{
#if BLE_CON_CK  
  if(HW_ReadPin_BLE_ConnectStatus())
  {
#endif
    
    BaseType_t xHigherPriorityTaskWoken;
    xHigherPriorityTaskWoken = pdFALSE;
    
    xSemaphoreGiveFromISR(g_tx_complete_signal, &xHigherPriorityTaskWoken);
    
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
#if BLE_CON_CK
  }
  else
  {
    BoTLE_UART_TX_IRQ_Handler(dwPortNum);
  }
#endif
  
}

/**
  * @brief  
  * @param  None
  * @retval None
  */
void hsDEBUG_UART_CLI_RX_DMA_CMPLT_Callback(uint32_t dwPortNum)
{
  BaseType_t xToken;
  BaseType_t xHigherPriorityTaskWoken;
  int32_t dwCheck = 0;

#if BLE_CON_CK    
  if(HW_ReadPin_BLE_ConnectStatus())
  {
#endif    
    xHigherPriorityTaskWoken = pdFALSE;
    
    // BLE 연결 시: CLI 큐로 데이터 전송
    xToken = xQueueSendFromISR(g_rx_char_queue, &g_uDEBUG_RD_RX_DAT, &xHigherPriorityTaskWoken);
    if(xToken == pdFALSE)
    {
      xQueueReset(g_rx_char_queue);
    }
    
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
#if BLE_CON_CK
  }
  else
  {
    BoTLE_UART_RX_IRQ_Handler(dwPortNum);
  }
#endif
  // BLE 연결 상태와 관계없이, 다음 UART 수신을 항상 다시 시작해야 함
  if(p_tDEBUG_UART_PP_DRV != NULL)
  {
    dwCheck = port_hsDEBUG_UART_RX_Run(p_tDEBUG_UART_PP_DRV->p_PP_Drv, &g_uDEBUG_RD_RX_DAT, 1);
    if(dwCheck) hsDEBUG_LOW_LEVEL_ERR_HANDLE(dwCheck);
  }
  
}

//------------------------------------------------------------------------------
//DEBUG UART Config
/**
  * @brief  
  * @param  None
  * @retval None
  */

int32_t hsDEBUG_UART_CLI_App_Config(void)
{
  int32_t dwCheck = 0;
  
  // Get driver instance
  p_tDEBUG_UART_PP_DRV = Read_Rework_PP_Drv(RWRK_USART1_PP);
  
  // Link our custom callbacks to the porting layer
  port_hsDEBUS_UART_CLI_IRQ_Linker( (uint32_t)hsDEBUG_UART_CLI_RX_DMA_CMPLT_Callback,
                                    (uint32_t)hsDEBUG_UART_CLI_TX_DMA_CMPLT_Callback);
  
  // Configure the hardware port
  dwCheck = port_hsDEBUG_UART_CLI_Config(p_tDEBUG_UART_PP_DRV->p_PP_Drv, ENABLE);
  if(dwCheck) return dwCheck;
  
  // 1. 수신용 큐 (ISR -> Task)
  g_rx_char_queue = xQueueCreate(hsDEBUG_UART_RX_QUE_SZ, sizeof(uint8_t));
  
  // 2. 비동기 출력용 큐 (다른 Task -> Task)
  g_async_tx_queue = xQueueCreate(hsDEBUG_UART_TX_QUE_SZ, sizeof(uint8_t));
  g_tx_complete_signal = xSemaphoreCreateBinary();
  
  // 3. 단일 CLI 태스크 생성
  xTaskCreate(CLI_App_Task, "CLI_App", hsDEBUG_UART_CLI_RX_APP_MEM, NULL, 
              hsDEBUG_UART_CLI_RX_APP_PRIO, &g_cli_task_handle);
  
  // 4. hsDebug_MSG가 사용할 함수를 재설정
  hsDebug_MSG_Config((void *)hsDEBUG_UART_TX_String); // 이 함수는 이제 g_async_tx_queue에 데이터를 넣음

  dwCheck = port_hsDEBUG_UART_RX_Run(p_tDEBUG_UART_PP_DRV->p_PP_Drv, &g_uDEBUG_RD_RX_DAT, 1); // 1바이트 수신 시작
  if(dwCheck) return dwCheck;
  
  return dwCheck;
}

//------------------------------------------------------------------------------
//Application
/**
  * @brief  
  * @param  None
  * @retval None
  */
static void CLI_App_Task(void *p_vParam)
{
  int32_t dwCheck = 0;
  
  //CLI Rx val
  uint8_t received_char;
  
  //CLI Tx Val
  uint8_t async_char;
  uint16_t tx_idx = 0;
  
  //BLE Config
  dwCheck = BotnLE_BLE_Config(&g_tBLE_Drv, RWRK_USART1_PP, PORT_NUM_USART1, 19200);
  if(dwCheck) hsDEBUG_ERROR_HANDLE(dwCheck);
  
  HW_BLE_Power_ONnOFF(ON);
  
  
  vRegisterCLICommands();
  
  // ... (기존의 CLI 초기화: vRegisterCLICommands 등) ...
  CLI_puts("\n*** CLI Ready ***\n");
  CLI_puts(cli_prompt);
  
  for(;;)
  {
    
#if 0 //삭제  -------------------------------------------------------------------
    //BLE 연결 확인 연결 되어 있지 않으면 해당 코드 실행 
    if(HW_ReadPin_BLE_ConnectStatus() == RESET)
    {
      while(xQueueReceive(g_tBLE_Drv.xQue_RxHandle, &received_char, 0) == pdPASS)
      {
        asm("NOP");
      }
      
      vTaskDelay(pdMS_TO_TICKS(50));
      
      continue;
    }
#endif //-----------------------------------------------------------------------
    
    // 1. 사용자 입력 처리 (키보드 입력)
    // 큐에 문자가 있는지 확인 (기다리지 않음)
    while(xQueueReceive(g_rx_char_queue, &received_char, 0) == pdPASS)
    {
      // Echo
      char echo_char[2] = { received_char, '\0' };
      CLI_puts(echo_char);
      
      if(received_char == '\r' || received_char == '\n')
      {
        // 엔터 입력 시: 명령어 처리 및 결과 출력
        CLI_puts("\n");
        BaseType_t xMoreData;
        do{
          
           xMoreData = FreeRTOS_CLIProcessCommand(g_input_buffer, g_output_buffer,
                                                  configCOMMAND_INT_MAX_OUTPUT_SIZE);
           
           CLI_puts(g_output_buffer); // 결과 출력
          
        }while(xMoreData != pdFALSE);
        
        g_input_buffer_idx = 0;
        memset(g_input_buffer, 0, MAX_INPUT_LENGTH);
        CLI_puts(cli_prompt);
        
      }//if(\r, \n)
      else
      {
        if(received_char == '\b' || received_char == 0x7F)
        {
          if(g_input_buffer_idx > 0) 
          {
            g_input_buffer_idx--;
            g_input_buffer[g_input_buffer_idx] = '\0';
            CLI_puts("\b \b");
          }
        }
        else if(g_input_buffer_idx < MAX_INPUT_LENGTH - 1)
        {
          g_input_buffer[g_input_buffer_idx++] = received_char;
        }//else if()
        
      }//else
      
    }
    
    // 2. 비동기 메시지 처리 (다른 태스크의 hsDebug_MSG 출력) , g_cli_Tx_out_Buffer[hsDEBUG_UART_TX_QUE_SZ + 1];
    tx_idx = 0;
    while( (xQueueReceive(g_async_tx_queue, &async_char, 0) == pdPASS) && (tx_idx < hsDEBUG_UART_TX_QUE_SZ) )
    {
      g_cli_async_buffer[tx_idx++] = async_char;
    }
    
    if(tx_idx > 0)
    {
      g_cli_async_buffer[tx_idx] = '\0';
      CLI_puts((char *)g_cli_async_buffer);
    }
    
    // 3. Yield CPU
    vTaskDelay(pdMS_TO_TICKS(10));
  }
  
}

#if 0
void hsDEBUG_UART_CLI_TX_App(void *p_vParam)
{
  //DEBUG Val
  BaseType_t xToken;
  UBaseType_t xCnt;
  Rework_PP_Drv_t *p_tPP_Drv;
  uint32_t dwCnt, dwWaitTime;
  int32_t dwCheck = 0;
  
  //DEBUG Config
  p_tPP_Drv = (Rework_PP_Drv_t *)p_vParam;
    
  for(;;)
  {
    if(HW_ReadPin_BLE_ConnectStatus())
    {
      //--------------------------------------------------------------------------
      //DEBUG TX Send
      //dwWaitTime = hsDEBUG_UART_CLI_TX_QUE_WAIT_TIME;
      dwWaitTime = portMAX_DELAY;
      for(dwCnt = 0; dwCnt < hsDEBUG_UART_TX_QUE_SZ; dwCnt++) g_DEBUG_UART_TX_OUT_Mem[dwCnt] = 0;
      dwCheck = 0;
      
      for(dwCnt = 0; dwCnt < hsDEBUG_UART_TX_QUE_SZ; dwCnt++)
      {
        xToken = xQueueReceive(g_xQueDEBUG_UART_CLI_TX_DAT_Handle, &g_DEBUG_UART_TX_OUT_Mem[dwCnt], dwWaitTime);
        if(xToken == pdFALSE)
        {
          //dwCheck = OS_QUE_GET_FAIL;
          break;
        }
        
        dwWaitTime = hsDEBUG_UART_CLI_TX_QUE_WAIT_TIME;
      }
      
      if(dwCnt > 0)
      {
        xCnt = uxSemaphoreGetCount(g_xSemaDEBUG_UART_CLI_TX_CMLT_Signel);
        if(xCnt > 0) xSemaphoreTake(g_xSemaDEBUG_UART_CLI_TX_CMLT_Signel, 1);
        
        dwCheck = port_hsDEBUS_UART_TX_Run(p_tPP_Drv->p_PP_Drv, g_DEBUG_UART_TX_OUT_Mem, dwCnt);
        if(dwCheck) 
        {
          hsDEBUG_LOW_LEVEL_ERR_HANDLE(dwCheck);
        }
        
        //hsDEBUG_UART_CLI_TX_CMPLT_TIME
        xToken = xSemaphoreTake(g_xSemaDEBUG_UART_CLI_TX_CMLT_Signel, hsDEBUG_UART_CLI_TX_CMPLT_TIME);
        if(xToken == pdFALSE)
        {
          dwCheck = OS_SIG_TIMOUT;
          hsDEBUG_LOW_LEVEL_ERR_HANDLE(dwCheck);
        }
      }
      //--------------------------------------------------------------------------
    }
    else
    {
    }
    
  }
}


/**
  * @brief  
  * @param  None
  * @retval None
  */
void hsDEBUG_UART_CLI_RX_App(void *p_vParam)
{
  //CLI Val
  uint8_t cInputIndex = 0; 
  uint8_t cReceivedValue;
  char uTempStr[2] = {0};
  
  BaseType_t xToken;
  uint32_t dwWaitTime;
  int32_t dwCheck = 0;
  
  dwCheck = BotnLE_BLE_Config(&g_tBLE_Drv, RWRK_USART1_PP, PORT_NUM_USART1, 19200);
  if(dwCheck) hsDEBUG_ERROR_HANDLE(dwCheck);
  
  HW_BLE_Power_ONnOFF(ON);

  
  //CLI Config
  vRegisterCLICommands();
  hsDebug_MSG("*** Micro Optics Test Command Line Interface ***\n");
  cliWrite(cli_prompt);
  
  for(;;)
  {
    if(HW_ReadPin_BLE_ConnectStatus())
    {
    //--------------------------------------------------------------------------
    //CLI RX 
    dwWaitTime = portMAX_DELAY;
    xToken = xQueueReceive(g_xQueDEBUG_UART_CLI_RX_DAT_Handle, &cReceivedValue, dwWaitTime);
    if(xToken == pdTRUE)
    {
      cRxedChar = cReceivedValue & 0xFF;
      uTempStr[0] = cRxedChar;
      
      cliWrite(uTempStr); //echo recevied char
      
      if( (cRxedChar == '\r') || (cRxedChar == '\n') )
      {
        CLI_HandleNewline(pcInputString, cOutputBuffer, &cInputIndex); //// user pressed enter, process the command
      }
      else
      {
        CLI_HandleCharacterInput(&cInputIndex, pcInputString); //user pressed a character add it to the input string    
      }
    }
    //--------------------------------------------------------------------------
    }
    else
    {
#if 0
      dwCheck = BoTnLE_AT_Command_Response(&g_tBLE_Drv, g_uBLE_Read_Rx_Buff, 500);
      if(dwCheck == 0)
      {
        hsDebug_MSG("%s\n", g_uBLE_Read_Rx_Buff);
        for(dwCnt = 0; dwCnt< BOTNLE523_RX_BUFF_SZ;dwCnt++) g_uBLE_Read_Rx_Buff[dwCnt] = 0;
      }
#endif      
    }
  }
}
#endif

//------------------------------------------------------------------------------

#if 0
//DEBUG_USART_CLI_Function
/**
  * @brief  
  * @param  None
  * @retval None
  */
int32_t hsDEBUG_UART_TX_Char(char uDat)
{
  BaseType_t xToken;
  UBaseType_t xCnt;
  int32_t dwCheck = 0;
  
  xCnt = uxQueueSpacesAvailable(g_xQueDEBUG_UART_CLI_TX_DAT_Handle);
  if(xCnt < 2)
  {
    vTaskPrioritySet(g_xDEBUG_UART_CLI_TX_App_Task, hsDEBUG_UART_CLI_TX_APP_MAX_PRIO);
    vTaskDelay(hsDEBUG_UART_CLI_TX_CMPLT_TIME);
    vTaskPrioritySet(g_xDEBUG_UART_CLI_TX_App_Task, hsDEBUG_UART_CLI_TX_APP_PRIO);
  }
  
  if(uDat == '\n')
  {
    uDat = '\r';
    xToken = xQueueSend(g_xQueDEBUG_UART_CLI_TX_DAT_Handle, &uDat, 0);
    if(xToken == pdTRUE)
    {
      uDat = '\n';
      xToken = xQueueSend(g_xQueDEBUG_UART_CLI_TX_DAT_Handle, &uDat, 0);
    }
  }
  else
  {
    xToken = xQueueSend(g_xQueDEBUG_UART_CLI_TX_DAT_Handle, &uDat, 0);
  }
  
  if(xToken == pdFALSE)
  {
    dwCheck = OS_QUE_FULL;
  }
  
  return dwCheck;
}
#endif

/**
  * @brief  
  * @param  None
  * @retval None
  */
// hsDebug_MSG가 호출하는 함수는 이제 큐에 넣는 역할만 함
int32_t hsDEBUG_UART_TX_String(char *p_uStringData)
{
  while(*p_uStringData)
  {
#if BLE_CON_CK      
    //BLE가 연결 했을 때면 QUE에 데이터를 넣는다. 
    if(HW_ReadPin_BLE_ConnectStatus())
    {
#endif
      // g_async_tx_queue에 문자를 하나씩 보냄
      xQueueSend(g_async_tx_queue, p_uStringData++, 0);
#if BLE_CON_CK  
    }
#endif
  }
  
  return 0;
}

#if 0
int32_t hsDEBUG_UART_TX_String(char *p_uStringData)
{
  int32_t dwCheck = 0;
  
  while(*p_uStringData)
  {
    dwCheck = hsDEBUG_UART_TX_Char(*p_uStringData++);
    if(dwCheck)
    {
      hsDEBUG_ERROR_HANDLE(dwCheck);
      break;
    }
  }
  
  return dwCheck;
}
#endif


/**
  * @brief  문자열을 UART로 동기식(Blocking)으로 출력
  * @param  None
  * @retval 전송이 완료될 때까지 함수는 반환되지 않습

g_cli_puts_Buffer
  */
static void CLI_puts(const char *str)
{
  int tx_idx = 0;
  const char *ptr = str;
  char current_char;
  
  while ( ( (current_char = *ptr++) != '\0') && (tx_idx < (sizeof(g_cli_puts_Buffer) - 2)) )
  {
    if (current_char == '\n')
    {
      g_cli_puts_Buffer[tx_idx++] = '\r';
    }
    
    g_cli_puts_Buffer[tx_idx++] = current_char;
  }
  
  g_cli_puts_Buffer[tx_idx] = '\0';
  
  if (tx_idx > 0)
  {
    // 세마포어가 비어있는지 확인하고 비우기 (안전장치)
    if (uxSemaphoreGetCount(g_tx_complete_signal) > 0) xSemaphoreTake(g_tx_complete_signal, 0);
    
    // DMA/IT로 전송 시작
    port_hsDEBUS_UART_TX_Run(p_tDEBUG_UART_PP_DRV->p_PP_Drv, (uint8_t*)g_cli_puts_Buffer, tx_idx);
    
    xSemaphoreTake(g_tx_complete_signal, pdMS_TO_TICKS(hsDEBUG_UART_CLI_TX_CMPLT_TIME));
  }
  
}


/**
  * @brief  
  * @param  None
  * @retval None
  */
void vRegisterCLICommands(void)
{
  int32_t dwCnt;
  
  for(dwCnt = 0; xCommandList[dwCnt].pcCommand != NULL ; dwCnt++) FreeRTOS_CLIRegisterCommand(&xCommandList[dwCnt]);
}


/**
  * @brief  
  * @param  None
  * @retval None
  */

/**
  * @brief  
  * @param  None
  * @retval None
  */

/**
  * @brief  
  * @param  None
  * @retval None
  */

/**
  * @brief  
  * @param  None
  * @retval None
  */

/**
  * @brief  
  * @param  None
  * @retval None
  */
