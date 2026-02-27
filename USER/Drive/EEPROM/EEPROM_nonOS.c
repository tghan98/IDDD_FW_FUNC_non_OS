
/**
  ******************************************************************************
  * @file           : 
  * @brief          : 
  ******************************************************************************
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
/* Includes ------------------------------------------------------------------*/
#include "EEPROM_nonOS.h"

//HW
#include "port_hsEEPROM_Drv.h"

//Interface & Handle

//-----------------------------------------------------------------------------
//define 
#define EEPROM_PAGE_MAX                         128 // EEPROM 최대 페이지 128 byte


//Other

//HAL_Delay를 사용 불가(전처인터럽트 Disable)로 SW Delay을 만들기 위한 계수    
#define EEPROM_MCU_HZ                           (56000000L)
#define EEPROM_1_MSEC                           (EEPROM_MCU_HZ/1000L)

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/


/* Private function prototypes -----------------------------------------------*/

static int32_t EEPROM_WritePage(EEPROM_Drv_t *p_tDRV, uint16_t wMemAddress, 
                                const uint8_t *p_uData, uint16_t wSize);

static void EEPROM_SW_Delay(uint32_t dwDelay_msec);



#define EEPROM_DELAY                    EEPROM_SW_Delay

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/

/**
* @brief  EEPROM 드라이버를 초기화합니다.
* @param  p_tDRV: EEPROM 드라이버 핸들 포인터
* @param  p_HAL_Drv: I2C의 HAL 드라이버 핸들 (e.g., &hi2c1)
* @param  uROM_DEV_Address: EEPROM의 I2C 디바이스 주소
* @param  dwPage_Size: EEPROM의 페이지 크기 (bytes)
* @param  dwROM_MAX_Size: EEPROM의 전체 크기 (bytes)
* @param  dwROM_Add_Size: EEPROM 메모리 주소 크기 (I2C_MEMADD_SIZE_8BIT or I2C_MEMADD_SIZE_16BIT)
* @param  dwPage_WR_Delay: 페이지 쓰기 후 대기 시간 (ms)
* @retval 0: 성공, 음수: 에러
*/
int32_t EEPROM_Config(EEPROM_Drv_t *p_tDRV, void *p_HAL_Drv, 
                           uint8_t uROM_DEV_Address, uint32_t dwPage_Size, 
                           uint32_t dwROM_MAX_Size, uint32_t dwROM_Add_Size, 
                           uint32_t dwPage_WR_Delay)
{
  int32_t dwCheck  = 0;
  
  if( (p_tDRV == NULL) && (p_HAL_Drv == NULL) ) return EEPROM_SYSTEM_ERROR;
  if(dwPage_Size > EEPROM_PAGE_MAX) return EEPROM_PAGE_OVER_ERROR;
  
  //HAL Drive
  p_tDRV->p_HAL_Drv = p_HAL_Drv;
  
  //ROM Dev Infor
  p_tDRV->uROM_DEV_Address = uROM_DEV_Address;
  p_tDRV->dwROM_Page_Size = dwPage_Size;
  p_tDRV->dwROM_Max_Size = dwROM_MAX_Size;
  p_tDRV->dwROM_Address_Size = dwROM_Add_Size;
  p_tDRV->dwROM_Page_Wrie_Delay_MS = dwPage_WR_Delay;
      
  return dwCheck;
}


/**
* @brief  EEPROM에 데이터를 씁니다.
* @param  p_tDRV: EEPROM 드라이버 핸들 포인터
* @param  wStore_StartAddress: 데이터를 쓸 시작 주소
* @param  p_uWrite: 쓸 데이터가 담긴 버퍼 포인터
* @param  wWrite_Size: 쓸 데이터의 크기 (bytes)
* @retval 0: 성공, HAL_Status 에러 코드
*/
int32_t EEPROM_Write(EEPROM_Drv_t *p_tDRV, uint16_t wStore_StartAddress, 
                      const uint8_t *p_uWrite, uint16_t wWrite_Size)

{
  int32_t dwCheck = 0;
  uint16_t current_addr = wStore_StartAddress;
  uint16_t bytes_to_write = wWrite_Size;
  uint16_t tx_size;
  
  uint16_t offset_in_page;
  
  const uint8_t* p_current_data = p_uWrite; // 별도 포인터 사용
  
  if (p_tDRV == NULL || p_current_data == NULL) return EEPROM_SYSTEM_ERROR;
  
  if (wStore_StartAddress + wWrite_Size > p_tDRV->dwROM_Max_Size)
  {
    // 쓰기 크기가 EEPROM 용량을 초과하면 쓸 수 있는 만큼만 조정
    bytes_to_write = p_tDRV->dwROM_Max_Size - wStore_StartAddress;
  }
  
  __disable_irq(); // I2C 통신 중 인터럽트 방지를 위해 비활성화
  
  do
  { 
    offset_in_page = current_addr % p_tDRV->dwROM_Page_Size;
   
    // 1. 페이지 경계에 맞추기 위한 첫 쓰기 (만약 시작 주소가 페이지의 시작이 아니라면)
    if (offset_in_page != 0)
    {
      tx_size = p_tDRV->dwROM_Page_Size - offset_in_page;
      if (tx_size > bytes_to_write) tx_size = bytes_to_write;
      
      dwCheck = EEPROM_WritePage(p_tDRV, current_addr, p_current_data, tx_size);
      if (dwCheck != 0) break;
      
      current_addr += tx_size;
      p_current_data += tx_size;
      bytes_to_write -= tx_size;
    }
    
  }while(0);
  
  if(dwCheck == 0)
  {
  
    // 2. 페이지 크기 단위로 쓰기
    while (bytes_to_write >= p_tDRV->dwROM_Page_Size)
    {
      tx_size = p_tDRV->dwROM_Page_Size;
      
      dwCheck = EEPROM_WritePage(p_tDRV, current_addr, p_current_data, tx_size);
      if (dwCheck != 0) break;
      
      current_addr += tx_size;
      p_current_data += tx_size;
      bytes_to_write -= tx_size;
    }
    
    if(dwCheck == 0)
    {
      // 3. 남은 데이터 쓰기
      if (bytes_to_write > 0)
      {
        dwCheck = EEPROM_WritePage(p_tDRV, current_addr, p_current_data, bytes_to_write);
      }
    }
  }
    
  __enable_irq(); // 인터럽트 재활성화
  
  return dwCheck;
}

/**
* @brief  EEPROM에서 데이터를 읽어옵니다.
* @param  p_tDRV: EEPROM 드라이버 핸들 포인터
* @param  wRead_StartAddress: 데이터를 읽어올 시작 주소
* @param  p_uReadBuf: 읽어온 데이터를 저장할 버퍼 포인터
* @param  wRead_Size: 읽어올 데이터의 크기 (bytes)
* @retval 0: 성공, 그 외: HAL_Status 에러 코드
*/
int32_t EEPROM_Read(EEPROM_Drv_t *p_tDRV, uint16_t wRead_StartAddress, 
                      uint8_t *p_uReadBuf, uint16_t wRead_Size)
{
  int32_t dwCheck = 0;
  uint32_t read_size = wRead_Size; // 실제 읽을 크기를 저장할 변수
  
  __disable_irq(); // I2C 통신 중 인터럽트 방지를 위해 비활성화
  
  do
  {
    // 요청한 주소+크기가 EEPROM 최대 크기를 넘어서는지 확인
    if (wRead_StartAddress + wRead_Size > p_tDRV->dwROM_Max_Size)
    {
      // 넘어선다면, 실제 읽을 수 있는 크기만 계산
      read_size = p_tDRV->dwROM_Max_Size - wRead_StartAddress;
    }
    
    
    if(read_size <= 0) // 읽을 데이터가 없으면 종료
    {
      break;
    }
    
    dwCheck = port_hsEEPROM_Read(p_tDRV->p_HAL_Drv, p_tDRV->uROM_DEV_Address, 
                                 wRead_StartAddress, p_tDRV->dwROM_Address_Size, 
                                 p_uReadBuf, read_size); // 계산된 read_size 사용
  }while(0);

  __enable_irq(); // 인터럽트 다시 활성화
  
  return dwCheck;
}

//-----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None pdTRUE 
  */

static int32_t EEPROM_WritePage(EEPROM_Drv_t *p_tDRV, uint16_t wMemAddress, 
                                const uint8_t *p_uData, uint16_t wSize)
{
  int32_t dwCheck = port_hsEEPROM_Write(p_tDRV->p_HAL_Drv, p_tDRV->uROM_DEV_Address,
                                        wMemAddress, p_tDRV->dwROM_Address_Size,
                                        (uint8_t *)p_uData, wSize);
  if(dwCheck == 0)
  {
    EEPROM_DELAY(p_tDRV->dwROM_Page_Wrie_Delay_MS);
  }
  
  return dwCheck;
}

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

//----------------------------------------------------------------------------
/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */
static void EEPROM_SW_Delay(uint32_t dwDelay_msec)
{
  uint32_t dwCnt[2] = {0}; // __disable_irq() 시 HAL_Delay 동작 하지 않음 SW Delay 필요
  
  for(dwCnt[0] = 0; dwCnt[0] <  dwDelay_msec; (dwCnt[0])++)
  {
    for(dwCnt[1] = 0; dwCnt[1] < EEPROM_1_MSEC ; (dwCnt[1])++)
    {
      asm("NOP");
    }
  }
  
}


/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */

/**
  * @brief  This 
  * @param  file: 
  * @param  line: 
  * @retval None
  */   

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
