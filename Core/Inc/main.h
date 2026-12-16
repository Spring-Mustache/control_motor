/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void M9B1_PulseTick(void);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MOTOR_DIR_left_up_Pin GPIO_PIN_3
#define MOTOR_DIR_left_up_GPIO_Port GPIOE
#define MOTOR_DIR_right_down_Pin GPIO_PIN_4
#define MOTOR_DIR_right_down_GPIO_Port GPIOE
#define PWM_left_up_Pin GPIO_PIN_5
#define PWM_left_up_GPIO_Port GPIOE
#define PWM_right_down_Pin GPIO_PIN_6
#define PWM_right_down_GPIO_Port GPIOE
#define USER_Btn_Pin GPIO_PIN_13
#define USER_Btn_GPIO_Port GPIOC
#define USER_Btn_EXTI_IRQn EXTI15_10_IRQn
#define LIMIT_R_MAX_Pin GPIO_PIN_5
#define LIMIT_R_MAX_GPIO_Port GPIOF
#define LIMIT_R_MAX_EXTI_IRQn EXTI9_5_IRQn
#define PWM_left_down_Pin GPIO_PIN_6
#define PWM_left_down_GPIO_Port GPIOF
#define PWM_right_up_Pin GPIO_PIN_7
#define PWM_right_up_GPIO_Port GPIOF
#define LIMIT_R_MIN_Pin GPIO_PIN_8
#define LIMIT_R_MIN_GPIO_Port GPIOF
#define LIMIT_R_MIN_EXTI_IRQn EXTI9_5_IRQn
#define PWM_turn_right_Pin GPIO_PIN_9
#define PWM_turn_right_GPIO_Port GPIOF
#define MOTOR_DIR_TURN_right_Pin GPIO_PIN_10
#define MOTOR_DIR_TURN_right_GPIO_Port GPIOF
#define MCO_Pin GPIO_PIN_0
#define MCO_GPIO_Port GPIOH
#define RMII_MDC_Pin GPIO_PIN_1
#define RMII_MDC_GPIO_Port GPIOC
#define RMII_REF_CLK_Pin GPIO_PIN_1
#define RMII_REF_CLK_GPIO_Port GPIOA
#define RMII_MDIO_Pin GPIO_PIN_2
#define RMII_MDIO_GPIO_Port GPIOA
#define PS2_CS_Pin GPIO_PIN_4
#define PS2_CS_GPIO_Port GPIOA
#define RMII_CRS_DV_Pin GPIO_PIN_7
#define RMII_CRS_DV_GPIO_Port GPIOA
#define RMII_RXD0_Pin GPIO_PIN_4
#define RMII_RXD0_GPIO_Port GPIOC
#define RMII_RXD1_Pin GPIO_PIN_5
#define RMII_RXD1_GPIO_Port GPIOC
#define LD1_Pin GPIO_PIN_0
#define LD1_GPIO_Port GPIOB
#define MOTOR_DIR_right_up_Pin GPIO_PIN_12
#define MOTOR_DIR_right_up_GPIO_Port GPIOF
#define MOTOR_DIR_left_down_Pin GPIO_PIN_13
#define MOTOR_DIR_left_down_GPIO_Port GPIOF
#define encoder_A_ru_Pin GPIO_PIN_9
#define encoder_A_ru_GPIO_Port GPIOE
#define encoder_B_ru_Pin GPIO_PIN_11
#define encoder_B_ru_GPIO_Port GPIOE
#define AS5600_L_SCL_Pin GPIO_PIN_10
#define AS5600_L_SCL_GPIO_Port GPIOB
#define AS5600_L_SDA_Pin GPIO_PIN_11
#define AS5600_L_SDA_GPIO_Port GPIOB
#define RMII_TXD1_Pin GPIO_PIN_13
#define RMII_TXD1_GPIO_Port GPIOB
#define LD3_Pin GPIO_PIN_14
#define LD3_GPIO_Port GPIOB
#define PWM_turn_left_Pin GPIO_PIN_15
#define PWM_turn_left_GPIO_Port GPIOB
#define STLK_RX_Pin GPIO_PIN_8
#define STLK_RX_GPIO_Port GPIOD
#define STLK_TX_Pin GPIO_PIN_9
#define STLK_TX_GPIO_Port GPIOD
#define LIMIT_L_MIN_Pin GPIO_PIN_10
#define LIMIT_L_MIN_GPIO_Port GPIOD
#define LIMIT_L_MIN_EXTI_IRQn EXTI15_10_IRQn
#define LIMIT_L_MAX_Pin GPIO_PIN_11
#define LIMIT_L_MAX_GPIO_Port GPIOD
#define LIMIT_L_MAX_EXTI_IRQn EXTI15_10_IRQn
#define encoder_A_tl_Pin GPIO_PIN_12
#define encoder_A_tl_GPIO_Port GPIOD
#define encoder_B_tl_Pin GPIO_PIN_13
#define encoder_B_tl_GPIO_Port GPIOD
#define MOTOR_DIR_TURN_left_Pin GPIO_PIN_14
#define MOTOR_DIR_TURN_left_GPIO_Port GPIOD
#define USB_PowerSwitchOn_Pin GPIO_PIN_6
#define USB_PowerSwitchOn_GPIO_Port GPIOG
#define USB_OverCurrent_Pin GPIO_PIN_7
#define USB_OverCurrent_GPIO_Port GPIOG
#define encoder_A_lu_Pin GPIO_PIN_6
#define encoder_A_lu_GPIO_Port GPIOC
#define encoder_B_lu_Pin GPIO_PIN_7
#define encoder_B_lu_GPIO_Port GPIOC
#define USB_SOF_Pin GPIO_PIN_8
#define USB_SOF_GPIO_Port GPIOA
#define USB_VBUS_Pin GPIO_PIN_9
#define USB_VBUS_GPIO_Port GPIOA
#define USB_ID_Pin GPIO_PIN_10
#define USB_ID_GPIO_Port GPIOA
#define USB_DM_Pin GPIO_PIN_11
#define USB_DM_GPIO_Port GPIOA
#define USB_DP_Pin GPIO_PIN_12
#define USB_DP_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define encoder_A_ld_Pin GPIO_PIN_15
#define encoder_A_ld_GPIO_Port GPIOA
#define TX_manhinh_Pin GPIO_PIN_5
#define TX_manhinh_GPIO_Port GPIOD
#define RX_manhinh_Pin GPIO_PIN_6
#define RX_manhinh_GPIO_Port GPIOD
#define RMII_TX_EN_Pin GPIO_PIN_11
#define RMII_TX_EN_GPIO_Port GPIOG
#define encoder_A_tr_Pin GPIO_PIN_12
#define encoder_A_tr_GPIO_Port GPIOG
#define RMII_TXD0_Pin GPIO_PIN_13
#define RMII_TXD0_GPIO_Port GPIOG
#define encoder_B_ld_Pin GPIO_PIN_3
#define encoder_B_ld_GPIO_Port GPIOB
#define encoder_A_rd_Pin GPIO_PIN_4
#define encoder_A_rd_GPIO_Port GPIOB
#define encoder_B_rd_Pin GPIO_PIN_5
#define encoder_B_rd_GPIO_Port GPIOB
#define LD2_Pin GPIO_PIN_7
#define LD2_GPIO_Port GPIOB
#define AS5600_R_SCL_Pin GPIO_PIN_8
#define AS5600_R_SCL_GPIO_Port GPIOB
#define AS5600_R_SDA_Pin GPIO_PIN_9
#define AS5600_R_SDA_GPIO_Port GPIOB
#define encoder_B_tr_Pin GPIO_PIN_1
#define encoder_B_tr_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
