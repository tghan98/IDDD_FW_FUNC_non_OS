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
#ifndef __MAIN_COM_IF_H__
#define __MAIN_COM_IF_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
    
//------------------------------------------    
#define MAIN_COM_SUCCESS                (0)

#define MAIN_COM_SYSTEM_ERR             (-1)

#define MAIN_COM_BUSY                   (-2)    

#define MAIN_COM_RXQUE_FULL               (-10)    
#define MAIN_COM_RXQUE_EMPTY              (-11)    

#define MAIN_COM_RX_CMD_NOTHING         (-12)    
    
//------------------------------------------

//function
void MainCom_If_Init(void);
void MainCom_Run(void);

int32_t MainCom_If_Print(uint8_t *p_uStr, uint32_t dwLen);


#endif /* __MAIN_COM_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
