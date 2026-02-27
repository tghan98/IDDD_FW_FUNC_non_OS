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
#ifndef __EEPROM_NON_OS_H__
#define __EEPROM_NON_OS_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    
//------------------------------------------    
//Error
#define EEPROM_SYSTEM_ERROR               (-1)

    
#define EEPROM_PAGE_OVER_ERROR            (-5) 


//------------------------------------------


typedef struct
{
  void *p_HAL_Drv;
  
  //EEPROM Infor
  uint8_t uROM_DEV_Address;
  uint32_t dwROM_Page_Size;
  uint32_t dwROM_Max_Size;
  uint32_t dwROM_Address_Size;
  uint32_t dwROM_Page_Wrie_Delay_MS;
    
}EEPROM_Drv_t;
    
    
    
//function

int32_t EEPROM_Config(EEPROM_Drv_t *p_tDRV, void *p_HAL_Drv, 
                           uint8_t uROM_DEV_Address, uint32_t dwPage_Size, 
                           uint32_t dwROM_MAX_Size, uint32_t dwROM_Add_Size, 
                           uint32_t dwPage_WR_Delay);


int32_t EEPROM_Write(EEPROM_Drv_t *p_tDRV, uint16_t wStore_StartAddress,
                     const uint8_t *p_uWrite, uint16_t wWrite_Size);

int32_t EEPROM_Read(EEPROM_Drv_t *p_tDRV, uint16_t wRead_StartAddress, 
                      uint8_t *p_uReadBuf, uint16_t wRead_Size);


#endif /* __EEPROM_NON_OS_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
