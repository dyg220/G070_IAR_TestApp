/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
/* Includes ------------------------------------------------------------------*/
#include "usart.h"

/* USER CODE BEGIN 0 */
#include <stdio.h>
#define uart_debug huart2

/* USER CODE END 0 */

UART_HandleTypeDef huart2;

/* USART2 init function */

void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart2, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart2, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspInit 0 */

  /* USER CODE END USART2_MspInit 0 */

  /** Initializes the peripherals clocks
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART2;
    PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* USART2 clock enable */
    __HAL_RCC_USART2_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN USART2_MspInit 1 */

  /* USER CODE END USART2_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspDeInit 0 */

  /* USER CODE END USART2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART2_CLK_DISABLE();

    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2|GPIO_PIN_3);

  /* USER CODE BEGIN USART2_MspDeInit 1 */

  /* USER CODE END USART2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
void Usart_SendString(uint8_t *str) {
  unsigned int k = 0;
  if (str == NULL)
    return; // ���ӿ�ָ���жϣ��������
  // �޸�ԭ�߼����ȷ��͵�ǰ�ַ������ж���һ���ַ���ԭ�߼���©�����һ���ַ�
  do {
    HAL_UART_Transmit(&uart_debug, (uint8_t *)(str + k), 1, 1000);
    k++;
  } while (*(str + k - 1) != '\0'); // ������ֹ�������ж��ѷ��͵��ַ��Ƿ�Ϊ'\0'
}
 
/*  ������GCC������룬ɾ��������������֧
 * @brief  �ض���fputc��֧��printf��������ڣ�GCC��
 * @param  ch: Ҫ������ַ�
 * @param  f:  �ļ�ָ�루GCC�º��ԣ�
 * @retval ������ַ�
 */
int fputc(int ch, FILE *f) {
  HAL_UART_Transmit(&uart_debug, (uint8_t *)&ch, 1, 1000);
  return (ch);
}
 
/**
 * @brief  �ض���fgetc��֧��scanf�Ӵ������루GCC��
 * @param  f: �ļ�ָ�루GCC�º��ԣ�
 * @retval ��ȡ���ַ�
 */
int fgetc(FILE *f) {
  int ch = 0;
  HAL_UART_Receive(&uart_debug, (uint8_t *)&ch, 1, 0xFFFF); // �����ȴ�����
  return (ch);
}
 
/**
 * @brief  GCC�ײ��ַ��������������printf
 * @param  ch: Ҫ������ַ�
 * @retval ������ַ�
 */
int __io_putchar(int ch) {
  // �����з�����'\n'תΪ'\r\n'������printf���д�λ
  if (ch == '\n') {
    HAL_UART_Transmit(&uart_debug, (uint8_t *)"\r", 1, 1000);
  }
  HAL_UART_Transmit(&uart_debug, (uint8_t *)&ch, 1, 1000);
  return ch;
}
 
/**
 * @brief  GCC�ײ�д����������printf/puts���������
 * @param  file: �ļ������������ڹ̶�Ϊ1��
 * @param  ptr:  Ҫ������ַ�����ָ��
 * @param  len:  Ҫ����ĳ���
 * @retval ʵ������ĳ���
 */
int _write(int file, char *ptr, int len) {
  int DataIdx;
  if (ptr == NULL || len <= 0)
    return 0; // �����쳣�ж�
  for (DataIdx = 0; DataIdx < len; DataIdx++) {
    __io_putchar(*ptr++);
  }
  return len;
}
 
/**
 * @brief  ��ѡ���ض���putchar��ֱ�ӵ���putcharҲ�������GCC��
 * @param  ch: Ҫ������ַ�
 * @retval ������ַ�
 */
int putchar(int ch) {
  return __io_putchar(ch); // ����__io_putchar�������ظ�����
}

/* USER CODE END 1 */
