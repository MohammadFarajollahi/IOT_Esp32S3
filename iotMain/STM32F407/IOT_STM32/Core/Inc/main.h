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
#include "stm32f4xx_hal.h"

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

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DE_HMI_Pin GPIO_PIN_1
#define DE_HMI_GPIO_Port GPIOA
#define MC60_Start_Pin GPIO_PIN_15
#define MC60_Start_GPIO_Port GPIOE
#define Sensor1_Pin GPIO_PIN_8
#define Sensor1_GPIO_Port GPIOD
#define Sensor2_Pin GPIO_PIN_9
#define Sensor2_GPIO_Port GPIOD
#define Rele1_Pin GPIO_PIN_10
#define Rele1_GPIO_Port GPIOD
#define Rele2_Pin GPIO_PIN_11
#define Rele2_GPIO_Port GPIOD
#define Rele3_Pin GPIO_PIN_12
#define Rele3_GPIO_Port GPIOD
#define Rele4_Pin GPIO_PIN_13
#define Rele4_GPIO_Port GPIOD
#define Rele5_Pin GPIO_PIN_14
#define Rele5_GPIO_Port GPIOD
#define Rele6_Pin GPIO_PIN_15
#define Rele6_GPIO_Port GPIOD
#define Rele7_Pin GPIO_PIN_6
#define Rele7_GPIO_Port GPIOC
#define Rele8_Pin GPIO_PIN_7
#define Rele8_GPIO_Port GPIOC
#define Rele9_Pin GPIO_PIN_8
#define Rele9_GPIO_Port GPIOC
#define Rele10_Pin GPIO_PIN_9
#define Rele10_GPIO_Port GPIOC
#define Rele11_Pin GPIO_PIN_8
#define Rele11_GPIO_Port GPIOA
#define Rele12_Pin GPIO_PIN_11
#define Rele12_GPIO_Port GPIOA
#define Rele13_Pin GPIO_PIN_12
#define Rele13_GPIO_Port GPIOA
#define Rele14_Pin GPIO_PIN_15
#define Rele14_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
