/*-----------------------------------------------------------------------------------------
------
------    Description
------    
------    el9800hw.h
------
------    Microcontroller specific settings for the EtherCAT Controller Interface
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------
------    
------    includes
------ 
-----------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#if _PIC18
#include <pic18.h>
#elif _PIC24
//#include <p24Hxxxx.h>
#endif

#include  "esc.h"
#include "stm32f2xx_gpio.h"

/*-----------------------------------------------------------------------------------------
------    
------    global defines and types
------    
---------------------------------------------------------------------------------------*/

#define ESC_RD                    0x02            ///< read acces to ESC
#define    ESC_WR                    0x04            ///< write acces to ESC
#define ESC_OFFS_PDIDISABLE     3

///////////////////////////////////////////////////////////////
//
//    Microcontroller definitions
//

#if    defined(_18F242) || defined(_18F252) || defined(_18F442) || defined(_18F452)
#define  ADREG                ADCON1
#define  ADREG_ALL_DIG_IO     0x07
#elif    defined(_18F2420) || defined(_18F2520) || defined(_18F4420) || defined(_18F4520)
#define  ADREG                ADCON1
#define  ADREG_ALL_DIG_IO     0x0F
#elif    defined(_18F23K20) || defined(_18F24K20) || defined(_18F25K20) || defined(_18F43K20) || defined(_18F44K20) || defined(_18F45K20)
#define  ADREG                ANSEL
#define  ADREG_ALL_DIG_IO     0x00
#endif


#if _PIC24

#define PORT_CFG                {TRISD = 0xFFFF; TRISB = 0x0008; TRISF = 0xFFCC; TRISG = 0x210C; PORTB = 0x00F4; PORTF = 0x0030; PORTG = 0x1243;}
#define    SWITCH_1                PORTDbits.RD7
#define    SWITCH_2                PORTDbits.RD6
#define    SWITCH_3                PORTDbits.RD5
#define    SWITCH_4                PORTDbits.RD4
#define    SWITCH_5                PORTDbits.RD3
#define    SWITCH_6                PORTDbits.RD2
#define    SWITCH_7                PORTDbits.RD1
#define    SWITCH_8                PORTDbits.RD0

#define    LED_1                    LATBbits.LATB8
#define    LED_2                    LATBbits.LATB9
#define    LED_3                    LATBbits.LATB10
#define    LED_4                    LATBbits.LATB11
#define    LED_5                    LATBbits.LATB12
#define    LED_6                    LATBbits.LATB13
#define    LED_7                    LATBbits.LATB14
#define    LED_8                    LATBbits.LATB15

#elif _PIC18

#define PORT_CFG                  {PORTB = 0x00; TRISB = 0x0D; PORTC = 0x00; TRISC = 0x10; TRISD = 0x0F; PORTD = 0x00;}
#define    SWITCH_1                RD0
#define    SWITCH_2                RD1
#define    SWITCH_3                RD2
#define    SWITCH_4                RD3
#define    LED_1                    RD4
#define    LED_2                    RD5
#define    LED_3                    RD6
#define    LED_4                    RD7

#endif

/*-----------------------------------------------------------------------------------------
------  
------    hardware timer settings
------    
-----------------------------------------------------------------------------------------*/
#if _PIC24

#define ECAT_TIMER_INC_P_MS                0x271    //625 ticks/ms

#elif _PIC18


#endif
#define ECAT_TIMER_INC_P_MS                0x01//0x15F9    //5625 ticks/ms  //修改，大概1ms进入一次 潘勇


#if _EL9800HW_
    #define PROTO 
#else 
    #define PROTO extern
#endif

/*-----------------------------------------------------------------------------------------
------  
------    global functions/macros
------    
-----------------------------------------------------------------------------------------*/
    /*IO模拟总线使用宏定义*/
#define GPIOA_CLOCK_ENABLE       RCC_AHB1Periph_GPIOA
#define GPIOB_CLOCK_ENABLE       RCC_AHB1Periph_GPIOB
#define GPIOC_CLOCK_ENABLE       RCC_AHB1Periph_GPIOC
#define GPIOD_CLOCK_ENABLE       RCC_AHB1Periph_GPIOD
#define GPIOE_CLOCK_ENABLE       RCC_AHB1Periph_GPIOE
    
#define DATA_BUS_GPIO                  GPIOD
#define ADDRESS_BUS_GPIO              GPIOE
    
#define ET1100_WR_PIN             GPIO_Pin_9
#define ET1100_WR_GPIO            GPIOC
    
#define ET1100_RD_PIN             GPIO_Pin_1
#define ET1100_RD_GPIO            GPIOA
    
#define ET1100_CS_PIN             GPIO_Pin_4
#define ET1100_CS_GPIO            GPIOC
    
#define ET1100_BUSY_PIN           GPIO_Pin_8
#define ET1100_BUSY_GPIO          GPIOC
    
#define ET1100_ROM_LOADED_PIN    GPIO_Pin_10
#define ET1100_ROM_LOADED_GPIO   GPIOB
    
    
#define DATA_PIN                  GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7
#define ADDRESS_PIN               GPIO_Pin_All

#define ESC_AL_EVENTMASK_OFFSET                 0x0204  

#if _PIC24

#ifndef DISABLE_ESC_INT
#define    DISABLE_ESC_INT()            {(_INT1IE)=0;} //disable interrupt source INT1
#endif
#ifndef ENABLE_ESC_INT
#define    ENABLE_ESC_INT()            {(_INT1IE)=1;} //enable interrupt source INT1
#endif

#ifndef HW_GetTimerRegister
#define HW_GetTimerRegister()        ((UINT16)(TMR7))
#endif

#ifndef HW_ClearTimerRegister
#define HW_ClearTimerRegister()        {(TMR7) = 0;}
#endif


#elif _PIC18

#ifndef DISABLE_ESC_INT
#define    DISABLE_ESC_INT                {(INT0IE)=0;}
#endif
#ifndef ENABLE_ESC_INT
#define    ENABLE_ESC_INT                {(INT0IE)=1;}
#endif

#ifndef HW_GetTimerRegister
#define HW_GetTimerRegister()        ((UINT16)TMR3)
#endif

#ifndef HW_ClearTimerRegister
#define HW_ClearTimerRegister()        {(TMR3) = 0;}
#endif

#endif

PROTO UINT8 HW_Init(void);
PROTO void HW_Release(void);
PROTO UINT16 HW_GetALEventRegister(void);
#if AL_EVENT_ENABLED
PROTO void HW_ResetALEventMask(UINT16 intMask);
PROTO void HW_SetALEventMask(UINT16 intMask);
#endif
#if LEDS_SUPPORTED
PROTO void HW_SetLed(UINT8 RunLed,UINT8 ErrLed);
#endif //#if LEDS_SUPPORTED

void HW_EscWrite( MEM_ADDR *pData, UINT16 Address, UINT16 Len );


PROTO void HW_EscRead( UINT8 *pData, UINT16 Address, UINT16 Len );
//#define HW_EscReadWord(WordValue, Address) HW_EscRead(((UINT8 *)&(WordValue)),((UINT16)(Address)),2)
#if !BYTE_NOT_SUPPORTED
//#define HW_EscReadByte(ByteValue, Address) HW_EscRead(((UINT8 *)&(ByteValue)),((UINT16)(Address)),1)
#endif
//#define HW_EscReadMbxMem(pData,Address,Len) HW_EscRead(((UINT8 *)(pData)),((UINT16)(Address)),(Len))

//#if INTERRUPTS_SUPPORTED
//PROTO void HW_EscReadIsr( UINT8 *pData, UINT16 Address, UINT16 Len );
//#define HW_EscReadWordIsr(WordValue, Address) HW_EscReadIsr(((UINT8 *)&(WordValue)),((UINT16)(Address)),2)
//#if !BYTE_NOT_SUPPORTED
//#define HW_EscReadByteIsr(ByteValue, Address) HW_EscReadIsr(((UINT8 *)&(ByteValue)),((UINT16)(Address)),1)
//#endif
//#else
//#define HW_EscReadIsr(pData, Address, Len ) HW_EscRead(((UINT8 *)(pData)),((UINT16)(Address)),(Len))
//#define HW_EscReadWordIsr(WordValue, Address) HW_EscRead(((UINT8 *)&(WordValue)),((UINT16)(Address)),2)
//#if !BYTE_NOT_SUPPORTED
//#define HW_EscReadByteIsr(ByteValue, Address) HW_EscRead(((UINT8 *)&(ByteValue)),((UINT16)(Address)),1)
//#endif
//#endif
#define HW_EscReadDWord(DWordValue, Address) HW_EscRead(((MEM_ADDR *)&(DWordValue)),((UINT16)(Address)),4) /**< \brief 32Bit ESC read access*/

//PROTO void HW_EscWrite( UINT8 *pData, UINT16 Address, UINT16 Len );
//#define HW_EscWriteWord(WordValue, Address) HW_EscWrite(((UINT8 *)&(WordValue)),((UINT16)(Address)),2)
//#if !BYTE_NOT_SUPPORTED
//#define HW_EscWriteByte(ByteValue, Address) HW_EscWrite(((UINT8 *)&(ByteValue)),((UINT16)(Address)),1)
//#endif
//#define HW_EscWriteMbxMem(pData,Address,Len) HW_EscWrite(((UINT8 *)(pData)),((UINT16)(Address)),(Len))


#define HW_EscWriteDWord(DWordValue, Address) HW_EscWrite(((MEM_ADDR *)&(DWordValue)),((UINT16)(Address)),4) /**< \brief 32Bit ESC write access*/

//LAN9252封装
#define HW_EscWriteWord(WordValue, Address) HW_EscWrite(((MEM_ADDR *)&(WordValue)),((UINT16)(Address)),2) /**< \brief 16Bit ESC write access*/
#define HW_EscWriteDWord(DWordValue, Address) HW_EscWrite(((MEM_ADDR *)&(DWordValue)),((UINT16)(Address)),4) /**< \brief 32Bit ESC write access*/
#define HW_EscWriteByte(ByteValue, Address) HW_EscWrite(((MEM_ADDR *)&(ByteValue)),((UINT16)(Address)),1) /**< \brief 8Bit ESC write access*/
#define HW_EscWriteMbxMem(pData,Address,Len) HW_EscWrite(((MEM_ADDR *)(pData)),((UINT16)(Address)),(Len)) /**< \brief The mailbox data is stored in the local uC memory therefore the default write function is used.*/

#define HW_EscReadWord(WordValue, Address) HW_EscRead(((MEM_ADDR *)&(WordValue)),((UINT16)(Address)),2) /**< \brief 16Bit ESC read access*/
#define HW_EscReadDWord(DWordValue, Address) HW_EscRead(((MEM_ADDR *)&(DWordValue)),((UINT16)(Address)),4) /**< \brief 32Bit ESC read access*/
#define HW_EscReadByte(ByteValue, Address) HW_EscRead(((MEM_ADDR *)&(ByteValue)),((UINT16)(Address)),1) /**< \brief 8Bit ESC read access*/
#define HW_EscReadMbxMem(pData,Address,Len) HW_EscRead(((MEM_ADDR *)(pData)),((UINT16)(Address)),(Len)) /**< \brief The mailbox data is stored in the local uC memory therefore the default read function is used.*/


PROTO void HW_EscReadIsr_PDO( MEM_ADDR *pData, UINT16 Address, UINT16 Len );
void HW_EscWriteIsr_PDO( MEM_ADDR *pData, UINT16 Address, UINT16 Len );

PROTO void HW_DisableSyncManChannel(UINT8 channel);
PROTO void HW_EnableSyncManChannel(UINT8 channel);
PROTO TSYNCMAN *HW_GetSyncMan(UINT8 channel);
//id HW_GetTimerRegister(void);
void checkEtherNetPort(void);

#undef    PROTO


