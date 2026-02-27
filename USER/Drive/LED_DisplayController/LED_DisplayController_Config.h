/**
  ******************************************************************************
  * @file    
  * @author  
  * @date    
  * @brief  
  ******************************************************************************
  * @attention
  *
  *
  *
  *
  ******************************************************************************
  */
  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __LED_DISP_CTRL_CONFIG_H
#define __LED_DISP_CTRL_CONFIG_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"



/* Exported types ------------------------------------------------------------*/
//제어할 모든 LED에 대한 고유 ID를 enum으로 정의합니다.
typedef enum
{
  LED_ID_POWER = 0,
  
  LED_ID_BAT_1,
  LED_ID_BAT_2,
  LED_ID_BAT_3,

  LED_ID_BLE,
  
  LED_ID_ERROR,

  LED_ID_CODE_CHIP,
  LED_ID_CASSETTE_IN,
  LED_ID_SAMLE_WAIT,
  LED_ID_INCUBATION,
  
  LED_ID_FLU_A_POS,
  LED_ID_FLU_A_NEG,
  
  LED_ID_FLU_B_POS,
  LED_ID_FLU_B_NEG,
  
  LED_ID_COVID_POS,
  LED_ID_COVID_NEG,
  
  LED_ID_TOTAL_COUNT
}LED_ID_t;

// LED가 가질 수 있는 상태 정의
typedef enum
{
  LED_STATE_OFF,
  LED_STATE_ON,
  LED_STATE_BLINK,
  
  LED_STATE_MAX
}LED_State_t;

//각 LED ID에 해당하는 실제 GPIO 포트와 핀 정보를 담는 구조체를 정의합니다.
typedef struct
{
  GPIO_TypeDef* port; // 예: GPIOA, GPIOB
  uint16_t      pin;  // 예: GPIO_PIN_0, GPIO_PIN_1  
}LED_DISP_GPIO_Map_t;


/* Exported constants --------------------------------------------------------*/
//LED ID와 GPIO 핀을 연결하는 '매핑 테이블'을 만듭니다. (const로 선언하여 변경 방지)
//이 테이블은 LED_ID_t enum 순서와 반드시 일치해야 합니다 
// LED_Disp_Gpio_map[] 내용을 변경 해줘야 한다. 
//static const LED_DISP_GPIO_Map_t LED_Disp_Gpio_map[];

static const LED_DISP_GPIO_Map_t LED_Disp_Gpio_map[LED_ID_TOTAL_COUNT] =
{
  [LED_ID_POWER] = {PW_G_GPIO_Port, PW_G_Pin},

  [LED_ID_BAT_1]        = {BAT_G1_GPIO_Port, BAT_G1_Pin},
  [LED_ID_BAT_2]        = {BAT_G2_GPIO_Port, BAT_G2_Pin},
  [LED_ID_BAT_3]        = {BAT_G3_GPIO_Port, BAT_G3_Pin},
  
  [LED_ID_BLE]          = {BLE_G_GPIO_Port, BLE_G_Pin},
  
  [LED_ID_ERROR]        = {Prog_R1_GPIO_Port, Prog_R1_Pin},
  
  [LED_ID_CODE_CHIP]    = {CC_CK_G_GPIO_Port, CC_CK_G_Pin},
  [LED_ID_CASSETTE_IN]  = {Prog_G1_GPIO_Port, Prog_G1_Pin},
  [LED_ID_SAMLE_WAIT]   = {Prog_G2_GPIO_Port, Prog_G2_Pin},
  [LED_ID_INCUBATION]   = {Prog_G3_GPIO_Port, Prog_G3_Pin},
  
  [LED_ID_FLU_A_POS]    = {FLU_A_R_GPIO_Port, FLU_A_R_Pin},
  [LED_ID_FLU_A_NEG]    = {FLU_A_G_GPIO_Port, FLU_A_G_Pin},
  
  [LED_ID_FLU_B_POS]    ={FLU_B_R_GPIO_Port, FLU_B_R_Pin},
  [LED_ID_FLU_B_NEG]    ={FLU_B_G_GPIO_Port, FLU_B_G_Pin},
  
  [LED_ID_COVID_POS]    = {COVID_R_GPIO_Port, COVID_R_Pin},
  [LED_ID_COVID_NEG]    = {COVID_G_GPIO_Port, COVID_G_Pin}
  
};



/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

#endif /* __LED_DISP_CTRL_CONFIG_H */

/* Includes ------------------------------------------------------------------*/
