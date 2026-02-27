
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
#include "Storage_Interface.h"

//HW
// 실제 EEPROM 드라이버 헤더를 포함
#include "hsEEPROM_Drv.h"

//Interface & Handle
#include "SystemData.h"

//App
#include "Storage_App.h" // L3 App의 함수를 호출하기 위해 포함


//-----------------------------------------------------------------------------
//define 

//OS Config


//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS Val
// L2 인터페이스가 내부적으로 저장할 L3 큐 핸들
static QueueHandle_t g_storage_queue_handle = NULL;

/* Private function prototypes -----------------------------------------------*/

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  : Storage 시스템을 초기화합니다. (내부적으로 L3 태스크를 생성), 시스템 시작 시 User_Main 등에서 한 번만 호출
  * @param  : 
  * @param  : 
  * @retval : 0: 성공, 그 외: 실패
  */
int32_t Storage_Interface_Init(void)
{
  // L3의 태스크 생성 함수를 호출
  // Storage 태스크는 중요도가 낮으므로 낮은 우선순위를 부여
  if(Storage_App_CreateTask(STORAGE_APP_PRIO, STORAGE_APP_MEM) != 0) return STORAGE_SYS_ERR;
  
  // 생성된 큐의 핸들을 한번만 가져와서 내부 변수에 저장
  g_storage_queue_handle = Storage_App_GetQueueHandle();
  if(g_storage_queue_handle == NULL) return STORAGE_NULL_ERR;
  
  return 0;
}


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Storage_TriggerSaveConfiguration(void)
{
  StorageCmd_t Send;
  BaseType_t xToken;
  
  if(g_storage_queue_handle == NULL) return STORAGE_NULL_ERR;
  
  // L3 태스크에 전달할 명령을 생성
  Send.cmdType = STORAGE_CMD_SAVE_SETING;
  
  xToken = xQueueSend(g_storage_queue_handle, &Send, 0);
  if(xToken != pdPASS) return STORAGE_QUE_FULL;
  
  return 0;
}

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Storage_LoadConfiguration(void)
{
  // 이 함수는 이제 L3의 로딩 함수를 호출하는 역할만
  return Storage_App_LoadSettings();
}


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
 int32_t Storage_GetSetting(uint16_t address, uint32_t *p_value)
 {
   // L3의 Getter 함수를 호출
   return Storage_App_GetSetting(address, p_value);
 }

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Storage_SetSetting(uint16_t address, uint32_t value)
{
  // L3의 Setter 함수를 호출
  return Storage_App_SetSetting(address, value);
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




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
