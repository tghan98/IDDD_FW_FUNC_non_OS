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
#ifndef __STRG_IF_H__
#define __STRG_IF_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

//------------------------------------------    
#define STORAGE_SYS_ERR               (-1)
#define STORAGE_NULL_ERR              (-2)

#define STORAGE_PARAM_ERR             (-3)
#define STORAGE_ADD_ERR               (-4)
#define STORAGE_ACCESS_ERR            (-5)
    
#define STORAGE_QUE_FULL               (-10)    
#define STORAGE_QUE_EMPTY              (-11)
    
#define STORAGE_UNINITIALIZED          (-15)
//---------------------------------------------------------------------    
//ROM Cache Addresss
enum IDDD_DBA_REG_ADDRESS_ROM
{
  IDDD_DBA_REG_ADDRESS_ROM_START = 200,
  IDDD_DBA_REG_ROM_LED1,
  IDDD_DBA_REG_ROM_LED2,
  IDDD_DBA_REG_ROM_LED3,
  IDDD_DBA_REG_ROM_LED4,
  IDDD_DBA_REG_ROM_LED5,
  IDDD_DBA_REG_ROM_LED6,
  IDDD_DBA_REG_ROM_LED7,
  
  IDDD_DBA_REG_ROM_PD1,
  IDDD_DBA_REG_ROM_PD2,
  IDDD_DBA_REG_ROM_PD3,
  IDDD_DBA_REG_ROM_PD4,
  IDDD_DBA_REG_ROM_PD5,
  IDDD_DBA_REG_ROM_PD6,
  IDDD_DBA_REG_ROM_PD7,
  
  IDDD_DBA_REG_LED_ON_TIME,
  IDDD_DBA_REG_PD_SCAN_TIME,
  
  IDDD_DBA_REG_ADDRESS_ROM_MAX
};

//------------------------------------------------------------------
// 저장할 테스트 결과 데이터의 구조체 (예시)
typedef struct
{
   uint32_t test_number;
   uint8_t  flu_a_result;
   uint8_t  flu_b_result;
   uint8_t  covid_result;
   // ... 기타 필요한 결과 데이터 ...
}TestResultData_t;

typedef struct
{
  uint8_t sq_cc;
  uint8_t sq_cst;
  uint8_t sq_smpl;
  uint8_t sq_incu;
  uint8_t sq_Analy;
  uint8_t ble;
  uint8_t bat;
}SystemLog_t;

typedef struct
{
  uint32_t rom_data[IDDD_DBA_REG_ADDRESS_ROM_MAX - IDDD_DBA_REG_ADDRESS_ROM_START];

}SystemConfig_t;




//-----------------------------------------

//------------------------------------------

//function

int32_t Storage_if_Init(void);

int32_t Storage_if_SaveConfiguration(void);
int32_t Storage_if_LoadConfiguration(void);

int32_t Storage_if_GetSetting(uint16_t address, uint32_t *p_value);
int32_t Storage_if_SetSetting(uint16_t address, uint32_t value);

#endif /* __STRG_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
