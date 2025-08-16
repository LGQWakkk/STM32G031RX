/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32g0xx_hal.h"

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define GPIO2_Pin GPIO_PIN_14
#define GPIO2_GPIO_Port GPIOC
#define GPIO3_Pin GPIO_PIN_15
#define GPIO3_GPIO_Port GPIOC
#define PWM1_Pin GPIO_PIN_0
#define PWM1_GPIO_Port GPIOA
#define G01_SCK_Pin GPIO_PIN_1
#define G01_SCK_GPIO_Port GPIOA
#define UART2_TX_Pin GPIO_PIN_2
#define UART2_TX_GPIO_Port GPIOA
#define PWM4_Pin GPIO_PIN_3
#define PWM4_GPIO_Port GPIOA
#define G01_CS_Pin GPIO_PIN_4
#define G01_CS_GPIO_Port GPIOA
#define ADC1_Pin GPIO_PIN_5
#define ADC1_GPIO_Port GPIOA
#define ADC2_Pin GPIO_PIN_6
#define ADC2_GPIO_Port GPIOA
#define G01_CE_Pin GPIO_PIN_7
#define G01_CE_GPIO_Port GPIOA
#define PWM7_Pin GPIO_PIN_0
#define PWM7_GPIO_Port GPIOB
#define PWM8_Pin GPIO_PIN_1
#define PWM8_GPIO_Port GPIOB
#define G01_IRQ_Pin GPIO_PIN_8
#define G01_IRQ_GPIO_Port GPIOA
#define PWM3_Pin GPIO_PIN_6
#define PWM3_GPIO_Port GPIOC
#define G01_MISO_Pin GPIO_PIN_11
#define G01_MISO_GPIO_Port GPIOA
#define G01_MOSI_Pin GPIO_PIN_12
#define G01_MOSI_GPIO_Port GPIOA
#define UART2_RX_Pin GPIO_PIN_15
#define UART2_RX_GPIO_Port GPIOA
#define PWM2_Pin GPIO_PIN_3
#define PWM2_GPIO_Port GPIOB
#define PWM5_Pin GPIO_PIN_4
#define PWM5_GPIO_Port GPIOB
#define PWM6_Pin GPIO_PIN_5
#define PWM6_GPIO_Port GPIOB
#define UART1_TX_Pin GPIO_PIN_6
#define UART1_TX_GPIO_Port GPIOB
#define UART1_RX_Pin GPIO_PIN_7
#define UART1_RX_GPIO_Port GPIOB
#define GPIO1_Pin GPIO_PIN_8
#define GPIO1_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
