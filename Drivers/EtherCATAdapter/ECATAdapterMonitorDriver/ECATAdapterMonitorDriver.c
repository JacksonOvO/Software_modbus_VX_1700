/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  ECATAdapterMonitorDriver.c
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者:   we013
*完成日期:  2013/7/23
*
*修改记录1:
*    修改日期:
*    版 本 号:
*    修 改 人:
*    修改内容:
******************************************************************/

/******************************************************************
*                             头文件                              *
******************************************************************/
#include <stdint.h> 
#include <string.h>
#include "stm32f2xx_adc.h"
#include "ECATHardWareOpt.h"
#include "ECATAdapterMonitorDriver.h"
#include "ComTypes.h"
#include "os.h"

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/

/******************************************************************
*                           数据类型                              *
******************************************************************/

/******************************************************************
*                         全局变量定义                            *
******************************************************************/
uint16_t usTemperatureCovertValue = 0;
uint8_t ucConvertState = 0;


/******************************************************************
*                          局部函数声明                            *
******************************************************************/

/******************************************************************
*                         全局函数实现                            *
******************************************************************/
/******************************************************************
*函数名称:ECATAdapterADCInit
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/7/23                                we013
******************************************************************/
void  ECATAdapterADCInit( void )
{
#if 0
    ADC_InitTypeDef      ADC_InitStructure;
    NVIC_InitTypeDef     NVIC_InitStructure;
    ADC_CommonInitTypeDef   ADC_CommonInitStructure;
#if GW_SUPPORT_OS == GW_SUPPORT_UCOSIII
    OS_ERR osErr;
#endif
    
    memset ( &ADC_InitStructure, 0, sizeof( ADC_InitTypeDef ) );
    memset ( &NVIC_InitStructure, 0, sizeof( NVIC_InitTypeDef ) );
    memset ( &ADC_CommonInitStructure, 0, sizeof( ADC_CommonInitTypeDef ) );

    /* 使能ADC1 外部时钟APB2 */
    RCC_APB2PeriphClockCmd(ADC_PERIPH_RCC, ENABLE);

    /* 初始化ADC1外围寄存器，使它们恢复默认值 */  
    ADC_DeInit();
    /*初始化化ADC 结构体 */
    ADC_StructInit(&ADC_InitStructure);

    /*初始化化ADC common  结构体 */
    ADC_CommonStructInit(&ADC_CommonInitStructure);
    ADC_CommonInitStructure.ADC_Mode =ADC_Mode_Independent; 
    ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div8;
    ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_20Cycles;
    ADC_CommonInit(&ADC_CommonInitStructure);
    
    /*配置ADC 结构体 初始化ADC1 */
    ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
    /*配置单次模式，由空闲任务开启*/
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
    ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfConversion = NUMBER_CHANNEL;
    ADC_Init(ADC1, &ADC_InitStructure); 

    /* 使能ADC1 中断*/
    NVIC_InitStructure.NVIC_IRQChannel = ADC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = ADC1_IRQ_PRIORITY_PRE;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = ADC1_IRQ_PRIORITY_SUB;
    NVIC_Init(&NVIC_InitStructure);
    /*使能转换结束标记EOC 中断*/
    ADC1->CR1 |= ADC1_EOC_INTERRUPT_ENABLE;

    /* 选择ADC1 温度转换通道和采样时间 时间为239 *1/12us,约为21.1us*/ 
    ADC_RegularChannelConfig(ADC1,ADC_Channel_16,TEMPERTURE_SENOR_RANK, ADC_SampleTime_480Cycles);

    /* 使能ADC1 外设*/    
    ADC_Cmd(ADC1, ENABLE);
    
#if GW_SUPPORT_OS == GW_SUPPORT_UCOSIII
    OSTimeDly(TIME_DLY,OS_OPT_TIME_DLY,&osErr);
#endif

    /*使能温度传感器通道*/
    ADC_TempSensorVrefintCmd(ENABLE);
    /* 启动ADC1 温度采样*/ 
    ADC_SoftwareStartConv(ADC1);
#endif   
}
/******************************************************************
*                         局部函数实现                            *
******************************************************************/
/******************************************************************
*函数名称:ADC12_StandardIRQHandler
*功能描述:ADC1和ADC2中断回调函数
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/7/23                                we013
******************************************************************/
void ADC12_StandardIRQHandler( void )
{  
#if 0
    if ( SET == ADC_GetITStatus( ADC1, ADC_IT_EOC ) )
    {
        //ADC_ClearITPendingBit( ADC1, ADC_IT_EOC );
        ADC1->SR = ADC_ClEARIT_EOC;    /*EOC清除*/        
        usTemperatureCovertValue = ADC1->DR;    /*转换获取温度信息*/
        ucConvertState=CONVERTEND;
    }
    return;
#endif
}


/******************************************************************
*函数名称:Adapter_Temperature_DiagnoseAndwarn
*功能描述:计算实时芯片温度
*输入参数:ucTemperature  温度
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/7/25                              zhangdingyue we020
******************************************************************/
void Adapter_Temperature_DiagnoseAndwarn( uint8_t * ucTemperature)
{
}
/******************************************************************
*函数名称:Adapter_DiagnoseStart
*功能描述:诊断
*输入参数:ucTemperature温度
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/7/25                              zhangdingyue we020
******************************************************************/

void Adapter_DiagnoseStart(void)
{
}

/******************************************************************
*函数名称:AdapterSysLEDGPIOInit
*功能描述:系统信号灯亮灭
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/8/7                              zhangdingyue we020
******************************************************************/
void AdapterSysLEDGPIOInit(void)
{
    GPIO_InitTypeDef tGPIO_Adapter_SysLed;
    GPIO_TypeDef *pGPIO = SYSTEM_LED_ADDR;
    
    memset (&tGPIO_Adapter_SysLed, 0, sizeof (GPIO_InitTypeDef));

    /*使能GPIO外部时钟*/
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE|RCC_AHB1Periph_GPIOC, ENABLE);

    /*配置GPIO，初始化GPIO*/
    tGPIO_Adapter_SysLed.GPIO_Pin  = GPIO_Pin_4;
    tGPIO_Adapter_SysLed.GPIO_Mode = GPIO_Mode_OUT;
    tGPIO_Adapter_SysLed.GPIO_Speed = GPIO_Speed_2MHz;
    tGPIO_Adapter_SysLed.GPIO_OType = GPIO_OType_PP;
    tGPIO_Adapter_SysLed.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOE,&tGPIO_Adapter_SysLed);
    /*置灯灭*/
    pGPIO->BSRRL = GPIO_Pin_4;

    /*底部总线Err灯*/
    tGPIO_Adapter_SysLed.GPIO_Pin  = GPIO_Pin_0;
    GPIO_Init(ERR_LED_ADDR,&tGPIO_Adapter_SysLed);
    
    /*eRR置灯灭*/
    ERR_LED_ADDR->BSRRL = ERR_LED_VALUE;

#if 1  //网口LINK灯
	tGPIO_Adapter_SysLed.GPIO_Pin  = PORTA_LED_VALUE|PORTB_LED_VALUE;
	GPIO_Init(PORTA_LED_ADDR,&tGPIO_Adapter_SysLed);

	/*置无效*/
    PORTA_LED_ADDR->BSRRH = PORTA_LED_VALUE;
    PORTB_LED_ADDR->BSRRH = PORTB_LED_VALUE;

#endif
	return;

}

