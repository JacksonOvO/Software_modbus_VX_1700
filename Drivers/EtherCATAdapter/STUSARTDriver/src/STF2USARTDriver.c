/******************************************************************
*版权所有 (C)2013, 南京埃润技术技术有限公司
*
*文件名称:  STF2USARTDriver.c
*文件标识:
*内容摘要:STF2串口驱动
*其它说明:
*当前版本:
*作    者: 杨文凡 we014
*完成日期:  2013/7/15
*
*修改记录1:
*    修改日期:
*    版 本 号:V1.0
*    修 改 人:杨文凡
*    修改内容:
******************************************************************/

/******************************************************************
*                             头文件                              *
******************************************************************/
#include "STF2USARTDriver.h"
#include "STF2USARTDriveropt.h"
#include "GwOptions.h"
/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
#define RESERVED_MASK           (uint32_t)0x0F7D0F7D

/******************************************************************
*                           数据类型                              *
******************************************************************/
NVIC_InitTypeDef NVIC_InitStructure;

/******************************************************************
*                         全局变量定义                            *
******************************************************************/
UartPortState_t Uartport[USART_MAX_PORT_NUM];                    /*串口状态*/

STUSARTInit_t pfnIntCbDat;

#if STM32F2_USART1_DMA_ENABLE
/*定义USART2DMA发送缓存*/
uint8_t gucUSART2DMATx[DMA_SEND_BUFSIZE] = {0};
uint16_t gusUSART2DMATx[DMA_SEND_BUFSIZE] = {0};
/*定义USART2DMA接收缓存*/
uint8_t gucUSART2DMARx[DMA_RECEIVE_BUFSIZE] = {0};
#endif

/******************************************************************
*                          局部函数声明                            *
******************************************************************/
static UartDriverError_e STF2USARTDriverSemCreate( Port_e ePortNum );
UartDriverError_e STF2USARTDriverSerialWaitEvent( Port_e ePortNum, uint16_t usTimeOut );
static void STM32F2USART2DriverInstallIntCallBack( Port_e ePortNum, USARTDriverISRCB DriverISRCB );

/******************************************************************
*                         全局函数实现                            *
******************************************************************/
/******************************************************************
*函数名称:USARTRxDriverCB
*功能描述:回调函数，抛出信号量
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
void USARTRxDriverDMAReceiveCallBack( Port_e ePortNum )
{
#if _USART_DRIVER_OS_SUPPORT_ == USART_DRIVER_OS_SUPPORT_UCOSIII

    osStatus_t os_status = osSemaphoreRelease( Uartport[ePortNum].semSTF2USARTDriverRx );

    if( os_status != osOK )
    {
        return ;
    }
#endif

    return;
}
#if 0
/******************************************************************
*函数名称:USARTDriverInitConfig
*功能描述:串口驱动初始化配置
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
UartDriverError_e USARTDriverInitConfig( Port_e ePortNum, STUSARTInit_t *USARTInitStruct )
{
    /*判断USART_InitStruct是否错误*/
    if ( NULL == USARTInitStruct )
    {
        return E_UART_PARA_ERROR;
    }

    USART_InitTypeDef USART_InitStruct;
    DMA_InitTypeDef DMA_RXInitStruct;
    DMA_InitTypeDef DMA_TXInitStruct;
    GPIO_InitTypeDef GPIO_TXInitStruct;
    GPIO_InitTypeDef GPIO_RXInitStruct;
    GPIO_InitTypeDef GPIO_ContrlInitStruct;

    switch( ePortNum )
    {
    case E_UCPORT_TWO:
    {
#if STM32F2_USART2_DMA_ENABLE
        /*使能GPIOA、 USART2、 DMA1的时钟*/
        RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_GPIOA, ENABLE );
        RCC_APB1PeriphClockCmd( RCC_APB1Periph_USART2, ENABLE );
        RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_DMA1, ENABLE );
        /*配置串口GPIO管脚复用*/
        GPIO_PinAFConfig( USART_TX_GPIO, USART_TX_GPIO_PIN_SOURCE, GPIO_AF_USART2 );
        GPIO_PinAFConfig( USART_RX_GPIO, USART_RX_GPIO_PIN_SOURCE, GPIO_AF_USART2 );

        /*GPIO结构体配置*/
        GPIO_TXInitStruct.GPIO_Pin = USART_TX_GPIO_PIN_SOURCE;
        GPIO_TXInitStruct.GPIO_Mode = GPIO_Mode_AF;
        GPIO_TXInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_TXInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_TXInitStruct.GPIO_PuPd = GPIO_PuPd_UP;

        /*GPIO结构体接收配置*/
        GPIO_RXInitStruct.GPIO_Pin = USART_RX_GPIO_PIN_SOURCE;
        GPIO_RXInitStruct.GPIO_Mode = GPIO_Mode_AF;
        GPIO_RXInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_RXInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_RXInitStruct.GPIO_PuPd = GPIO_PuPd_UP;

        /*485控制管脚结构体配置*/
        GPIO_ContrlInitStruct.GPIO_Pin = USART_CONTRL_GPIO_PIN_SOURCE;
        GPIO_ContrlInitStruct.GPIO_Mode = GPIO_Mode_OUT;
        GPIO_ContrlInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_ContrlInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_ContrlInitStruct.GPIO_PuPd = GPIO_PuPd_DOWN;

        /*DMA接收结构体配置*/
        DMA_RXInitStruct.DMA_Channel = DMA_Channel_4;
        DMA_RXInitStruct.DMA_PeripheralBaseAddr = USART2_RDR_ADDRESS;
        DMA_RXInitStruct.DMA_Memory0BaseAddr = ( uint32_t )gucUSART2DMARx;
        DMA_RXInitStruct.DMA_DIR = DMA_DIR_PeripheralToMemory;
        DMA_RXInitStruct.DMA_BufferSize = DMA_RECEIVE_BUFSIZE;
        DMA_RXInitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
        DMA_RXInitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;
        DMA_RXInitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
        DMA_RXInitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
        DMA_RXInitStruct.DMA_Mode = DMA_Mode_Normal;
        DMA_RXInitStruct.DMA_Priority = DMA_Priority_Low;
        DMA_RXInitStruct.DMA_FIFOMode = DMA_FIFOMode_Disable;
        DMA_RXInitStruct.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull;
        DMA_RXInitStruct.DMA_MemoryBurst = DMA_MemoryBurst_Single;
        DMA_RXInitStruct.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

        /*DMA发送结构体配置*/
        DMA_TXInitStruct.DMA_Channel = DMA_Channel_4;
        DMA_TXInitStruct.DMA_PeripheralBaseAddr = USART2_TDR_ADDRESS;
        DMA_TXInitStruct.DMA_Memory0BaseAddr = ( uint32_t )gucUSART2DMATx;
        DMA_TXInitStruct.DMA_DIR = DMA_DIR_MemoryToPeripheral;
        DMA_TXInitStruct.DMA_BufferSize = DMA_SEND_BUFSIZE;
        DMA_TXInitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
        DMA_TXInitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;
        DMA_TXInitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
        DMA_TXInitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
        DMA_TXInitStruct.DMA_Mode = DMA_Mode_Normal;
        DMA_TXInitStruct.DMA_Priority = DMA_Priority_Low;
        DMA_TXInitStruct.DMA_FIFOMode = DMA_FIFOMode_Disable;
        DMA_TXInitStruct.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull;
        DMA_TXInitStruct.DMA_MemoryBurst = DMA_MemoryBurst_Single;
        DMA_TXInitStruct.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

        /*DMA发送中断 */
        NVIC_InitStructure.NVIC_IRQChannel = DMA1_Stream6_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA_TX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA_TX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init( &NVIC_InitStructure );
        /*DMA接收中断 */
        NVIC_InitStructure.NVIC_IRQChannel = DMA1_Stream5_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA_RX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA_RX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init( &NVIC_InitStructure );

        /*USART中断 */
        NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = USART2_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = USART2_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init( &NVIC_InitStructure );
        /*串口结构体配置*/
        USART_InitStruct.USART_BaudRate = USARTInitStruct->usUSARTBaudRate;
        USART_InitStruct.USART_WordLength = USARTInitStruct->usDataBit;
        USART_InitStruct.USART_StopBits = USARTInitStruct->usStopBit;;
        USART_InitStruct.USART_Parity = USARTInitStruct->usParity;
        USART_InitStruct.USART_Mode = USARTInitStruct->usUSARTMode;
        USART_InitStruct.USART_HardwareFlowControl = USARTInitStruct->USART_HardwareFlowControl;

        /*注册串口驱动回调函数*/
        STM32F2USART2DriverInstallIntCallBack( ePortNum, USARTInitStruct->USARTDriverISRCBFn );
#endif
        break;
    }
    default:
    {
        return E_UART_PARA_ERROR;
    }
    }
    return E_UART_DRIVER_OK;
}
#endif
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
UartDriverError_e USARTDriverInit( Port_e ePortNum, STUSARTInit_t *USARTInitStruct )
{
    USART_InitTypeDef USART_InitStruct;
    DMA_InitTypeDef DMA_RXInitStruct;
    DMA_InitTypeDef DMA_TXInitStruct;
    GPIO_InitTypeDef GPIO_TXInitStruct;
    GPIO_InitTypeDef GPIO_RXInitStruct;
    GPIO_InitTypeDef GPIO_ContrlInitStruct;

    /*目前串口驱动只考虑使用串口2，
       待硬件接口文档确定后，添加其余使用的串口*/
    USART_TypeDef *USARTx = NULL;
    UartDriverError_e status = E_BUTT;
    ePortNum = E_UCPORT_SIX;

    /*判断USART_InitStruct是否错误*/
    if ( NULL == USARTInitStruct )
    {
        return E_UART_PARA_ERROR;
    }

    /*判断端口号是否合法*/
    if ( E_UCPORT_SIX == ePortNum )
    {
        USARTx = USART6;
    }
    else
    {
        return E_UART_PARA_ERROR;
    }

    switch( ePortNum )
    {
    case E_UCPORT_ONE:
    {
#if STM32F2_USART1_DMA_ENABLE
        /*使能GPIOA、 USART2、 DMA1的时钟*/
        RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_GPIOA, ENABLE );
        RCC_APB2PeriphClockCmd( RCC_APB2Periph_USART1, ENABLE );
        RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_DMA2, ENABLE );


        /*GPIO结构体配置*/
        GPIO_TXInitStruct.GPIO_Pin = USART_TX_GPIO_PIN;
        GPIO_TXInitStruct.GPIO_Mode = GPIO_Mode_AF;
        GPIO_TXInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_TXInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_TXInitStruct.GPIO_PuPd = GPIO_PuPd_UP;

        /*GPIO结构体接收配置*/
        GPIO_RXInitStruct.GPIO_Pin = USART_RX_GPIO_PIN;
        GPIO_RXInitStruct.GPIO_Mode = GPIO_Mode_AF;
        GPIO_RXInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_RXInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_RXInitStruct.GPIO_PuPd = GPIO_PuPd_UP;

        /*485控制管脚结构体配置*/
        GPIO_ContrlInitStruct.GPIO_Pin = USART_CONTRL_GPIO_PIN;
        GPIO_ContrlInitStruct.GPIO_Mode = GPIO_Mode_OUT;
        GPIO_ContrlInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_ContrlInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_ContrlInitStruct.GPIO_PuPd = GPIO_PuPd_DOWN;

        /*DMA接收结构体配置*/
        DMA_RXInitStruct.DMA_Channel = DMA_Channel_4;
        DMA_RXInitStruct.DMA_PeripheralBaseAddr = USART1_RDR_ADDRESS;
        DMA_RXInitStruct.DMA_Memory0BaseAddr = ( uint32_t )gucUSART2DMARx;
        DMA_RXInitStruct.DMA_DIR = DMA_DIR_PeripheralToMemory;
        DMA_RXInitStruct.DMA_BufferSize = DMA_RECEIVE_BUFSIZE;
        DMA_RXInitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
        DMA_RXInitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;
        DMA_RXInitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
        DMA_RXInitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
        DMA_RXInitStruct.DMA_Mode = DMA_Mode_Normal;
        DMA_RXInitStruct.DMA_Priority = DMA_Priority_Low;
        DMA_RXInitStruct.DMA_FIFOMode = DMA_FIFOMode_Disable;
        DMA_RXInitStruct.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull;
        DMA_RXInitStruct.DMA_MemoryBurst = DMA_MemoryBurst_Single;
        DMA_RXInitStruct.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

        /*DMA发送结构体配置*/
        DMA_TXInitStruct.DMA_Channel = DMA_Channel_4;
        DMA_TXInitStruct.DMA_PeripheralBaseAddr = USART1_TDR_ADDRESS;
        DMA_TXInitStruct.DMA_Memory0BaseAddr = ( uint32_t )gucUSART2DMATx;
        DMA_TXInitStruct.DMA_DIR = DMA_DIR_MemoryToPeripheral;
        DMA_TXInitStruct.DMA_BufferSize = DMA_SEND_BUFSIZE;
        DMA_TXInitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
        DMA_TXInitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;
        DMA_TXInitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
        DMA_TXInitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
        DMA_TXInitStruct.DMA_Mode = DMA_Mode_Normal;
        DMA_TXInitStruct.DMA_Priority = DMA_Priority_Low;
        DMA_TXInitStruct.DMA_FIFOMode = DMA_FIFOMode_Disable;
        DMA_TXInitStruct.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull;
        DMA_TXInitStruct.DMA_MemoryBurst = DMA_MemoryBurst_Single;
        DMA_TXInitStruct.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

        /*DMA发送中断 */
        NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream7_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA_TX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA_TX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        //NVIC_Init(&NVIC_InitStructure);
        /*DMA接收中断 */
        NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream5_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA_RX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA_RX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init( &NVIC_InitStructure );

        /*USART中断 */
        NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = USART1_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = USART1_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init( &NVIC_InitStructure );
        /*串口结构体配置*/
        USART_InitStruct.USART_BaudRate = USARTInitStruct->usUSARTBaudRate;
        USART_InitStruct.USART_WordLength = USARTInitStruct->usDataBit;
        USART_InitStruct.USART_StopBits = USARTInitStruct->usStopBit;;
        USART_InitStruct.USART_Parity = USARTInitStruct->usParity;
        USART_InitStruct.USART_Mode = USARTInitStruct->usUSARTMode;
        USART_InitStruct.USART_HardwareFlowControl = USARTInitStruct->USART_HardwareFlowControl;

        /*注册串口驱动回调函数*/
        STM32F2USART2DriverInstallIntCallBack( ePortNum, USARTInitStruct->USARTDriverISRCBFn );

        /*GPIO管脚和485控制管脚初始化*/
        GPIO_Init( GPIOA, &GPIO_ContrlInitStruct );
        GPIO_ResetBits( GPIOA, USART_CONTRL_GPIO_PIN );
        GPIO_Init( USART_TX_GPIO, &GPIO_TXInitStruct );
        GPIO_Init( USART_RX_GPIO, &GPIO_RXInitStruct );
        /*配置串口GPIO管脚复用*/
        GPIO_PinAFConfig( USART_TX_GPIO, USART_TX_GPIO_PIN_SOURCE, GPIO_AF_USART1 );
        GPIO_PinAFConfig( USART_RX_GPIO, USART_RX_GPIO_PIN_SOURCE, GPIO_AF_USART1 );
        /*初始化DMA发送STREAM*/
        DMA_DeInit( USART1_DMA_TX_STREAM );
        DMA_Init( USART1_DMA_TX_STREAM, &DMA_TXInitStruct );

        /*初始化DMA接收STREAM*/
        DMA_DeInit( USART1_DMA_RX_STREAM );
        DMA_Init( USART1_DMA_RX_STREAM, &DMA_RXInitStruct );
        /*需要打开过采样，否则波特率最高只有1.85M*/
        USART_OverSampling8Cmd( USARTx, ENABLE );
        /*初始化USART*/
        USART_Init( USARTx, &USART_InitStruct );

        /*使能串口DMA发送和接收*/
        USART_DMACmd( USARTx, USART_DMAReq_Tx, ENABLE );
        USART_DMACmd( USARTx, USART_DMAReq_Rx, ENABLE );

        /*使能DMA发送和接收中断*/
        DMA_ITConfig( USART1_DMA_RX_STREAM, DMA_IT_TC | DMA_IT_TE, ENABLE );
        //DMA_ITConfig(USART1_DMA_TX_STREAM, DMA_IT_TC | DMA_IT_TE, ENABLE);

#if _USART_DRIVER_OS_SUPPORT_ == USART_DRIVER_OS_SUPPORT_UCOSIII
        /*创建信号量*/
        status = STF2USARTDriverSemCreate( ePortNum );
        if ( E_UART_DRIVER_OK != status )
        {
            return status;
        }
#endif
#endif
        break;
    }

    case E_UCPORT_SIX:
    {
        /*使能GPIOC、 USART6、 DMA2的时钟*/
        RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_GPIOC, ENABLE );
        RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_GPIOA, ENABLE );
        RCC_APB2PeriphClockCmd( RCC_APB2Periph_USART6, ENABLE );
        RCC_AHB1PeriphClockCmd( RCC_AHB1Periph_DMA2, ENABLE );

        /*GPIO结构体配置*/
        GPIO_TXInitStruct.GPIO_Pin = USART_TX_GPIO_PIN;
        GPIO_TXInitStruct.GPIO_Mode = GPIO_Mode_AF;
        GPIO_TXInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_TXInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_TXInitStruct.GPIO_PuPd = GPIO_PuPd_UP;

        /*GPIO结构体接收配置*/
        GPIO_RXInitStruct.GPIO_Pin = USART_RX_GPIO_PIN;
        GPIO_RXInitStruct.GPIO_Mode = GPIO_Mode_AF;
        GPIO_RXInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_RXInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_RXInitStruct.GPIO_PuPd = GPIO_PuPd_UP;

        /*485控制管脚结构体配置*/
        GPIO_ContrlInitStruct.GPIO_Pin = USART_CONTRL_GPIO_PIN;
        GPIO_ContrlInitStruct.GPIO_Mode = GPIO_Mode_OUT;
        GPIO_ContrlInitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_ContrlInitStruct.GPIO_OType = GPIO_OType_PP;
        GPIO_ContrlInitStruct.GPIO_PuPd = GPIO_PuPd_DOWN;

        /*DMA接收结构体配置*/
        DMA_RXInitStruct.DMA_Channel = DMA_Channel_5;
        DMA_RXInitStruct.DMA_PeripheralBaseAddr = USART6_RDR_ADDRESS;
        DMA_RXInitStruct.DMA_Memory0BaseAddr = ( uint32_t )gucUSART2DMARx;
        DMA_RXInitStruct.DMA_DIR = DMA_DIR_PeripheralToMemory;
        DMA_RXInitStruct.DMA_BufferSize = DMA_RECEIVE_BUFSIZE;
        DMA_RXInitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
        DMA_RXInitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;
        DMA_RXInitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
        DMA_RXInitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
        DMA_RXInitStruct.DMA_Mode = DMA_Mode_Normal;
        DMA_RXInitStruct.DMA_Priority = DMA_Priority_Low;
        DMA_RXInitStruct.DMA_FIFOMode = DMA_FIFOMode_Disable;
        DMA_RXInitStruct.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull;
        DMA_RXInitStruct.DMA_MemoryBurst = DMA_MemoryBurst_Single;
        DMA_RXInitStruct.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

        /*DMA发送结构体配置*/
        DMA_TXInitStruct.DMA_Channel = DMA_Channel_5;
        DMA_TXInitStruct.DMA_PeripheralBaseAddr = USART6_TDR_ADDRESS;
        DMA_TXInitStruct.DMA_Memory0BaseAddr = ( uint32_t )gucUSART2DMATx;
        DMA_TXInitStruct.DMA_DIR = DMA_DIR_MemoryToPeripheral;
        DMA_TXInitStruct.DMA_BufferSize = DMA_SEND_BUFSIZE;
        DMA_TXInitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
        DMA_TXInitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable;
        DMA_TXInitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
        DMA_TXInitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
        DMA_TXInitStruct.DMA_Mode = DMA_Mode_Normal;
        DMA_TXInitStruct.DMA_Priority = DMA_Priority_Low;
        DMA_TXInitStruct.DMA_FIFOMode = DMA_FIFOMode_Disable;
        DMA_TXInitStruct.DMA_FIFOThreshold = DMA_FIFOThreshold_1QuarterFull;
        DMA_TXInitStruct.DMA_MemoryBurst = DMA_MemoryBurst_Single;
        DMA_TXInitStruct.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

        /*DMA发送中断 */
        NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream6_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA_TX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA_TX_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        //NVIC_Init(&NVIC_InitStructure);
        /*DMA接收中断 */
//        NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream1_IRQn;
//        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA_RX_IRQ_PRI;
//        NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA_RX_IRQ_PRI;
//        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//        NVIC_Init( &NVIC_InitStructure );

        NVIC_SetPriorityGrouping( NVIC_PriorityGroup_4 );
        NVIC_SetPriority( DMA2_Stream1_IRQn, NVIC_EncodePriority( NVIC_GetPriorityGrouping(), DMA_RX_IRQ_PRI, 0 ) ); // 配置PendSV中断优先级
        NVIC_EnableIRQ( DMA2_Stream1_IRQn );

        /*USART中断 */
        NVIC_InitStructure.NVIC_IRQChannel = USART6_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = USART1_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = USART1_IRQ_PRI;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        //NVIC_Init(&NVIC_InitStructure);
        /*串口结构体配置*/
        USART_InitStruct.USART_BaudRate = USARTInitStruct->usUSARTBaudRate;
        USART_InitStruct.USART_WordLength = USARTInitStruct->usDataBit;
        USART_InitStruct.USART_StopBits = USARTInitStruct->usStopBit;;
        USART_InitStruct.USART_Parity = USARTInitStruct->usParity;
        USART_InitStruct.USART_Mode = USARTInitStruct->usUSARTMode;
        USART_InitStruct.USART_HardwareFlowControl = USARTInitStruct->USART_HardwareFlowControl;

        /*注册串口驱动回调函数*/
        STM32F2USART2DriverInstallIntCallBack( ePortNum, USARTInitStruct->USARTDriverISRCBFn );

        /*GPIO管脚和485控制管脚初始化*/
        GPIO_Init( GPIOA, &GPIO_ContrlInitStruct );
        GPIO_ResetBits( GPIOA, USART_CONTRL_GPIO_PIN );
        GPIO_Init( USART_TX_GPIO, &GPIO_TXInitStruct );
        GPIO_Init( USART_RX_GPIO, &GPIO_RXInitStruct );
        /*配置串口GPIO管脚复用*/
        GPIO_PinAFConfig( USART_TX_GPIO, USART_TX_GPIO_PIN_SOURCE, GPIO_AF_USART6 );
        GPIO_PinAFConfig( USART_RX_GPIO, USART_RX_GPIO_PIN_SOURCE, GPIO_AF_USART6 );
        /*初始化DMA发送STREAM*/
        DMA_DeInit( USART6_DMA_TX_STREAM );
        DMA_Init( USART6_DMA_TX_STREAM, &DMA_TXInitStruct );

        /*初始化DMA接收STREAM*/
        DMA_DeInit( USART6_DMA_RX_STREAM );
        DMA_Init( USART6_DMA_RX_STREAM, &DMA_RXInitStruct );
        /*需要打开过采样，否则波特率最高只有1.85M*/
        USART_OverSampling8Cmd( USARTx, ENABLE );
        /*初始化USART*/
        USART_Init( USARTx, &USART_InitStruct );

        /*使能串口DMA发送和接收*/
        USART_DMACmd( USARTx, USART_DMAReq_Tx, ENABLE );
        USART_DMACmd( USARTx, USART_DMAReq_Rx, ENABLE );

        /*使能DMA发送和接收中断*/
        DMA_ITConfig( USART6_DMA_RX_STREAM, DMA_IT_TC | DMA_IT_TE, ENABLE );
        //DMA_ITConfig(USART6_DMA_TX_STREAM, DMA_IT_TC | DMA_IT_TE, ENABLE);

#if _USART_DRIVER_OS_SUPPORT_ == USART_DRIVER_OS_SUPPORT_UCOSIII
        /*创建信号量*/
        status = STF2USARTDriverSemCreate( ePortNum );
        if ( E_UART_DRIVER_OK != status )
        {
            return status;
        }
#endif
        break;
    }
    default:
    {
        return E_UART_PARA_ERROR;
    }
    }

    /*主站9位模式接收*/
    USART_SetAddress( USARTx, MASTER_ADDRESS_NINE_MODE );
    USART_ReceiverWakeUpCmd( USARTx, ENABLE );
    USART_WakeUpConfig( USARTx, USART_WakeUp_AddressMark );
    /*禁能串口*/
    USART_Cmd( USARTx, DISABLE );

    return E_UART_DRIVER_OK;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
UartDriverError_e USARTDriverSend( Port_e ePortNum, uint8_t *pucBufferSend, uint16_t usSendLength )
{
    uint32_t tmpreg = 0;

    /*判断发送缓存区地址为空*/
    if ( NULL == pucBufferSend )
    {
        return E_UART_BUFFER_SEND_NULL;
    }

    /*判断长度是否为0*/
    if ( 0 == usSendLength )
    {
        return E_UART_LENGTH_SEND_NULL;
    }

    ePortNum = E_UCPORT_SIX;
    switch( ePortNum )
    {
    case E_UCPORT_ONE:
    {
#if STM32F2_USART1_DMA_ENABLE
        /*禁能DMA*/
        DMA_Cmd( USART1_DMA_TX_STREAM, DISABLE );

        /*设置DMA发送大小*/
        DMA_SetCurrDataCounter( USART1_DMA_TX_STREAM, ( usSendLength & 0xFFFF ) );

        /*重新指定发送buffer*/
        USART1_DMA_TX_STREAM->M0AR = ( uint32_t )gusUSART2DMATx;

        /*将数据拷贝到DMA发送缓存*/
        memcpy( gucUSART2DMATx, pucBufferSend, usSendLength );

        /*9位模式下发送数据为2字节发送*/
        gusUSART2DMATx[0] = gucUSART2DMATx[0] | 0X100;
        for ( uint8_t i = 1; i < usSendLength; i++ )
        {
            gusUSART2DMATx[i] = gucUSART2DMATx[i];
        }
#endif

        /*关闭所有中断*/
        asm ( "CPSID   I" );
        /*拉高485控制引脚*/
        GPIOA->BSRRL = USART_CONTRL_GPIO_PIN;

        /*使能DMA*/
        USART1_DMA_TX_STREAM->CR |= ( uint32_t )DMA_SxCR_EN;
        USART1->CR1 |= USART_CR1_UE;

        /*dma tx*/
        do
        {
            tmpreg = DMA2->HISR;

            /* Mask the reserved bits */
            tmpreg &= ( uint32_t )RESERVED_MASK;

        }
        while ( ( tmpreg & DMA_FLAG_TCIF6 ) == ( uint32_t )RESET );

        /*清除串口发送完成中断标志*/
        USART1->SR = ( uint16_t )~USART_FLAG_TC;

        /*清除DMA发送中断标志*/
        DMA2->HIFCR = ( uint32_t )( ( DMA_FLAG_TCIF6 | DMA_FLAG_HTIF6 | DMA_FLAG_FEIF6 ) & RESERVED_MASK  );

        while ( ( USART1->SR & USART_FLAG_TC ) == ( uint16_t )RESET )
        {
        }

        USART1->SR = ( uint16_t )~USART_FLAG_TC;
        /*拉低485控制引脚*/
        GPIOA->BSRRH = USART_CONTRL_GPIO_PIN;
        /*打开所有中断*/
        asm ( "CPSIE   I" );
        break;
    }
    case E_UCPORT_SIX:
    {
#if STM32F2_USART2_DMA_ENABLE
        /*禁能DMA*/
        DMA_Cmd( USART6_DMA_TX_STREAM, DISABLE );

        /*设置DMA发送大小*/
        DMA_SetCurrDataCounter( USART6_DMA_TX_STREAM, ( usSendLength & 0xFFFF ) );

        /*重新指定发送buffer*/
        USART6_DMA_TX_STREAM->M0AR = ( uint32_t )gusUSART2DMATx;

        /*将数据拷贝到DMA发送缓存*/
        memcpy( gucUSART2DMATx, pucBufferSend, usSendLength );

        /*9位模式下发送数据为2字节发送*/
        gusUSART2DMATx[0] = gucUSART2DMATx[0] | 0X100;
        for ( uint8_t i = 1; i < usSendLength; i++ )
        {
            gusUSART2DMATx[i] = gucUSART2DMATx[i];
        }
#endif

        /*关闭所有中断*/
        asm ( "CPSID   I" );
        /*拉高485控制引脚*/
        GPIOA->BSRRL = USART_CONTRL_GPIO_PIN;

        /*使能DMA*/
        USART6_DMA_TX_STREAM->CR |= ( uint32_t )DMA_SxCR_EN;
        USART6->CR1 |= USART_CR1_UE;

        /*dma tx*/
        do
        {
            tmpreg = DMA2->HISR;

            /* Mask the reserved bits */
            tmpreg &= ( uint32_t )RESERVED_MASK;

        }
        while ( ( tmpreg & DMA_FLAG_TCIF6 ) == ( uint32_t )RESET );

        /*清除串口发送完成中断标志*/
        USART6->SR = ( uint16_t )~USART_FLAG_TC;

        /*清除DMA发送中断标志*/
        DMA2->HIFCR = ( uint32_t )( ( DMA_FLAG_TCIF6 | DMA_FLAG_HTIF6 | DMA_FLAG_FEIF6 ) & RESERVED_MASK  );

        while ( ( USART6->SR & USART_FLAG_TC ) == ( uint16_t )RESET )
        {
        }

        USART6->SR = ( uint16_t )~USART_FLAG_TC;
        /*拉低485控制引脚*/
        GPIOA->BSRRH = USART_CONTRL_GPIO_PIN;
        /*打开所有中断*/
        asm ( "CPSIE   I" );

        break;
    }
    default:
    {
        return E_UART_DRIVER_SEND_PARA_ERROR;
    }
    }
    return E_UART_DRIVER_OK;

}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
UartDriverError_e USARTDriverReceive ( Port_e ePortNum, uint8_t *pucBufferRecv, uint16_t usRecvLength, uint16_t usTimeOut )
{
    /*目前串口驱动只考虑使用串口2，
       待硬件接口文档确定后，添加其余使用的串口*/

    UartDriverError_e status = E_BUTT;

    /*判断缓存区地址为空*/
    if ( NULL == pucBufferRecv )
    {
        return E_UART_PARA_ERROR;
    }

    /*判断长度是否为0*/
    if ( 0 == usRecvLength )
    {
        return E_UART_PARA_ERROR;
    }

    /*多收一个字节主站站号*/
    usRecvLength++;

    ePortNum = E_UCPORT_SIX;
    switch( ePortNum )
    {
    case E_UCPORT_ONE:
    {
#if STM32F2_USART1_DMA_ENABLE
        /*设置DMA传输大小*/
        DMA_Cmd( USART1_DMA_RX_STREAM, DISABLE );
        DMA_SetCurrDataCounter( USART1_DMA_RX_STREAM, ( usRecvLength & 0xFFFF ) );
        DMA_Cmd( USART1_DMA_RX_STREAM, ENABLE );

        /*等待接收信号量*/
        status = STF2USARTDriverSerialWaitEvent( ePortNum, usTimeOut );
        if( E_UART_DRIVER_OK != status )
        {
            return status;
        }

        /*拷贝接收数据到用户缓存*/
        memcpy( pucBufferRecv, gucUSART2DMARx + 1, usRecvLength );
#endif
        break;
    }
    case E_UCPORT_SIX:
    {
#if STM32F2_USART2_DMA_ENABLE
        /*设置DMA传输大小*/
        DMA_Cmd( USART6_DMA_RX_STREAM, DISABLE );
        DMA_SetCurrDataCounter( USART6_DMA_RX_STREAM, ( usRecvLength & 0xFFFF ) );
        DMA_Cmd( USART6_DMA_RX_STREAM, ENABLE );

        /*等待接收信号量*/
        status = STF2USARTDriverSerialWaitEvent( ePortNum, usTimeOut );
        if( E_UART_DRIVER_OK != status )
        {
            return status;
        }

        /*拷贝接收数据到用户缓存*/
        memcpy( pucBufferRecv, gucUSART2DMARx + 1, usRecvLength );
#endif
        break;
    }
    default:
    {
        return E_UART_DRIVER_RECEIVE_PARA_ERROR;
    }
    }
    return E_UART_DRIVER_OK;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
void DMATx_StandardIRQHandler( void )
{
    /*清除串口发送完成中断标志*/
    USART_ClearFlag( USART6, USART_FLAG_TC );

    if ( DMA_GetITStatus( USART6_DMA_TX_STREAM, DMA_IT_TEIF6 ) )
    {
        /*添加异常处理*/
    }
    else if ( DMA_GetITStatus( USART6_DMA_TX_STREAM, DMA_IT_TCIF6 ) )
    {
        /*清除DMA发送中断标志*/
        DMA_ClearFlag( USART6_DMA_TX_STREAM, DMA_FLAG_TCIF6 | DMA_FLAG_HTIF6 | DMA_FLAG_FEIF6 );

        /*打开串口发送完成中断*/
        USART_ITConfig( USART6, USART_IT_TC, ENABLE );
    }

}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/

void DMA2_Stream1_IRQHandler( void )
{
    USART_Cmd( USART6, DISABLE );

    if ( DMA_GetITStatus( USART6_DMA_RX_STREAM, DMA_IT_TEIF1 ) )
    {
        /*添加异常处理*/
    }
    else if ( DMA_GetITStatus( USART6_DMA_RX_STREAM, DMA_IT_TCIF1 ) )
    {
        /*清除DMA接收中断标志*/
        DMA_ClearFlag( USART6_DMA_RX_STREAM, DMA_FLAG_TCIF1 | DMA_FLAG_HTIF1 | DMA_FLAG_FEIF1 );
        /*抛出信号量*/
        pfnIntCbDat.USARTDriverISRCBFn( E_UCPORT_SIX );
    }
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
void USART_StandardIRQHandler( void )
{
    if( USART_GetITStatus( USART6, USART_IT_ERR ) )
    {}
    if( USART_GetITStatus( USART6, USART_IT_TC ) )
    {
        /*禁能串口发送完成中断*/
        USART_ITConfig( USART6, USART_IT_TC, DISABLE );
        /*拉低485控制引脚*/
        GPIO_ResetBits( GPIOA, USART_CONTRL_GPIO_PIN );
    }
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
static UartDriverError_e STF2USARTDriverSemCreate( Port_e ePortNum )
{

    osSemaphoreAttr_t semSTF2USARTDriverRx_attributes =
    {
        .name = "semSTF2USARTDriverRx"
    };

    ePortNum = E_UCPORT_SIX;
    Uartport[ePortNum].semSTF2USARTDriverRx = osSemaphoreNew( 1, 0, &semSTF2USARTDriverRx_attributes );
    if ( Uartport[ePortNum].semSTF2USARTDriverRx == NULL )
    {
        return E_UART_DRIVER_CREATE_SEM_ERROR;
    }

    return E_UART_DRIVER_OK;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
UartDriverError_e STF2USARTDriverSerialWaitEvent( Port_e ePortNum, uint16_t usTimeOut )
{
#if _USART_DRIVER_OS_SUPPORT_ == USART_DRIVER_OS_SUPPORT_UCOSIII

    ePortNum = E_UCPORT_SIX;

    osStatus_t os_status = osSemaphoreAcquire( Uartport[ePortNum].semSTF2USARTDriverRx, usTimeOut );

    if( os_status != osOK )
    {

        USART_Cmd( USART6, DISABLE );
        /*禁能DMA通道*/
        DMA_ITConfig( USART6_DMA_RX_STREAM, DMA_IT_TC | DMA_IT_TE, DISABLE );
        DMA_Cmd( USART6_DMA_RX_STREAM, DISABLE );
        DMA_SetCurrDataCounter( USART6_DMA_RX_STREAM, ( DMA_RECEIVE_SIZE_CLEAR & 0xFFFF ) );
        DMA_Cmd( USART6_DMA_RX_STREAM, ENABLE );
        DMA_ClearFlag( USART6_DMA_RX_STREAM, DMA_FLAG_TCIF1 | DMA_FLAG_HTIF1 | DMA_FLAG_FEIF1 );
        DMA_ITConfig( USART6_DMA_RX_STREAM, DMA_IT_TC | DMA_IT_TE, ENABLE );

        if ( osErrorTimeout == os_status )
        {
            return E_UART_DMA_RECEIVE_TIMEOUT;
        }

        return E_UART_DRIVER_PEND_SEM_ERROR;
    }
#endif

    return E_UART_DRIVER_OK;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
UartDriverError_e UartDrvSerialClose( Port_e ePortNum )
{
#if _USART_DRIVER_OS_SUPPORT_ == USART_DRIVER_OS_SUPPORT_UCOSIII

    ePortNum = E_UCPORT_SIX;
    osStatus_t os_status = osSemaphoreDelete( Uartport[ePortNum].semSTF2USARTDriverRx );

    if( os_status != osOK )
    {
        return E_UART_DRIVER_DEL_SEM_ERROR;
    }

#endif
    return E_UART_DRIVER_OK;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
static void STM32F2USART2DriverInstallIntCallBack( Port_e ePortNum, USARTDriverISRCB DriverISRCB )
{
    /*安装回调函数*/
    pfnIntCbDat.USARTDriverISRCBFn = DriverISRCB;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
void SetDMARevSizeModbus( Port_e ePortNum, uint16_t usRecvLength )
{
    /*多收一个字节主站站号*/
    usRecvLength++;

    /*判断长度是否为0*/
    if ( 0 == usRecvLength )
    {
        return;
    }

    ePortNum = E_UCPORT_SIX;
    switch( ePortNum )
    {
    case E_UCPORT_ONE:
    {
#if STM32F2_USART1_DMA_ENABLE
        /*设置DMA传输大小*/
        DMA_Cmd( USART1_DMA_RX_STREAM, DISABLE );
        DMA_SetCurrDataCounter( USART1_DMA_RX_STREAM, ( usRecvLength & 0xFFFF ) );
        DMA_Cmd( USART1_DMA_RX_STREAM, ENABLE );
#endif
        break;
    }
    case E_UCPORT_SIX:
    {
#if STM32F2_USART2_DMA_ENABLE
        /*设置DMA传输大小*/
        DMA_Cmd( USART6_DMA_RX_STREAM, DISABLE );
        DMA_SetCurrDataCounter( USART6_DMA_RX_STREAM, ( usRecvLength & 0xFFFF ) );
        DMA_Cmd( USART6_DMA_RX_STREAM, ENABLE );
#endif
        break;
    }
    default:
    {
        return;
    }
    }
    return;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014
******************************************************************/
UartDriverError_e UartReciveModbus( Port_e ePortNum, uint8_t *pucBufferRecv, uint16_t usRecvLength, uint16_t usTimeOut )
{
    /*目前串口驱动只考虑使用串口2，
       待硬件接口文档确定后，添加其余使用的串口*/
    UartDriverError_e status = E_UART_DRIVER_RECEIVE_PARA_ERROR;

    /*判断缓存区地址为空*/
    if ( NULL == pucBufferRecv )
    {
        return E_UART_PARA_ERROR;
    }

    /*判断长度是否为0*/
    if ( 0 == usRecvLength )
    {
        return E_UART_PARA_ERROR;
    }

    ePortNum = E_UCPORT_SIX;
    switch( ePortNum )
    {
    case E_UCPORT_ONE:
    {
#if STM32F2_USART1_DMA_ENABLE
        /*等待接收信号量*/
        status = STF2USARTDriverSerialWaitEvent( ePortNum, usTimeOut );
        if( E_UART_DRIVER_OK != status )
        {
            return status;
        }

        /*拷贝接收数据到用户缓存*/
        memcpy( pucBufferRecv, gucUSART2DMARx + 1, usRecvLength );
#endif
        break;
    }
    case E_UCPORT_SIX:
    {
#if STM32F2_USART2_DMA_ENABLE
        /*等待接收信号量*/
        status = STF2USARTDriverSerialWaitEvent( ePortNum, usTimeOut );
        if( E_UART_DRIVER_OK != status )
        {
            return status;
        }

        /*拷贝接收数据到用户缓存*/
        memcpy( pucBufferRecv, gucUSART2DMARx + 1, usRecvLength );
#endif
        break;
    }
    default:
    {
        return E_UART_DRIVER_RECEIVE_PARA_ERROR;
    }
    }
    return E_UART_DRIVER_OK;
}

