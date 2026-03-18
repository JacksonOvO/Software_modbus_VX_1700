/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  STF2USARTDriver.h
*文件标识:
*内容摘要: 串口驱动定义
*其它说明:
*当前版本: V1.0
*作    者: 杨文凡 we014
*完成日期:  2013/7/15
*
*修改记录1:
*    修改日期: 
*    版 本 号: V1.0
*    修 改 人: 杨文凡
*    修改内容: 
******************************************************************/
#ifndef _STF2_USART_DRIVER_H
#define  _STF2_USART_DRIVER_H  
/******************************************************************
*                             头文件                              *
******************************************************************/
#include "stm32f2xx_usart.h"
#include "stm32f2xx_dma.h"
#include "stm32f2xx_gpio.h"
#include "cmsis_os2.h"
#include <string.h>
#include "misc.h"
#include "stm32f2xx_rcc.h"

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
/*所使用的DMA流*/
#define USART1_DMA_TX_STREAM         DMA2_Stream7  
#define USART1_DMA_RX_STREAM         DMA2_Stream5
#define USART2_DMA_TX_STREAM         DMA1_Stream6  
#define USART2_DMA_RX_STREAM         DMA1_Stream5

#define USART6_DMA_TX_STREAM         DMA2_Stream6
#define USART6_DMA_RX_STREAM         DMA2_Stream1

/*串口发送管脚*/
#define USART_TX_GPIO                 GPIOC
#define USART_TX_GPIO_PIN_SOURCE    GPIO_PinSource6
#define USART_TX_GPIO_PIN             GPIO_Pin_6

/*串口接收管脚*/
#define USART_RX_GPIO                 GPIOC
#define USART_RX_GPIO_PIN_SOURCE     GPIO_PinSource7
#define USART_RX_GPIO_PIN            GPIO_Pin_7
/*串口485控制管脚*/
#define USART_CONTRL_GPIO                 GPIOA
#define USART_CONTRL_GPIO_PIN_SOURCE   GPIO_PinSource0
#define USART_CONTRL_GPIO_PIN         GPIO_Pin_0

/*串口DR寄存器地址*/
#define USART1_TDR_ADDRESS                0x40011004
#define USART1_RDR_ADDRESS                0x40011004
#define USART2_TDR_ADDRESS                0x40004404
#define USART2_RDR_ADDRESS                0x40004404

#define USART6_TDR_ADDRESS                0x40011404
#define USART6_RDR_ADDRESS                0x40011404

/*清零接收大小*/
#define DMA_RECEIVE_SIZE_CLEAR         (0)
/******************************************************************
*                           数据类型                              *
******************************************************************/
typedef enum
{
    E_UCPORT_ONE = 1,
    E_UCPORT_TWO,
    E_UCPORT_THREE,
    E_UCPORT_FOUR,
    E_UCPORT_FIVE,
    E_UCPORT_SIX,
    E_UCPORT_BUTT
}Port_e;

/*DMA接收回调函数*/
typedef void (*USARTDriverISRCB)(Port_e ePortNum);

typedef struct
{
    osSemaphoreId_t  semSTF2USARTDriverRx;                 /*串口端口号*/
}UartPortState_t;
#if 0
typedef enum  
{
    E_ST_USART_ERROR_NONE = 0,                            /* 成功 */
    E_ST_USART_ERROR_INIT_PARA,             /*初始化参数错误*/
    E_ST_USART_ERROR_DATA_LENGTH,                    /*长度错误*/
    E_ST_USART_ERROR_BUFF_NULL,                /*buffer为空*/
    E_ST_USART_ERROR_SEND_DATA,                      /*发送失败*/
    E_ST_USART_ERROR_TRANS_PORT,                      /*发送端口错误*/
    E_ST_USART_ERROR_RECEIVE_DATA,                  /*接收失败*/
    E_ST_USART_ERROR_CREATE_SEM,                   /*创建信号量错误*/
    E_ST_USART_ERROR_PEND_SEM,                  /*等待信号量错误*/
    E_ST_USART_ERROR_DEL_SEM,                    /*删除信号量错误*/
    E_ST_USART_ERROR_RECEIVE_TIEOUT,            /*接收超时*/
    E_ST_USART_ERROR_BUTT
}STUsartDriverError_e;
#endif
typedef enum  
{
    E_UART_DRIVER_OK = 0,                            /* 成功 */
    E_UART_PARA_ERROR,                               /*入参错误*/   
    E_UART_DATA_BIT_PARA_ERROR,                      /* 数据位入参错误 */         
    E_UART_STOP_BIT_PARA_ERROR,                      /* 停止位入参错误 */
    E_UART_PARITY_MODE_PARA_ERROR,                   /* 奇偶校验入参错误 */
    E_UART_PARITY_PARA_ERROR,                        /*使能奇偶校验入参错误*/
    E_UART_DRIVER_PORT_OCCUPIED_ERROR,               /* 串口被占用 */
    E_UART_DRIVER_SEND_PARA_ERROR,                   /* 发送函数入参失败 */ 
    E_UART_DRIVER_RECEIVE_PARA_ERROR,                /* 接收失败 */
    E_UART_RECEIVE_MODE_ERROR,                       /* 接收模式函数调用失败 */
    E_UART_DRIVER_PEND_SEM_ERROR,                    /*  等待信号量失败*/
    E_UART_DRIVER_FIFO_RESET_ERROR,                  /*FIFO重置错误*/
    E_UART_DRIVER_PORT_STATE_PARA_ERROR,             /* 函数入参错误*/
    E_UART_DRIVER_DEL_SEM_ERROR,
    E_UART_DRIVER_POST_SEM_ERROR,
    E_UART_DRIVER_CREATE_SEM_ERROR,
    E_UART_IRQ_HANDLER_PARA_ERROR,
    E_UART_LSR_RLS_ERROR,
    E_UART_BUFFER_SEND_NULL,
    E_UART_LENGTH_SEND_NULL,
    E_UART_DMA_RECEIVE_TIMEOUT,                     /* DMA接收超时 */
    E_BUTT
} UartDriverError_e;

typedef struct
{
    uint32_t usUSARTBaudRate;    /* 波特率 */
    uint16_t usDataBit;         /* 数据位 */
    uint16_t usParity;           /* 校验位 */
    uint16_t usStopBit;         /* 停止位 */
    uint16_t usUSARTMode;        /* 传输模式 */
    uint16_t USART_HardwareFlowControl;    /*流控制模式*/
    USARTDriverISRCB USARTDriverISRCBFn;
}STUSARTInit_t;

#if 0
typedef struct
{
    USARTDriverISRCB USARTDriverISRCBFn;
}USARTInit_t;
#endif
/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
//UartDriverError_e USARTDriverInitConfig(Port_e ePortNum, STUSARTInit_t *USARTInitStruct);
UartDriverError_e USARTDriverInit(Port_e ePortNum, STUSARTInit_t *USARTInitStruct);
UartDriverError_e USARTDriverSend(Port_e ePortNum, uint8_t *pucBufferSend, uint16_t usSendLength);
UartDriverError_e USARTDriverReceive (Port_e ePortNum, uint8_t *pucBufferRecv, uint16_t usRecvLength, uint16_t usTimeOut);
void SetDMARevSizeModbus( Port_e ePortNum, uint16_t usRecvLength);
UartDriverError_e UartReciveModbus(Port_e ePortNum, uint8_t *pucBufferRecv, uint16_t usRecvLength, uint16_t usTimeOut);
UartDriverError_e UartDrvSerialClose(Port_e ePortNum);
void USARTRxDriverDMAReceiveCallBack(Port_e ePortNum);

#endif

