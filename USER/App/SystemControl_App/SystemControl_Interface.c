
/**
  ******************************************************************************
  * @file           : 
  * @brief          : 
  ******************************************************************************
  * 0 to 10 are reserved with special registers.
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
#include "SystemControl_Interface.h"

//HW

//Handle 

//App
#include "SystemControl_App.h"

/* Const --------------------------------------------------------------------- */

//OS

//Other

/* Extern --------------------------------------------------------------------*/


/* Private variables ---------------------------------------------------------*/

//Normal

/* Private function prototypes -----------------------------------------------*/


/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/


/**
  * @brief  SystemControl 시스템을 초기화합니다. (내부적으로 L3 태스크를 생성) 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Interface_Init(void)
{
  SystemControl_App_Init();
  
  return 0;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
void SystemControl_Run(void)
{
  SystemControl_Task();
}

//------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_PowerOff(void)
{
  SystemControlCmd_t tSendData;
  
  
  tSendData.cmdType = SYS_CMD_AUTO_POWER_OFF;
  //tSendData.payload.p_dwPowerOffData = p_dwPowerOffData;
  
  return SystemControl_App_Cmd_Put(&tSendData);
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_LED_PowerSet(uint16_t wLED_ID, uint16_t wLED_Current)
{
  SystemControlCmd_t tSendData;
  
  tSendData.cmdType = SYS_CMD_SET_LED_CURRENT;
  
  tSendData.payload.setLEDCurrent_Data.wLED_ID = wLED_ID;
  tSendData.payload.setLEDCurrent_Data.wLED_Current = wLED_Current;
  
  return SystemControl_App_Cmd_Put(&tSendData);
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_LED_On_TimeSet(uint32_t dwLED_On_Time_usec)
{
  SystemControlCmd_t tSendData;
  
  tSendData.cmdType = SYS_CMD_SET_LED_ON_TIME;
  
  tSendData.payload.dwLED_On_Time = dwLED_On_Time_usec;
  
  return SystemControl_App_Cmd_Put(&tSendData);
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_ADC_TriggerSet(uint32_t dwTrigger_Time_usec)
{
  SystemControlCmd_t tSendData;
  
  tSendData.cmdType = SYS_CMD_SET_ADC_TRIGGER_TIME;
  
  tSendData.payload.dwADC_Trigger_Time = dwTrigger_Time_usec;
  
  return SystemControl_App_Cmd_Put(&tSendData);
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_OPTChannelSet(uint32_t dwOPT_Channel)
{
  SystemControlCmd_t tSendData;
  
  tSendData.cmdType = SYS_CMD_SET_OPT_CHANNEL_SELECT;
  
  tSendData.payload.dwOptChannel = dwOPT_Channel;
  
  return SystemControl_App_Cmd_Put(&tSendData);
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_SingleTrfRun(uint32_t dwScanCnt)
{
  SystemControlCmd_t tSendData;
  
  tSendData.cmdType = SYS_CMD_RUN_SINGLE_SCAN;
  
  tSendData.payload.dwScanCnt = dwScanCnt;
  
  return SystemControl_App_Cmd_Put(&tSendData);
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_SingleScanRun(void)
{
  SystemControlCmd_t tSendData;
  
  tSendData.cmdType = SYS_CMD_RUN_SINGLE_SCAN;
    
  return SystemControl_App_Cmd_Put(&tSendData);
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t SystemControl_Cmd_SaveConfiguration(void)
{
  SystemControlCmd_t tSendData;
  
  tSendData.cmdType = SYS_CMD_SAVE_SETTING_DATA;
    
  return SystemControl_App_Cmd_Put(&tSendData);
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
