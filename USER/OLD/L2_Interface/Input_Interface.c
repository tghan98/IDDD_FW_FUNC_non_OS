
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
#include "Input_Interface.h"

//HW

//Interface & Handle

//App
 #include "IDDD_Input_App.h" // L3 App의 함수를 호출하기 위해 포함

//-----------------------------------------------------------------------------
//define 
#define INPUT_CMD_QUE_SZ               10

//OS Config
//QueueHandle_t g_xIDDD_Input_Cmd_QueHandle;

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS Val
// L2 인터페이스가 내부적으로 저장할 L3 큐 핸들
static QueueHandle_t g_input_queue_handle = NULL;
/* Private function prototypes -----------------------------------------------*/

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  :Input_Interface Init 함수
  * @param  : 
  * @param  : 
  * @retval :0 정상, 아니면 에러 
  */
int32_t IDDD_Input_Interface_Init(void)
{
  int32_t dwCheck = 0;
  
  if (IDDD_Input_App_CreateTask(IDDD_INPUT_APP_PRIO, IDDD_INPUT_APP_MEM) != 0)
  {
    return -1;
  }
  
  // 2. 생성된 큐의 핸들을 한번만 가져와서 내부 변수에 저장
  g_input_queue_handle = IDDD_Input_App_GetQueueHandle();
  if (g_input_queue_handle == NULL) return -2; // 큐 핸들을 가져오기 실패
  
  return dwCheck;
}

//------------------------------------------------------------------------------
/**
  * @brief  : SystemControl 등 다른 모듈에서 Input App으로 명령을 보낼 때 사용
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t IDDD_InputCmd_Send(InputCmd_t *p_tSendMem, uint16_t wPutWaitTime)
{
  int32_t dwCheck = 0;
  BaseType_t xToken;
  
  if(g_input_queue_handle == NULL) return -1;
  
  xToken = xQueueSend(g_input_queue_handle, p_tSendMem, wPutWaitTime);
  if(xToken == pdFAIL) return INPUT_QUE_FULL;
  
  return dwCheck;
}


/**
  * @brief  : SystemControl 등 다른 모듈에서 Input App이 보낸 이벤트를 받을 때 사용
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t IDDD_InputCmd_Get(InputCmd_t *p_tGetMem, uint16_t wGetWaitTime)
{
  int32_t dwCheck = 0;
  BaseType_t xToken;
  
  if(g_input_queue_handle == NULL) return -1;
  
  xToken = xQueueReceive(g_input_queue_handle, p_tGetMem, wGetWaitTime);
  if(xToken == pdFAIL) return INPUT_QUE_EMPTY;
  
  return dwCheck;
}

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
