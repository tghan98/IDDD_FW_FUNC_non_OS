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
#ifndef __STORAGE_H__
#define __STORAGE_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
 
//Interface
#include "Storage_Interface.h"

//------------------------------------------    

//------------------------------------------

    
    
//function
int32_t Storage_Init(void);
    
int32_t Storage_LoadSettings(void);
int32_t Storage_SaveSettings(void);

int32_t Storage_GetSetting(uint16_t address, uint32_t *p_value);
int32_t Storage_SetSetting(uint16_t address, uint32_t value);
    
#endif /* __STORAGE_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
