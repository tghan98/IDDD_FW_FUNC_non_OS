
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
    
//Other

//Typedef
/* Extern --------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

//OS Val

//Other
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
  
  if (p_dwData == NULL) return SYSDAT_SYSTEM_ERR;
  
  // --- 뮤텍스 획득 성공 ---
  if(IS_RAM_ADDR(address))
  {
    *p_dwData = g_ram_database[RAM_INDEX(address)];
    dwCheck = 0;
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
  
  if(IS_RAM_ADDR(address))
  {
    g_ram_database[RAM_INDEX(address)] = dwData;
    dwCheck = 0;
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
  
  return 0;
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
