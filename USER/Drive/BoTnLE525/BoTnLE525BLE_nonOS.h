/**
  ******************************************************************************
  * @file           : 
  * @brief          : 
  *                   
  ******************************************************************************
  ** 
  * 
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __BOTNLE525BLE_NON_OS_H__
#define __BOTNLE525BLE_NON_OS_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    
//------------------------------------------
#define BOTNLE_SUCCESS                 (0)    
#define BOTNLE_SYSTEM_ERR              (-1)
#define BOTNLE_TX_BUSY_ERR             (-2) // 이전 전송이 끝나지 않았을 때 발생하는 에러    
#define BOTNLE_TX_GEN_FAIL             (-3)
#define BOTNLE_RX_DATA_FAIL            (-4)
#define BOTNLE_RECEIVE_TIME_OUT        (-5)

#define BOTNLE_RX_QUE_FULL             (-10)
#define BOTNLE_RX_QUE_EMPTY            (-11)    
//-------------------------------------------

#define BOTNLE523_RX_BUFF_SZ            64
#define BOTNLE523_TX_BUFF_SZ            64

#define BOTNLE523_RX_QUE_SZ             128


typedef enum
{
  BOTNLE_CON_STATE_DISCON,
  BOTNLE_CON_STATE_CONECT,
  
  BOTNLE_CON_MAX
}BoTnLE_Conncet_State_t;

typedef enum
{
  BOTNLE_STATE_IDLE,
  BOTNLE_STATE_SEND,
  BOTNLE_STATE_RECEIVE,
  BOTNLE_STATE_ERROR,
  
  BOTNLE_STATE_MAX
}BoTnLE_State_t;

typedef struct
{
  void *p_HAL_UART_Drv;
  
  
  BoTnLE_Conncet_State_t eBoTnLE_Con_State;
  BoTnLE_State_t eBoTnLE_State;
  uint32_t uBaudrate;
  //Rx Que데이터 Get 후 처리 변수
  //uint32_t dwRx_Use_Flag;
  uint32_t dwRx_Idx;
  uint8_t uRx_Byte;
  uint8_t uRx_Buff[BOTNLE523_RX_BUFF_SZ];
  
  //Tx 처리 변수
  volatile uint32_t dwTx_Run_Flag;
  uint32_t dwTx_Sz;  
  uint8_t uTx_Buff[BOTNLE523_TX_BUFF_SZ];
  
  //Que Rx ISR 데이터를 Que에 입력 
  uint8_t uRxQue[BOTNLE523_RX_QUE_SZ];
  volatile uint32_t dwRx_CircHead;
  volatile uint32_t dwRx_CircTail;
  volatile uint32_t dwRxQueCnt; // 큐에 저장된 메시지 개수
  
  uint32_t dwLastTick;
  
}BoTnLE523_Drv_t;

//------------------------------------------


//function
int32_t BotnLE_BLE_Config(BoTnLE523_Drv_t *p_tDrv, void *p_HAL_UART_Drv, uint32_t dwdwBaudRate);


int32_t BoTnLE_AT_Command_Send(BoTnLE523_Drv_t *p_tDrv, char *fmt, ...);
int32_t BoTnLE_Receive_AT_Command_String(BoTnLE523_Drv_t *p_tDrv, uint32_t dwWaitTime_msec);

void BoTLE_UART_RX_IRQ_Handler(void);
void BoTLE_UART_TX_IRQ_Handler(void);

void BoTnLE_RxQueue_Init(BoTnLE523_Drv_t *p_tDrv);
int32_t BoTnLE_RxQueue_Put(BoTnLE523_Drv_t *p_tDrv, uint8_t uData);
int32_t BoTnLE_RxQueue_Get(BoTnLE523_Drv_t *p_tDrv, uint8_t* p_uData);
int32_t BoTnLE_RxQueue_IsDataCnt(BoTnLE523_Drv_t *p_tDrv);


BoTnLE_Conncet_State_t BoTnLE_Conncet_Check(BoTnLE523_Drv_t *p_tDrv);
BoTnLE_Conncet_State_t BoTnLE_Conncet_CurrentState_Read(BoTnLE523_Drv_t *p_tDrv);

int32_t BoTnLE_Power_On(BoTnLE523_Drv_t *p_tDrv);
int32_t BoTnLE_Power_On_NonReceive(BoTnLE523_Drv_t *p_tDrv);

void BoTnLE_Power_OFF(BoTnLE523_Drv_t *p_tDrv);


#endif /* __BOTNLE525BLE_NON_OS_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
