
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
#include "BoTnLE525BLE_nonOS.h"

//HW
#include "BoTnLE525BLE_Port.h"

#include "User_HAL_Drv.h"

#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdbool.h>
//Interface & Handle


//-----------------------------------------------------------------------------
//define 

//Other
#define BOTNLE_LOW_LV_ERR_HANDLE                        HW_Error_BLE

#define BOTNLE_BLE_START                                '+'            
#define BOTNLE_BLE_CR                                   '\r'

#define BOTNLE_BLE_SEND_TIME_OUT                        1000
#define BOTNLE_BLE_RECEIVE_TIME_OUT_MSEC                5000
#define BLE_POWER_ON_TIMEOUT_MS                         5000  // 5초
#define BOTNLE_WAIT_TX_COMPLETE_TIMEOUT_MS             500
#define BOTNLE_WAIT_RX_QUE_EMPTY_TIMEOUT_MS            100 
#define BOTNLE_INTER_CHAR_TIMEOUT_MS                   50 // 문자 수신 사이의 대기 시간 (50ms)    
   
#define BOTNLE_BLE_PW_ON_MSG_CNT_MIN                    15
//Typedef

/* Extern --------------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/

//OS Val

//Normale Val
static BoTnLE523_Drv_t *gp_tBotLE_Drv;

/* Private function prototypes -----------------------------------------------*/
static BoTnLE_Conncet_State_t BoTnLE_ConnectCheck(void);


/* Interrupt  ----------------------------------------------------------------*/
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void BoTLE_UART_RX_IRQ_Handler(void)
{
  int32_t dwCheck = 0;
  
  if(gp_tBotLE_Drv == NULL) return;
  
  
  dwCheck= BoTnLE_RxQueue_Put(gp_tBotLE_Drv, gp_tBotLE_Drv->uRx_Byte);
  if(dwCheck) 
  {
    //BOTNLE_RX_QUE_FULL 큐가 Full 상태는 크리티컬 에러로 보지 않는다.
    if(dwCheck !=BOTNLE_RX_QUE_FULL) BOTNLE_LOW_LV_ERR_HANDLE(dwCheck);
  }
  
  dwCheck = port_hsBoTnL525BLE_UART_RX_Run(gp_tBotLE_Drv->p_HAL_UART_Drv, 
                                           &(gp_tBotLE_Drv->uRx_Byte), sizeof(uint8_t));
  if(dwCheck) BOTNLE_LOW_LV_ERR_HANDLE(dwCheck);
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void BoTLE_UART_TX_IRQ_Handler(void)
{
  if(gp_tBotLE_Drv == NULL) return;
  
  gp_tBotLE_Drv->dwTx_Run_Flag = 0;
  
}


/*Function -------------------------------------------------------------------*/

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t BotnLE_BLE_Config(BoTnLE523_Drv_t *p_tDrv, void *p_HAL_UART_Drv, uint32_t dwBaudRate)
{
  int32_t dwCheck = 0;
  
  if( (p_tDrv == NULL) && (p_HAL_UART_Drv == NULL) ) return BOTNLE_SYSTEM_ERR;
  
  p_tDrv->p_HAL_UART_Drv = p_HAL_UART_Drv;
  p_tDrv->uBaudrate = dwBaudRate;
  
  gp_tBotLE_Drv = p_tDrv;
  
  dwCheck = port_hsBoTnL525BLE_UART_Config(p_HAL_UART_Drv, dwBaudRate, ENABLE);
  if(dwCheck == 0)
  {
    BoTnLE_RxQueue_Init(p_tDrv);    
  }
  
  p_tDrv->eBoTnLE_State = BOTNLE_STATE_IDLE;
  p_tDrv->eBoTnLE_Con_State = BOTNLE_CON_STATE_DISCON;
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

//-----------------------------------------------------------------------------

/**
* @brief  AT 명령을 생성하여 BLE 모듈로 전송합니다.
* @param  p_tDrv: BoTnLE 드라이버 핸들
* @param  fmt: printf와 동일한 형식의 문자열
* @param  ...: 가변 인자
* @retval BOTNLE_SUCCESS 또는 에러 코드
*/
int32_t BoTnLE_AT_Command_Send(BoTnLE523_Drv_t *p_tDrv, char *fmt, ...)
{
  int32_t dwCheck = 0;
  va_list args;
  int32_t len;
  uint32_t start_tick;
  
  // 1. 입력 인자 유효성 검사
  if (p_tDrv == NULL || fmt == NULL) return BOTNLE_SYSTEM_ERR;
  
  // 2. 이전 전송이 완료될 때까지 타임아웃을 걸고 대기
  //    (dwTx_Run_Flag는 TX 완료 인터럽트에서 0으로 설정됨)
  start_tick = HAL_GetTick();
  
  while(p_tDrv->dwTx_Run_Flag != 0)
  {
    if ((HAL_GetTick() - start_tick) > BOTNLE_WAIT_TX_COMPLETE_TIMEOUT_MS)
    {
      return BOTNLE_TX_BUSY_ERR;// 이전 전송이 너무 오래 끝나지 않음
    }
  }
  
  // 3. 가변 인자를 사용하여 AT 명령어 문자열 생성
  va_start(args, fmt);
  len = vsnprintf((char*)p_tDrv->uTx_Buff, BOTNLE523_TX_BUFF_SZ, fmt, args);
  va_end(args);
  
  // 4. vsnprintf 결과 확인
  
  if (len < 0) return BOTNLE_SYSTEM_ERR; //// 문자열 생성 중 에러 발생
  
  if(len >= BOTNLE523_TX_BUFF_SZ) return BOTNLE_TX_GEN_FAIL; //버퍼 크기보다 문자열이 길어서 잘렸음, 생성 실패
  else p_tDrv->dwTx_Sz = len;
  
  // 5. 전송 시작 플래그를 세우고, UART로 데이터 전송
  p_tDrv->dwTx_Run_Flag = 1;
  
  // 올바른 UART 핸들 포인터 사용
  dwCheck = port_hsBoTnL525BLE_UART_TX_Run(p_tDrv->p_HAL_UART_Drv, p_tDrv->uTx_Buff, p_tDrv->dwTx_Sz);
  if(dwCheck) p_tDrv->dwTx_Run_Flag = 0; // 전송 시작에 실패한 경우, 플래그를 다시 원상 복구
  else p_tDrv->eBoTnLE_State = BOTNLE_STATE_SEND;
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t BoTnLE_Receive_AT_Command_String(BoTnLE523_Drv_t *p_tDrv, uint32_t dwWaitTime_msec)
{
  uint32_t overall_timeout_tick; // 전체 타임아웃
  uint32_t inter_char_timeout_tick; // 문자 간 타임아웃
  uint8_t temp_rx_data;
  uint32_t rx_idx = 0;
  
  if(p_tDrv == NULL) return BOTNLE_SYSTEM_ERR;
  
  // 1. 드라이버 및 큐 초기화
  gp_tBotLE_Drv = p_tDrv;
  BoTnLE_RxQueue_Init(p_tDrv);
  memset(p_tDrv->uRx_Buff, 0, BOTNLE523_RX_BUFF_SZ);
  p_tDrv->eBoTnLE_State = BOTNLE_STATE_RECEIVE;
  
  overall_timeout_tick = HAL_GetTick() + dwWaitTime_msec;
  inter_char_timeout_tick = HAL_GetTick() + BOTNLE_INTER_CHAR_TIMEOUT_MS;
  
  // 2. 루프 조건: 버퍼가 가득 차지 않았을 때까지
  while( !(rx_idx >= (BOTNLE523_RX_BUFF_SZ-1) ) )
  {
    // 3. 전체 타임아웃 검사 (안전장치)
    if (HAL_GetTick() > overall_timeout_tick) break;
    
   // 큐에 데이터가 있으면 가져와서 버퍼에 추가
    if(BoTnLE_RxQueue_Get(p_tDrv, &temp_rx_data) == 0) // 0 is Success
    {
      p_tDrv->uRx_Buff[rx_idx++] = temp_rx_data;
      
      // 데이터가 들어왔으므로, 문자 간 타임아웃을 다시 초기화
      inter_char_timeout_tick = HAL_GetTick() + BOTNLE_INTER_CHAR_TIMEOUT_MS;
    }
    else //큐에 데이터가 없음
    {
      // 4. 문자 간 타임아웃 검사
      if(HAL_GetTick() > inter_char_timeout_tick)
      {
        if (rx_idx > 0) // 이미 수신된 데이터가 있다면, 응답이 끝난 것으로 간주
        {
          break;
        }
      }
    }
    
    HAL_Delay(1);
  }
  
  p_tDrv->eBoTnLE_State = BOTNLE_STATE_IDLE;
  
  // 5. 최종 결과 반환
  if(rx_idx == 0)
  {
    return BOTNLE_RECEIVE_TIME_OUT; // 아무 데이터도 받지 못함
  }
 
  
  p_tDrv->dwRx_Idx = rx_idx;  
  return rx_idx;
}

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
void BoTnLE_RxQueue_Init(BoTnLE523_Drv_t *p_tDrv)
{
  p_tDrv->dwRx_CircHead = 0;
  p_tDrv->dwRx_CircTail = 0;
  p_tDrv->dwRxQueCnt = 0; // 카운터 초기화
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t BoTnLE_RxQueue_Put(BoTnLE523_Drv_t *p_tDrv, uint8_t uData)
{
  
  // --- 수정: 카운터로 Full 상태 확인 ---
  if(p_tDrv->dwRxQueCnt >= BOTNLE523_RX_QUE_SZ) return BOTNLE_RX_QUE_FULL;
  
  p_tDrv->uRxQue[p_tDrv->dwRx_CircHead] = uData;
  
  p_tDrv->dwRx_CircHead = (p_tDrv->dwRx_CircHead + 1) % BOTNLE523_RX_QUE_SZ;
  
  // ISR에서는 다른 인터럽트에 의해 방해받지 않으므로 안전하게 증가
  p_tDrv->dwRxQueCnt++;
  
  return 0; // Success
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t BoTnLE_RxQueue_Get(BoTnLE523_Drv_t *p_tDrv, uint8_t* p_uData)
{
  int32_t result = BOTNLE_RX_QUE_EMPTY; // 기본값: 실패(Empty)
  
  __disable_irq();
  
  if (p_tDrv->dwRxQueCnt > 0) 
  {
    *p_uData = p_tDrv->uRxQue[p_tDrv->dwRx_CircTail];
    p_tDrv->dwRx_CircTail = (p_tDrv->dwRx_CircTail + 1) % BOTNLE523_RX_QUE_SZ;
    
    p_tDrv->dwRxQueCnt--;
    
    result = 0; //Get Success
  }
  
  __enable_irq();
  
  return result;
}
    
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t BoTnLE_RxQueue_IsDataCnt(BoTnLE523_Drv_t *p_tDrv)
{
  int32_t dwIsDataCnt;
  
   __disable_irq();
   
   dwIsDataCnt = p_tDrv->dwRxQueCnt;
   
   __enable_irq();
   
   return dwIsDataCnt;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
static BoTnLE_Conncet_State_t BoTnLE_ConnectCheck(void)
{
  if(BLE_C_CK_GPIO_Port->IDR & BLE_C_CK_Pin) return BOTNLE_CON_STATE_CONECT;
  
  return BOTNLE_CON_STATE_DISCON;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   




//--------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
BoTnLE_Conncet_State_t BoTnLE_Conncet_Check(BoTnLE523_Drv_t *p_tDrv)
{
  p_tDrv->eBoTnLE_Con_State = BoTnLE_ConnectCheck();
  
  return p_tDrv->eBoTnLE_Con_State;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
BoTnLE_Conncet_State_t BoTnLE_Conncet_CurrentState_Read(BoTnLE523_Drv_t *p_tDrv)
{
  return p_tDrv->eBoTnLE_Con_State;
}


/**
* @brief  BLE 모듈의 전원을 켜고, "+READY"와 "+ADVERTISING" 응답을 기다립니다.
* @param  p_tDrv: BoTnLE 드라이버 핸들
* @retval BOTNLE_SUCCESS: 성공
* @retval BOTNLE_SYSTEM_ERR: 드라이버 핸들 에러
* @retval BOTNLE_RECEIVE_TIME_OUT: 타임아웃 발생
* @note   이 함수는 블로킹 방식으로 동작합니다.
*/
int32_t BoTnLE_Power_On(BoTnLE523_Drv_t *p_tDrv)
{
  //int32_t dwCheck = BOTNLE_SUCCESS;
  uint32_t start_tick;
  uint8_t temp_rx_data;
  uint32_t rx_idx = 0;
  bool ready_received = false;
  bool adv_received = false;
  
  if(p_tDrv == NULL) return BOTNLE_SYSTEM_ERR;
  
  // 1. 드라이버 및 큐 초기화
  gp_tBotLE_Drv = p_tDrv;
  BoTnLE_RxQueue_Init(p_tDrv);
  memset(p_tDrv->uRx_Buff, 0, BOTNLE523_RX_BUFF_SZ);
  p_tDrv->eBoTnLE_State = BOTNLE_STATE_RECEIVE;
  
  // 2. UART 수신 시작
  //dwCheck = port_hsBoTnL525BLE_UART_RX_Run(p_tDrv->p_HAL_UART_Drv, &(p_tDrv->uRx_Byte),
  //                                         sizeof(uint8_t));
  //if(dwCheck) return dwCheck;
  
  // 3. BLE 전원 ON
  HW_BLE_Power_ONnOFF(ON);
  
  // 4. "+READY"와 "+ADVERTISING" 응답을 타임아웃 방식으로 대기
  start_tick = HAL_GetTick();
  
  while(!(ready_received && adv_received))
  {
    // 타임아웃 확인
    if (HAL_GetTick() - start_tick > BLE_POWER_ON_TIMEOUT_MS)
    {
      HW_BLE_Power_ONnOFF(OFF); // 실패 시 전원 OFF
      p_tDrv->eBoTnLE_State = BOTNLE_STATE_ERROR;
      return BOTNLE_RECEIVE_TIME_OUT;
    }
    
    // 큐에 데이터가 있으면 가져와서 버퍼에 추가
    if(BoTnLE_RxQueue_Get(p_tDrv, &temp_rx_data) == 0) // 0 is Success
    {
      if (rx_idx < (BOTNLE523_RX_BUFF_SZ - 1))
      {
        p_tDrv->uRx_Buff[rx_idx++] = temp_rx_data;
      }
    }
    
    //버퍼 내용을 확인하여 응답 문자열 검사
    if(!ready_received)
    {
      if(strstr((const char*)p_tDrv->uRx_Buff, "+READY") != NULL)
      {
        ready_received = true;
      }
    }
    
    if(!adv_received)
    {
      if (strstr((const char*)p_tDrv->uRx_Buff, "+ADVERTISING") != NULL)
      {
        adv_received = true;
      }
    }
    
    HAL_Delay(1);
  }
   p_tDrv->eBoTnLE_State = BOTNLE_STATE_IDLE; // 작업 완료 후 상태 변경
  
  return BOTNLE_SUCCESS;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
void BoTnLE_Power_OFF(BoTnLE523_Drv_t *p_tDrv)
{
  //if(p_tDrv == NULL) return BOTNLE_SYSTEM_ERR;
  
  HW_BLE_Power_ONnOFF(OFF);
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   
int32_t BoTnLE_Power_On_NonReceive(BoTnLE523_Drv_t *p_tDrv)
{
  //int32_t dwCheck = BOTNLE_SUCCESS;
  
  if(p_tDrv == NULL) return BOTNLE_SYSTEM_ERR;
  
  // 1. 드라이버 및 큐 초기화
  gp_tBotLE_Drv = p_tDrv;
  BoTnLE_RxQueue_Init(p_tDrv);
  memset(p_tDrv->uRx_Buff, 0, BOTNLE523_RX_BUFF_SZ);
  p_tDrv->eBoTnLE_State = BOTNLE_STATE_RECEIVE;
  
  // 3. BLE 전원 ON
  HW_BLE_Power_ONnOFF(ON);
  
  // 2. UART 수신 시작
  //dwCheck = port_hsBoTnL525BLE_UART_RX_Run(p_tDrv->p_HAL_UART_Drv, &(p_tDrv->uRx_Byte),
  //                                         sizeof(uint8_t));
  //if(dwCheck) return dwCheck;
    
  return BOTNLE_SUCCESS;
}




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
