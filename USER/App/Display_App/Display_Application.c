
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
#include "Display_Application.h"

//HW & Drive
#include "LED_DisplayController.h"

//Interface & Handle
#include "Display_Interface.h"

//-----------------------------------------------------------------------------
//define 
#define DISP_CMD_QUE_SZ         10
        
//Typedef
typedef struct
{
  DisplayCmd_t tCmdBuf[DISP_CMD_QUE_SZ];
  
  uint32_t dwCircHead;
  uint32_t dwCircTail;
  uint32_t dwQueCnt;
  
}DisplayCmdQue_t;
    
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

static DisplayCmdQue_t g_tDispCmdQueHandle;    

static Display_App_State_t g_eDisplay_App_State;

//Mecro 
#define DISP_ERROR                      hsGlobalErrorBlocking_2nd

/* Private function prototypes -----------------------------------------------*/

static void Display_Cmd_Que_Init(void);
static void Display_App_Error(void);

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  This  L2 인터페이스가 호출할 태스크 및 큐 생성 함수
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Display_App_Init(void)
{
  //LedDisplayController_Init();
  
  Display_Cmd_Que_Init();
  
  g_eDisplay_App_State = DISP_APP_STATE_INIT;
  
  return 0;
}
    
    

/**
  * @brief   L2 인터페이스가 호출할 큐 핸들 반환 함수 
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
void DisplayApp_Task(void)
{
  DisplayCmd_t tRunCmd;
  int32_t dwCheck; // dwCheck 초기화 제거
  
  switch(g_eDisplay_App_State)
  {
  case DISP_APP_STATE_INIT:
    
    LedDisplayController_Init();    
    g_eDisplay_App_State = DISP_APP_STATE_CMD_RUN;
    
    break;
  case DISP_APP_STATE_CMD_RUN:
    
    dwCheck = Display_Cmd_Get(&tRunCmd);
    
    if (dwCheck == DISP_APP_SUCCESS)
    {
      // 큐에 명령이 있으면 하나를 처리
      LedDisplayController_SetTargetState(tRunCmd.led_id, tRunCmd.new_state,
                                          tRunCmd.blink_period_ms);
    }
    else if(dwCheck != DISP_CMD_QUE_EMPTY)
    {
      // 큐가 비어있지 않은 다른 에러 상황
      g_eDisplay_App_State = DISP_APP_STATE_ERR;
      LedDisplayController_Init();
      Display_App_Error();
    }
    
    break;
  default: // DISP_APP_STATE_ERR Run
    
    //Error State
    // 예기치 않은 상태일 경우, 안전하게 에러 상태로 전환
    g_eDisplay_App_State = DISP_APP_STATE_ERR;
    
    break;
  }
  
  LedDisplayController_Render();
  
}


#if 0 
void DisplayApp_Task(void)
{
  DisplayCmd_t tRunCmd;
  int32_t dwCheck = DISP_APP_SYSTEM_ERR;
  
  do
  {
    switch(g_eDisplay_App_State)
    {
    case DISP_APP_STATE_INIT:
      
      LedDisplayController_Init();
      
      g_eDisplay_App_State = DISP_APP_STATE_RENDER;
      dwCheck = DISP_APP_SUCCESS;
      
      break;
    case DISP_APP_STATE_RENDER:
      
      dwCheck = Display_Cmd_Get(&tRunCmd);
      
      switch(dwCheck)
      {
      case DISP_APP_SUCCESS:
        LedDisplayController_SetTargetState(tRunCmd.led_id, tRunCmd.new_state,
                                            tRunCmd.blink_period_ms);
      case DISP_CMD_QUE_EMPTY:
        
        LedDisplayController_Render();
        
        break;
      default:
        
        g_eDisplay_App_State = DISP_APP_STATE_ERR;
        
        LedDisplayController_Init();
        
        Display_App_Error();
        
        break;
      }
      
      break;
    default: // DISP_APP_STATE_ERR Run
      
      //Error State, No ACT.
      
      break;
    }
    
  }while(dwCheck == DISP_APP_SUCCESS);
  
}
#endif

//-----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None pdTRUE 
  */
static void Display_Cmd_Que_Init(void)
{
  g_tDispCmdQueHandle.dwCircHead = 0;
  g_tDispCmdQueHandle.dwCircTail = 0;
  g_tDispCmdQueHandle.dwQueCnt = 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Display_Cmd_Put(DisplayCmd_t *p_tPutCmd)
{
  if(p_tPutCmd == NULL) return DISP_APP_SYSTEM_ERR;
  
  if(g_tDispCmdQueHandle.dwQueCnt >= DISP_CMD_QUE_SZ) return DISP_CMD_QUE_FULL;
  
  g_tDispCmdQueHandle.tCmdBuf[g_tDispCmdQueHandle.dwCircHead] = *p_tPutCmd;
  
  g_tDispCmdQueHandle.dwCircHead = 
    (g_tDispCmdQueHandle.dwCircHead  + 1) % DISP_CMD_QUE_SZ;
 
  g_tDispCmdQueHandle.dwQueCnt++;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Display_Cmd_Get(DisplayCmd_t *p_tGetCmd)
{
  int32_t result = DISP_CMD_QUE_EMPTY;
  
  if(p_tGetCmd == NULL) return DISP_APP_SYSTEM_ERR;
  
  if(g_tDispCmdQueHandle.dwQueCnt > 0 )
  {
    
    *p_tGetCmd = g_tDispCmdQueHandle.tCmdBuf[g_tDispCmdQueHandle.dwCircTail];
    
    g_tDispCmdQueHandle.dwCircTail 
      = ( g_tDispCmdQueHandle.dwCircTail + 1) % DISP_CMD_QUE_SZ;
    
    g_tDispCmdQueHandle.dwQueCnt--;
    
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
int32_t Display_CmdQue_IsDataCnt(void)
{
  return g_tDispCmdQueHandle.dwQueCnt;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Display_App_State_Read(void)
{
  return (int32_t)g_eDisplay_App_State;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void Display_App_State_Reset(void)
{
  g_eDisplay_App_State = DISP_APP_STATE_INIT;
}

//----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void Display_App_Error(void)
{
  LedDisplayController_SetTargetState(LED_ID_ERROR, LED_STATE_ON, 0);
  
  LedDisplayController_SetTargetState(LED_ID_FLU_A_POS, LED_STATE_BLINK, 1000);
  LedDisplayController_SetTargetState(LED_ID_FLU_B_POS, LED_STATE_BLINK, 1000);
  LedDisplayController_SetTargetState(LED_ID_COVID_POS, LED_STATE_BLINK, 1000);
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
