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
#ifndef __SYSTEM_DATA_H__
#define __SYSTEM_DATA_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

// 주소 정의는 그대로 재사용합니다. 필요시 파일 이름만 변경
#include "IDDD_DBA_RegisterAddress.h"
    
//------------------------------------------    
#define SYSDAT_PARAM_ERR        (-1)    
#define SYSDAT_ADD_ERR          (-2)
#define SYSDAT_ACCESS_ERR       (-3)
    
//-----------------------------------------


//------------------------------------------

//function
void SystemData_Init(void);

int32_t SystemData_Read(uint16_t address, uint32_t *p_dwData);

int32_t SystemData_Write(uint16_t address, uint32_t dwData);

int32_t SystemData_RunTransaction(void (*p_TransactionFunc)(void *), void *p_vContext);

#endif /* __SYSTEM_DATA_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
