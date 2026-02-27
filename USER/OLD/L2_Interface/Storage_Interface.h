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

#include "IDDD_DBA_RegisterAddress.h" // ROM 주소 enum을 사용하기 위해 포함    
//------------------------------------------    
#define STORAGE_SYS_ERR               (-1)
#define STORAGE_NULL_ERR              (-2)

#define STORAGE_PARAM_ERR             (-3)
#define STORAGE_ADD_ERR               (-4)
#define STORAGE_ACCESS_ERR            (-5)
    
#define STORAGE_QUE_FULL               (-10)    
#define STORAGE_QUE_EMPTY              (-11)     
//------------------------------------------------    
// Storage App에서 실행할 명령 enum
typedef enum
{
  STORAGE_CMD_SAVE_TEST_RESULT,        //단일 테스트 결과 전체 레코드, 검사가 끝날 때마다 이 타입으로 저장 요청, 데이터는 보통 EEPROM의 순차적인 공간에 계속 누적
  STORAGE_CMD_SAVE_SETING,             //시스템의 모든 설정 및 보정 값 블록, 통신을 통해 설정이 변경, 변경된 내용,한 번에 저장하기 위해 이 타입으로 요청, 데이터는 보통 EEPROM의 고정된 특정 영역에 덮어씁
  STORAGE_CMD_SAVE_SYSTEM_LOG,         //시스템의 중요 이벤트나 에러 로그, 치명적인 에러가 발생했거나, 중요한 상태 변경, 기록을 남기기 위해 사용
  STORAGE_CMD_SAVE_MAX
  
}StorageCmdType_t;


//enum STORAGE_SETTING_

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
int32_t Storage_Interface_Init(void);

//int32_t Storage_SaveSettingData(void);

//int32_t Storage_SaveTestResult(const TestResultData_t *p_result_data);

// 필요시 다른 종류의 데이터를 저장하는 함수를 추가
// int32_t Storage_SaveSystemLog(const SystemLog_t *p_log_data);

// [동기] 부팅 시 EEPROM에서 설정을 로드
int32_t Storage_LoadConfiguration(void);

// [비동기] 현재 설정을 EEPROM에 저장하도록 요청
int32_t Storage_TriggerSaveConfiguration(void);

// [동기] RAM 캐시에서 특정 설정 값을 안전하게 읽기
int32_t Storage_GetSetting(uint16_t address, uint32_t *p_value);

// [동기] RAM 캐시에 특정 설정 값을 안전하게 쓰기
int32_t Storage_SetSetting(uint16_t address, uint32_t value);

#endif /* __STRG_IF_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
