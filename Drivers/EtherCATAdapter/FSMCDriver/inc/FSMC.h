#ifndef _FSMC_H
#define _FSMC_H
#include "stm32f2xx.h"


#define FSMC_AD0_GPIO_PIN  GPIO_Pin_14
#define FSMC_AD0_GPIO  GPIOD

#define FSMC_AD1_GPIO_PIN  GPIO_Pin_15
#define FSMC_AD1_GPIO  GPIOD

#define FSMC_AD2_GPIO_PIN  GPIO_Pin_0
#define FSMC_AD2_GPIO  GPIOD

#define FSMC_AD3_GPIO_PIN  GPIO_Pin_1
#define FSMC_AD3_GPIO  GPIOD

#define FSMC_AD4_GPIO_PIN  GPIO_Pin_7
#define FSMC_AD4_GPIO  GPIOE

#define FSMC_AD5_GPIO_PIN  GPIO_Pin_8
#define FSMC_AD5_GPIO  GPIOE

#define FSMC_AD6_GPIO_PIN  GPIO_Pin_9
#define FSMC_AD6_GPIO  GPIOE

#define FSMC_AD7_GPIO_PIN  GPIO_Pin_10
#define FSMC_AD7_GPIO  GPIOE

#define FSMC_AD8_GPIO_PIN  GPIO_Pin_11
#define FSMC_AD8_GPIO  GPIOE

#define FSMC_AD9_GPIO_PIN  GPIO_Pin_12
#define FSMC_AD9_GPIO  GPIOE

#define FSMC_AD10_GPIO_PIN  GPIO_Pin_13
#define FSMC_AD10_GPIO  GPIOE

#define FSMC_AD11_GPIO_PIN  GPIO_Pin_14
#define FSMC_AD11_GPIO  GPIOE

#define FSMC_AD12_GPIO_PIN  GPIO_Pin_15
#define FSMC_AD12_GPIO  GPIOE

#define FSMC_AD13_GPIO_PIN  GPIO_Pin_8
#define FSMC_AD13_GPIO  GPIOD

#define FSMC_AD14_GPIO_PIN  GPIO_Pin_9
#define FSMC_AD14_GPIO  GPIOD

#define FSMC_AD15_GPIO_PIN  GPIO_Pin_10
#define FSMC_AD15_GPIO  GPIOD


#define FSMC_NWE_GPIO_PIN GPIO_Pin_5
#define FSMC_NWE_GPIO  GPIOD

#define FSMC_NOE_GPIO_PIN GPIO_Pin_4
#define FSMC_NOE_GPIO  GPIOD

#define FSMC_NE_1_PIN            GPIO_Pin_7
#define FSMC_NE_1_gpio     GPIOD

#define FSMC_NADV_GPIO_PIN GPIO_Pin_7
#define FSMC_NADV_GPIO  GPIOB

#define Bank1_SRAM1_ADDR_SEC    ((uint32_t)0x60000000) 
#define LAN9252_BASE_ADDR        Bank1_SRAM1_ADDR_SEC


#define LAN9252_RESET_PROT   GPIOB
#define LAN9252_RESET_PIN    GPIO_Pin_11

void  FSMC_Init(void);
void ResetLan9252(void);
//void WriteLan9252Word(uint16_t usAddressIn,uint16_t ucWriteDataIn);
//void ReadLan9252Word(uint16_t usAddressIn,uint16_t* ucReadDataIn);

#endif
