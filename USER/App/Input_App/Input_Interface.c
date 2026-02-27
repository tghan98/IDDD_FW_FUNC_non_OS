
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
#include "Input_App.h" //L3 함수 호출 


//-----------------------------------------------------------------------------
//define 

//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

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
  
  Input_App_Init();
  
  
  return dwCheck;
}

/**
  * @brief  : SystemControl 등 다른 모듈에서 Input App이 보낸 이벤트를 받을 때 사용
  * @param  : 
  * @param  : 
  * @retval :  g_tGetCmd
  */
int32_t InputCmd_Get(InputAppCmd_t *p_tGetCmd)
{
  int32_t dwCheck = 0;
  
  dwCheck = Input_Cmd_Get(p_tGetCmd);
  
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
int32_t Input_Check_Run(void)
{
  Input_App_Task();
  
  return 0;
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




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
