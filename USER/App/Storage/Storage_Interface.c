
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

//App
#include "Storage.h"


//-----------------------------------------------------------------------------
//define 

//OS Config


//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
  * @brief  : Storage 시스템을 초기화합니다. (내부적으로 L3 태스크를 생성), 시스템 시작 시 User_Main 등에서 한 번만 호출
  * @param  : 
  * @param  : 
  * @retval : 0: 성공, 그 외: 실패
  */
int32_t Storage_if_Init(void)
{
  int32_t dwCheck = 0;
  
  dwCheck = Storage_Init();
  
  return dwCheck;
}


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Storage_if_SaveConfiguration(void)
{
  return Storage_SaveSettings();
}

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Storage_if_LoadConfiguration(void)
{
  // 이 함수는 이제 L3의 로딩 함수를 호출하는 역할만
  return Storage_LoadSettings();
}


/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
 int32_t Storage_if_GetSetting(uint16_t address, uint32_t *p_value)
 {
   // L3의 Getter 함수를 호출
   return Storage_GetSetting(address, p_value);
 }

/**
  * @brief  :
  * @param  : 
  * @param  : 
  * @retval :
  */
int32_t Storage_if_SetSetting(uint16_t address, uint32_t value)
{
  // L3의 Setter 함수를 호출
  return Storage_SetSetting(address, value);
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
