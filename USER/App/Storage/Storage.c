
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
#include "Storage.h"

//HW
#include "EEPROM_nonOS.h"

//Handle 
#include "SystemData.h"
#include "Storage_Interface.h"

/* Const --------------------------------------------------------------------- */

//Other
// 기존 ROM 인터페이스에 있던 상수들을 가져옵
#define ROM_USE_CHECK_VAL      (250620L) // EEPROM 초기화 여부 확인용 매직 넘버
#define EEPROM_DEVICE_ADDRESS  (0xA2)
#define EEPROM_MAX_SIZE        (32768L)

// [수정] EEPROM 메모리 맵 정의
#define MAX_TEST_RESULT_COUNT      100 // 예시: 최대 100개의 테스트 결과를 저장


#define IS_ROM_ADDR(addr) (addr >= IDDD_DBA_REG_ADDRESS_ROM_START && addr < IDDD_DBA_REG_ADDRESS_ROM_MAX)
#define ROM_INDEX(addr)   (addr - IDDD_DBA_REG_ADDRESS_ROM_START)

#define ROM_ADDRESS_CONFIG_START        0
#define ROM_ADDRESS_CONFIG_END          (ROM_ADDRESS_CONFIG_START + sizeof(SystemConfig_t))

#define ROM_ADDRESS_TEST_START          ROM_ADDRESS_CONFIG_END
#define ROM_ADDRESS_TEST_END            (ROM_ADDRESS_TEST_START + (sizeof(TestResultData_t) * MAX_TEST_RESULT_COUNT)

//#define ROM_ADDRES_TEST_NUM             (ROM_ADDRES_CONFIG + sizeof(g_rom_cache))
//#define ROM_ADDRES_LOG                  (ROM_ADDRES_TEST_NUM + sizeof(g_test_number))

/* Extern --------------------------------------------------------------------*/
extern I2C_HandleTypeDef hi2c1;

/* Private variables ---------------------------------------------------------*/
//Normal
// [핵심] 설정 값 캐시와 보호용 뮤텍스를 Storage_App이 직접 소유
static SystemConfig_t g_config_cache;

// EEPROM 드라이버 핸들을 static으로 선언
static EEPROM_Drv_t g_eeprom_handle;

/* Private function prototypes -----------------------------------------------*/
static void Storage_SetDefaultSettings_unlocked(void);

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/


/**
  * @brief  StorageApp의 태스크와 큐를 생성합니다. L2 인터페이스에서 호출 
  * @param  priority: 생성할 태스크의 우선순위: 
  * @param  stack_size_words: 태스크에 할당할 스택 크기 (워드 단위): 
  * @retval  0: 성공, 그 외: 실패
  */
int32_t Storage_Init(void)
{
  int32_t dwCheck = 0;
  
  // EEPROM 드라이버를 초기화
  //dwCheck = hsEEROM_DRV_Config(&g_eeprom_handle, RWRK_I2C1_PP, EEPROM_DEVICE_ADDRESS, 64, EEPROM_MAX_SIZE, 2, 10);
  dwCheck = EEPROM_Config(&g_eeprom_handle, (void *)&hi2c1, EEPROM_DEVICE_ADDRESS, 64, EEPROM_MAX_SIZE, 2, 10);
  if(dwCheck) return STORAGE_SYS_ERR;
  
  return 0;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */


//------------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval 사용 시 __disable_irq(), __enable_irq()  사용 
  */
int32_t Storage_LoadSettings(void)
{
  int32_t dwCheck = 0;
    
  // EEPROM에서 데이터를 읽어 g_config_cache에 저장합니다.
  dwCheck = EEPROM_Read(&g_eeprom_handle, ROM_ADDRESS_CONFIG_START, (uint8_t*)&g_config_cache, sizeof(SystemConfig_t));
  if(dwCheck) return dwCheck;
  
  if(g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ADDRESS_ROM_START)] != ROM_USE_CHECK_VAL)
  {
    // 유효하지 않으면 기본값으로 캐시를 채웁
    Storage_SetDefaultSettings_unlocked();
    
    //// 기본값을 EEPROM에 저장하도록 요청
    //Storage_SaveSettings();
    dwCheck = STORAGE_UNINITIALIZED; //"초기화 필요" 상태를 반환
  }
  
  return dwCheck;
}



/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Storage_GetSetting(uint16_t address, uint32_t *p_value)
{
  int32_t status = STORAGE_ADD_ERR; // Address error
  
  if(IS_ROM_ADDR(address)) 
  {
    *p_value = g_config_cache.rom_data[ROM_INDEX(address)];
    status = 0;
  }
      
  return status;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Storage_SetSetting(uint16_t address, uint32_t value)
{
  int32_t status = STORAGE_ADD_ERR; // Address error
  
  if (IS_ROM_ADDR(address))
  {
    g_config_cache.rom_data[ROM_INDEX(address)] = value;
    status = 0;
  }
  
  return status;
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
int32_t Storage_SaveSettings(void)
{
  int32_t dwCheck = 0;
  
  // EEPROM에서 데이터를 읽어 g_config_cache에 저장합니다.
  dwCheck = EEPROM_Write(&g_eeprom_handle, ROM_ADDRESS_CONFIG_START, (uint8_t *)&g_config_cache, sizeof(SystemConfig_t));
    
  return dwCheck;
}


/**
  * @brief  ROM 캐시를 공장 초기값으로 설정, 이 함수는 반드시 뮤텍스가 잠긴 상태에서만 호출, 함수 이름 끝에 _unlocked를 붙여 내부 전용임
  * @param 
  * @param  
  * @retval 
  */
static void Storage_SetDefaultSettings_unlocked(void)
{
  //if(g_rom_cache == NULL) return;
  
  // ROM 캐시의 첫 부분에 유효성 검사를 위한 매직 넘버를 씁
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ADDRESS_ROM_START)] = ROM_USE_CHECK_VAL;
  
  // LED 광량 관련 기본값 설정
  
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_LED1)] = 300;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_LED2)] = 300;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_LED3)] = 300;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_LED4)] = 300;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_LED5)] = 300;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_LED6)] = 300;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_LED7)] = 300;
  
  // 포토다이오드(PD) 보정 관련 기본값 설정
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_PD1)] = 0;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_PD2)] = 0;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_PD3)] = 0;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_PD4)] = 0;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_PD5)] = 0;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_PD6)] = 0;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_ROM_PD7)] = 0;

  // 측정 시간 관련 기본값 설정
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_LED_ON_TIME)] = 1000;
  g_config_cache.rom_data[ROM_INDEX(IDDD_DBA_REG_PD_SCAN_TIME)] = 1200;

  // TODO: 여기에 다른 ROM 설정값들의 기본값을 추가할 수 있습니다.  
}




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
