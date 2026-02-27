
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
#include "SystemData.h"

//HW

//Interface & Handle
#include "string.h"

//-----------------------------------------------------------------------------
//define 

//OS Config
// 뮤텍스 대기 시간을 100ms로 정의 (이 시간 안에 못 얻으면 심각한 문제)
#define DATA_ACCESS_TIMEOUT_MS                          100
    
//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS Val

//Other
// 데이터 접근 보호를 위한 유일한 뮤텍스
static SemaphoreHandle_t g_System_Data_mutex = NULL;

// RAM 데이터의 실제 저장소 (외부 접근 불가)
static uint32_t g_ram_database[IDDD_DBA_REG_ADDRESS_RAM_MAX - IDDD_DBA_REG_ADDRESS_RAM_START];

// 주소-인덱스 변환 매크로
#define IS_RAM_ADDR(addr) (addr >= IDDD_DBA_REG_ADDRESS_RAM_START && addr < IDDD_DBA_REG_ADDRESS_RAM_MAX)
#define RAM_INDEX(addr)   (addr - IDDD_DBA_REG_ADDRESS_RAM_START)

/* Private function prototypes -----------------------------------------------*/

/* Interrupt  ----------------------------------------------------------------*/

/*Function -------------------------------------------------------------------*/


/**
  * @brief   
  * @param  
  * @param  
  * @retval 
  */   
void SystemData_Init(void)
{
  // 일반 뮤텍스 대신 재귀 뮤텍스를 생성합니다
  if(g_System_Data_mutex == NULL) g_System_Data_mutex = xSemaphoreCreateRecursiveMutex();
  
  // RAM 데이터베이스를 0으로 초기화
  memset(g_ram_database, 0, sizeof(g_ram_database));  
}

/**
  * @brief   
  * @param 
  * @param  
  * @retval 
  */   
int32_t SystemData_Read(uint16_t address, uint32_t *p_dwData)
{
  int32_t dwCheck = SYSDAT_ADD_ERR; //// Address error
  
  if (p_dwData == NULL) return SYSDAT_PARAM_ERR;
  
  if(xSemaphoreTakeRecursive(g_System_Data_mutex, pdMS_TO_TICKS(DATA_ACCESS_TIMEOUT_MS)) == pdTRUE)
  {
    // --- 뮤텍스 획득 성공 ---
    if(IS_RAM_ADDR(address))
    {
      *p_dwData = g_ram_database[RAM_INDEX(address)];
      dwCheck = 0;
    }
    
    // 작업이 끝나면 반드시 뮤텍스 반납
    xSemaphoreGiveRecursive(g_System_Data_mutex);
  }
  else
  {
    // --- 뮤텍스 획득 실패 (타임아웃 발생) ---
    // 이는 시스템에 심각한 문제가 발생했다는 신호
    dwCheck = SYSDAT_ACCESS_ERR;
  }
  
  return dwCheck;
}

/**
  * @brief   
  * @param 
  * @param  
  * @retval 
  */
int32_t SystemData_Write(uint16_t address, uint32_t dwData)
{
  int32_t dwCheck = SYSDAT_ADD_ERR; // Address error
  
  if (xSemaphoreTakeRecursive(g_System_Data_mutex, pdMS_TO_TICKS(DATA_ACCESS_TIMEOUT_MS)) == pdTRUE)
  {
    if(IS_RAM_ADDR(address))
    {
      g_ram_database[RAM_INDEX(address)] = dwData;
      dwCheck = 0;
    }
    
    xSemaphoreGiveRecursive(g_System_Data_mutex);
  }
  else
  {
    dwCheck = SYSDAT_ACCESS_ERR;
  }
  
  return dwCheck;
}

/**
  * @brief   
  * @param 
  * @param  
  * @retval 
  */
int32_t SystemData_RunTransaction(void (*p_TransactionFunc)(void *), void *p_vContext)
{
  if (p_TransactionFunc == NULL) return -1;
  
  //Take 함수를 재귀 버전으로 변경
  if (xSemaphoreTakeRecursive(g_System_Data_mutex, pdMS_TO_TICKS(DATA_ACCESS_TIMEOUT_MS)) == pdTRUE)
  {
    
    p_TransactionFunc(p_vContext);
    
    //Give 함수를 재귀 버전으로 변경
    xSemaphoreGiveRecursive(g_System_Data_mutex);
    
    return 0;
  }
  
  return -2;
}


#if 0 //ex:
/**
  * @brief   
  * @param 
  * @param  
  * @retval 
  */   
// 예시: 시퀀스 상태와 에러 상태를 한 번에 업데이트하는 트랜잭션

// 트랜잭션으로 실행할 로직을 담은 함수를 만든다.
static void ChangeStateToError_Transaction(void* pContext)
{
  SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_SQ_STA, staSQ_BASE);
  SystemData_Write(IDDD_DBA_REG_ADDRESS_RAM_ERR_STA, staERR_BLINK);
}

// 2. 필요할 때 트랜잭션 실행기에 함수를 넘겨 실행
void HandleSomeError(void)
{
  SystemData_RunTransaction(ChangeStateToError_Transaction, NULL);
}

#endif


/**
  * @brief   
  * @param 
  * @param  
  * @retval 
  */   

/**
  * @brief   
  * @param 
  * @param  
  * @retval 
  */   



/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
