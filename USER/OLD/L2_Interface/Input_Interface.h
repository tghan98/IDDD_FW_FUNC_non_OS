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
#ifndef __INPUT_IF_H__
#define __INPUT_IF_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

//-----------------------------------------
#define INPUT_QUE_FULL          (-10)
#define INPUT_QUE_EMPTY         (-11)
    
//------------------------------------------    
typedef enum
{
  cmdINPUT_BUTTON= 0,
  cmdINPUT_CODECHIP,
  cmdINPUT_CASSTTE,
  cmdINPUT_BLE_CONECT,
  cmdINPUT_BAT_LVL,
  
  cmdINPUT_FORCE_SHUTDOWN, // °­Á¦ Á¾·á ¸í·É
  
  cmdINPUT_MAX
}Input_Cmd_t;

// ¹èÅÍ¸® ·¹º§ »óÅÂ Á¤ÀÇ
typedef enum
{
  BAT_LVL_0, // 0Ä­ (Blink)
  BAT_LVL_1, // 1Ä­
  BAT_LVL_2, // 2Ä­
  BAT_LVL_3, // 3Ä­
  BAT_LVL_MAX
}Battery_Level_t;

typedef struct
{
  uint32_t dwCmd;
  uint32_t dwData[4];
}InputCmd_t;

//-----------------------------------------

//------------------------------------------

//function
int32_t IDDD_Input_Interface_Init(void);

int32_t IDDD_InputCmd_Send(InputCmd_t *p_tSendMem, uint16_t wPutWaitTime);
int32_t IDDD_InputCmd_Get(InputCmd_t *p_tGetMem, uint16_t wGetWaitTime);

#endif /* __INPUT_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
