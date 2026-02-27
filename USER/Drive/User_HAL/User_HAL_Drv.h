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
#ifndef __USER_HAL_DRV_H__
#define __USER_HAL_DRV_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"



//LED
enum BAT_LED_CH
{
  BAT_LED_CH1 = 0,
  BAT_LED_CH2,
  BAT_LED_CH3,
  
  BAT_LED_CH_MAX
};


enum RESULT_LED_CH
{
  RESULT_LED_POS = 0,
  RESULT_LED_NEG,
  
  RESULT_LED_MAX
};

    

//Function Type
int32_t hsHW_Config(void);


uint32_t BSP_hsSysTickTimer(uint32_t *p_TickTimer, uint32_t dwWaitTickTime);

void HW_BAT_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);
void HW_BLE_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);
void HW_Error_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);

void HW_CC_CK_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);
void HW_Cassette_CK_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);
void HW_Sample_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);
void HW_Incubator_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);

void HW_PW_LED_ONnOFF(uint32_t dwCh, uint32_t dwONnOFF);

void HW_Flu_A_LED(uint32_t dwResult_LED_Ch, uint32_t dwONnOFF);
void HW_Flu_B_LED(uint32_t dwResult_LED_Ch, uint32_t dwONnOFF);
void HW_COVID_LED(uint32_t dwResult_LED_Ch, uint32_t dwONnOFF);

void HW_All_LED_ONOFF(uint32_t dwONnOFF);


int32_t HW_DAC_CTRL(uint32_t dwDAC_12B_Count);

void *Read_UseADC_HalDrive(void);
void *Read_UseDMA_ADC_HalDrive(void);
void *Read_TRF_Timer_HalDrive(void);


void HW_BLE_Power_ONnOFF(uint32_t dwONnOFF);

int32_t HW_ReadPin_BLE_ConnectStatus(void);
int32_t HW_ReadPin_PWSW_Status(void);


void HW_PW_OnOff(uint32_t dwONnOFF);


//Error 
void HW_LowCode_Error(uint32_t dwErrData);
void HW_Error_Handle(uint32_t dwONnOFF);
void HW_Error_HardFault(void);

void HW_Error_BLE(int32_t dwCheck);
void HW_Error_BLEA(int32_t dwCheck);


void HW_Error_Analysis(uint32_t dwCheck);
void HW_Error_Sequence(uint32_t dwCheck);
void HW_Error_SystemControl(uint32_t dwCheck);

void HW_Error_MainCom(uint32_t dwCheck);


void HW_Test_Err_Input(uint32_t dwMode);

#endif /* __USER_HAL_DRV_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
