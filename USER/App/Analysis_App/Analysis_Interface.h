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
#ifndef __ANALY_IF_H__
#define __ANALY_IF_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"

//------------------------------------------
#define ANALYSIS_SUCCESS                (0)

#define ANALYSIS_SYSTEM_ERR             (-1)

#define ANALYSIS_BUSY                   (-2)    
    
#define ANALYSIS_QUE_FULL               (-10)    
#define ANALYSIS_QUE_EMPTY              (-11)    
//------------------------------------------

#define ANALYSIS_SCAN_DATA_MAX          20


typedef enum
{
  AnalysisCmd_Single_Run,
  AnalysisCmd_All_Run,
  
  AnalysisReceiveCmd_Single_Complete,
  
  AnalysisCmd_End
}Analysis_CmdType_t;


typedef struct
{
  uint32_t dwOPT_CH;
  uint16_t wScanCnt;
  uint16_t wLED_ON_Time;
  uint16_t wADC_Trigger_Time;
  uint16_t wLED_Current;
}Analysis_RunCmd_ResourcesData_t;

typedef struct
{
  uint32_t dwOPT_CH;
  uint32_t dwDataCnt;
  uint32_t dwScanDataBuf[ANALYSIS_SCAN_DATA_MAX];
  
}Analysis_RunCmd_ReceiveData_t;


typedef struct
{
  Analysis_CmdType_t tCmdType;

  union
  {
    Analysis_RunCmd_ResourcesData_t ResourcesData;
    Analysis_RunCmd_ReceiveData_t ReceiveData;
  }payload;
  
}AnalysisCmd_t;
    


//-----------------------------------------

//------------------------------------------

//function
int32_t Analysis_Interface_Init(void);


int32_t Analysis_Single_Run(uint32_t dwOPT_CH, uint16_t wScanCnt, uint16_t wLED_ON_Time,
                            uint16_t wADC_Trigger_Time, uint16_t wLED_Current);

int32_t Analysis_Receive_ScanData(uint32_t *p_dwOPT_Ch, uint32_t *p_dwReadCnt, 
                                  uint32_t *p_dwReadMemBlock);


void Analysis_Run(void);


#endif /* __ANALY_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
