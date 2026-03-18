#include <stdint.h>
#include <stdio.h>
#include "FSMC.h"
/*
  * @brief  Configures the FSMC and GPIOs to interface with the SRAM memory.
  *         This function must be called before any write/read operation
  *         on the SRAM.
  * @param  None 
  * @retval None
  */

/******************************************************************
*函数名称:ResetLan9252
*功能描述:
*输入参数:无
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2018/1/11                              潘勇  we033
******************************************************************/
void ResetLan9252(void)
{
	/*开启使用的GPIO时钟，考虑将此开启及管脚初始化放单独移出去实现*/
	/*Enable the GPIO Clock*/
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA|RCC_AHB1Periph_GPIOB|RCC_AHB1Periph_GPIOD|RCC_AHB1Periph_GPIOE|RCC_AHB1Periph_GPIOC,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure; 

	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Pin = LAN9252_RESET_PIN;
	GPIO_Init(LAN9252_RESET_PROT, &GPIO_InitStructure); 

	GPIO_SetBits(LAN9252_RESET_PROT,LAN9252_RESET_PIN);
	for (uint16_t i = 0 ;  i < 10000; i++);
	GPIO_ResetBits(LAN9252_RESET_PROT,LAN9252_RESET_PIN);
	for (uint16_t i = 0 ;  i < 10000; i++);
	GPIO_SetBits(LAN9252_RESET_PROT,LAN9252_RESET_PIN);

	return;
}


void FSMC_Init(void)
{
	FSMC_NORSRAMInitTypeDef  FSMC_NORSRAMInitStructure;
	FSMC_NORSRAMTimingInitTypeDef  p;
	GPIO_InitTypeDef GPIO_InitStructure; 
	/* Enable the FSMC Clock */
	RCC_AHB3PeriphClockCmd(RCC_AHB3Periph_FSMC,ENABLE);

	/*复用功能*/
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource14,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource15,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource0,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource1,GPIO_AF_FSMC);

	GPIO_PinAFConfig(GPIOD,GPIO_PinSource8,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource9,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource10,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource4,GPIO_AF_FSMC);

	GPIO_PinAFConfig(GPIOD,GPIO_PinSource5,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource7,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource7,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource8,GPIO_AF_FSMC);

	GPIO_PinAFConfig(GPIOE,GPIO_PinSource9,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource10,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource11,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource12,GPIO_AF_FSMC);

	GPIO_PinAFConfig(GPIOE,GPIO_PinSource13,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource14,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource15,GPIO_AF_FSMC);
	GPIO_PinAFConfig(GPIOB, GPIO_PinSource7,GPIO_AF_FSMC);	

	/*管脚配置*/
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;


	/*-- GPIO Configuration ------------------------------------------------------*/
	/*!< SRAM Data lines configuration */

	GPIO_InitStructure.GPIO_Pin = FSMC_AD0_GPIO_PIN |FSMC_AD1_GPIO_PIN | FSMC_AD2_GPIO_PIN | FSMC_AD3_GPIO_PIN
                                                    | FSMC_AD13_GPIO_PIN | FSMC_AD14_GPIO_PIN | FSMC_AD15_GPIO_PIN;
	GPIO_Init(GPIOD, &GPIO_InitStructure); 

	GPIO_InitStructure.GPIO_Pin = FSMC_AD4_GPIO_PIN|FSMC_AD5_GPIO_PIN|FSMC_AD6_GPIO_PIN|FSMC_AD7_GPIO_PIN|FSMC_AD8_GPIO_PIN
							 |FSMC_AD9_GPIO_PIN|FSMC_AD10_GPIO_PIN|FSMC_AD11_GPIO_PIN|FSMC_AD12_GPIO_PIN;
	GPIO_Init(GPIOE, &GPIO_InitStructure); 


	/*!< NOE and NWE configuration */  
	GPIO_InitStructure.GPIO_Pin = FSMC_NWE_GPIO_PIN |FSMC_NOE_GPIO_PIN;
	GPIO_Init(GPIOD, &GPIO_InitStructure);

	/*NADV   锁存使能(某些NOR闪存器件命名该信号为地址有效*/
	GPIO_InitStructure.GPIO_Pin = FSMC_NADV_GPIO_PIN; 
	GPIO_Init(FSMC_NADV_GPIO, &GPIO_InitStructure);

	/*!< NE1 configuration */
	GPIO_InitStructure.GPIO_Pin = FSMC_NE_1_PIN; 
	GPIO_Init(FSMC_NE_1_gpio, &GPIO_InitStructure);

	/*-- FSMC Configuration ------------------------------------------------------*/
	//LAN9252
	/*此处参数放大，保证信号质量*/
	p.FSMC_AddressSetupTime = 2;                                           //地址建立时间
	p.FSMC_AddressHoldTime = 1;                                            //地址保持时间
	p.FSMC_DataSetupTime = 4;                                               //数据保持时间
	p.FSMC_BusTurnAroundDuration = 0;                                       //设置总线转换周期，仅限于nor
	p.FSMC_CLKDivision = 0;                                                 //仅用于同步类型存储器 ，仅限于nor
	p.FSMC_DataLatency = 2;                                                 //数据保持时间
	p.FSMC_AccessMode = FSMC_AccessMode_D;

	FSMC_NORSRAMInitStructure.FSMC_Bank = FSMC_Bank1_NORSRAM1;
	FSMC_NORSRAMInitStructure.FSMC_DataAddressMux = FSMC_DataAddressMux_Enable;
	FSMC_NORSRAMInitStructure.FSMC_MemoryType = FSMC_MemoryType_NOR;
	FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;	
	FSMC_NORSRAMInitStructure.FSMC_AsynchronousWait = FSMC_AsynchronousWait_Disable;
	FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode = FSMC_BurstAccessMode_Disable;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;
	FSMC_NORSRAMInitStructure.FSMC_WrapMode = FSMC_WrapMode_Disable;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive = FSMC_WaitSignalActive_BeforeWaitState;
	FSMC_NORSRAMInitStructure.FSMC_WriteOperation = FSMC_WriteOperation_Enable;
	FSMC_NORSRAMInitStructure.FSMC_WaitSignal = FSMC_WaitSignal_Disable;
	FSMC_NORSRAMInitStructure.FSMC_ExtendedMode = FSMC_ExtendedMode_Disable;
	FSMC_NORSRAMInitStructure.FSMC_WriteBurst = FSMC_WriteBurst_Disable;
	FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &p;
	FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct = &p;

	FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure);  

	FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM1, ENABLE);  

	return;
}

#if 0
void WriteLan9252Word(uint16_t usAddressIn,uint16_t ucWriteDataIn)
{
	*((volatile uint16_t *)(LAN9252_BASE_ADDR+usAddressIn)) = ucWriteDataIn;
	return;
}

void ReadLan9252Word(uint16_t usAddressIn,uint16_t* ucReadDataIn)
{
	*ucReadDataIn = *(volatile uint16_t *)((LAN9252_BASE_ADDR+usAddressIn));
	return;

}


uint32_t FSMCReadDWord(uint16_t Address )
{
	UINT32_UNION u32Temp_u = {0};
	u32Temp_u.w[0] = *((volatile uint16_t *)(LAN9252_BASE_ADDR+ Address));
	u32Temp_u.w[1] = *((volatile uint16_t *)(LAN9252_BASE_ADDR+ Address+2));
	//*uldataOut = u32Temp_u.Val;
	return u32Temp_u.Val;
}

void FSMCWriteDWord(uint16_t Address,uint32_t u32Value )
{
	UINT32_UNION* p32Temp = (UINT32_UNION*)&u32Value;
	*((volatile uint16_t *)(LAN9252_BASE_ADDR+ Address)) = p32Temp->w[0];
	*((volatile uint16_t *)(LAN9252_BASE_ADDR+ Address+2)) = p32Temp->w[1];
	return;

}

#endif
