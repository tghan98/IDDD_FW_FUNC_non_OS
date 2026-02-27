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

//HW
#include "HS_Button_Drv.h"
#include "IDDD_ADC_Manager.h"
    
//-----------------------------------------
#define INPUT_APP_SUCCESS       (0)


#define INPUT_APP_SYSTEM_ERR    (-1)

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
  
  cmdINPUT_FORCE_SHUTDOWN, // 강제 종료 명령
  
  cmdINPUT_MAX
}Input_Cmd_t;

// 배터리 레벨 상태 정의
typedef enum
{
  BAT_LVL_0, // 0칸 (Blink)
  BAT_LVL_1, // 1칸
  BAT_LVL_2, // 2칸
  BAT_LVL_3, // 3칸
  BAT_LVL_MAX
}Battery_Level_t;

typedef enum
{
  DEVICE_STATE_INSERTED, // 또는 PRESSED
  DEVICE_STATE_REMOVED,  // 또는 RELEASED, BTN_EVENT_SHORT_PRESS
}DeviceState_t;

//-----------------------------------------    
typedef struct
{
  Input_Cmd_t tCmdType;
  
  union
  {
    BtnEvent_t eBtnEvent;
    Battery_Level_t eBatEvent;
    DeviceState_t eDeviceState;
    //uint32_t dwData;
  }payload;
  
}InputAppCmd_t;

//------------------------------------------

//function
int32_t IDDD_Input_Interface_Init(void);

int32_t InputCmd_Get(InputAppCmd_t *p_tGetCmd);

int32_t Input_Check_Run(void);

#endif /* __INPUT_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
