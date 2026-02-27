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
    
//------------------------------------------    
#define SYSDAT_SYSTEM_ERR       (-1)    
#define SYSDAT_ADD_ERR          (-2)
#define SYSDAT_ACCESS_ERR       (-3)
    
//-----------------------------------------

enum IDDD_DBA_REG_ADDRESS_RAM
{
  IDDD_DBA_REG_ADDRESS_RAM_START = 100,
  
  IDDD_DBA_REG_ADDRESS_RAM_SEL_OPT_CH,
  
  IDDD_DBA_REG_ADDRESS_RAM_SEL_LED_CH,
  IDDD_DBA_REG_ADDRESS_RAM_SEL_PD_CH,
  
  IDDD_DBA_REG_ADDRESS_RAM_BLE_STA,
  IDDD_DBA_REG_ADDRESS_RAM_BAT_STA,
  IDDD_DBA_REG_ADDRESS_RAM_SQ_STA,
  IDDD_DBA_REG_ADDRESS_RAM_ERR_STA,
  
  IDDD_DBA_REG_ADDRESS_RAM_FLU_A_STA,
  IDDD_DBA_REG_ADDRESS_RAM_FLU_B_STA,
  IDDD_DBA_REG_ADDRESS_RAM_COVID_STA,
  
  IDDD_DBA_REG_ADDRESS_RAM_MAX
};

//Device State
enum BLE_STATUS
{
  staBLE_DISCON = 0,
  staBLE_CONEC,
  
  staBLE_MAX
};

enum BAT_STATUS
{
  staBAT_OFF,
  staBAT_BLNK_1,
  staBAT_1,
  staBAT_2,
  staBAT_3,
  
  staBAT_MAX
};

enum SQ_STATUS
{
  staSQ_IDLE,
  staSQ_COD_IN,
  staSQ_CST_IN,
  staSQ_SMPL_IN,
  staSQ_INCU_RN,
  staSQ_ANALYZING,
  staSQ_RES_RN,
  
  staSQ_MAX
};

enum ERR_STATUS
{
  staERR_NONE = 0,
  staERR_WARNING,       //Blink
  staERR_ERROR,         //Error On
  
  staERR_MAX    
};

enum RES_NEG_POS_STATUS
{  
  staRES_NEG,
  staRES_POS,

  staRES_ALL,
    
  staRES_MAX
};



//------------------------------------------

//function
void SystemData_Init(void);

int32_t SystemData_Read(uint16_t address, uint32_t *p_dwData);
int32_t SystemData_Write(uint16_t address, uint32_t dwData);
int32_t SystemData_RunTransaction(void (*p_TransactionFunc)(void *), void *p_vContext);

#endif /* __SYSTEM_DATA_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
