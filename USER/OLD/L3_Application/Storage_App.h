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
#ifndef __STORAGE_APP_H__
#define __STORAGE_APP_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
 
//Interface
#include "Storage_Interface.h"

//------------------------------------------    
#define STORAGE_APP_MEM      (128L) ////128 x 4 = 512 Byte
#define STORAGE_APP_PRIO     (tskIDLE_PRIORITY + 0) // 6 5 4 3 2 1 |0|


//------------------------------------------
// L3 태스크와 L2 인터페이스가 주고받을 명령 구조체
typedef struct
{
  StorageCmdType_t cmdType;
  
  union
  {
    TestResultData_t test_result;
    SystemLog_t system_log;
  }payload;
  
}StorageCmd_t;

//function
int32_t Storage_App_CreateTask(uint32_t priority, uint16_t stack_size_words);

QueueHandle_t Storage_App_GetQueueHandle(void);

 // --- L2가 호출할 새로운 함수들 ---
int32_t Storage_App_LoadSettings(void);
int32_t Storage_App_GetSetting(uint16_t address, uint32_t *p_value);
int32_t Storage_App_SetSetting(uint16_t address, uint32_t value);
    
#endif /* __STORAGE_APP_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
