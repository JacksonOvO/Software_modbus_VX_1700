/*-----------------------------------------------------------------------------------------
------    
------    mcihw.h
------
-----------------------------------------------------------------------------------------*/

#ifndef _MCIHW_H_
#define _MCIHW_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/
#include <string.h>
#include <malloc.h>
#include "esc.h"

#if FC1100_HW
#include "fc1100hw.h"
#endif
/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/

///////////////////////////////////////////////////////////////
//
//    EtherCAT Slave Controller
//


#ifndef TIMER_INT_HEADER
    #define    TIMER_INT_HEADER                
#endif


#ifndef EE_BUSY_TIMEOUT_VALUE
    #define EE_BUSY_TIMEOUT_VALUE 0x2000
#endif

#define     ESC_RD                    0x02            /* read acces to ESC */
#define    ESC_WR                    0x04            /* write acces to ESC */


/*-----------------------------------------------------------------------------------------
------    
------    variables
------    
-----------------------------------------------------------------------------------------*/

#if _MCIHW_
    #define PROTO 
#else 
    #define PROTO extern
#endif

PROTO TESC ESCMEM *            pEsc;                                            // pointer to the ESC
/*-----------------------------------------------------------------------------------------
------  
------    function prototypes
------    
-----------------------------------------------------------------------------------------*/
#if !FC1100_HW
#if AL_EVENT_ENABLED

#ifndef DISABLE_ESC_INT
#define    DISABLE_ESC_INT()
#endif
#ifndef ENABLE_ESC_INT
#define    ENABLE_ESC_INT()
#endif

#warning "define PDI IRQ enable and disbale macros/functions"
#endif //#if AL_EVENT_ENABLED

#ifndef HW_GetTimerRegister
#define HW_GetTimerRegister()
#endif

#ifndef HW_ClearTimerRegister
#define HW_ClearTimerRegister()
#endif

#warning "define access to timer register(counter)"
#endif //#if !FC1100_HW

#if LEDS_SUPPORTED
PROTO void HW_SetLed(UINT8 RunLed,UINT8 ErrLed);
#endif //#if LEDS_SUPPORTED

PROTO UINT8 HW_Init(void);
PROTO void HW_Release(void);
#define HW_GetALEventRegister() (SWAPWORD(pEsc->Regs.AlEvent.Word[0]))
#define HW_GetALEventRegister_Isr HW_GetALEventRegister
PROTO    void HW_ResetALEventMask(UINT16 intMask);
PROTO    void HW_SetALEventMask(UINT16 intMask);

#define HW_EscRead(pData,Address,Len)    ESCMEMCPY((pData), &((UINT8 ESCMEM *) pEsc)[(Address)], (Len))
#define HW_EscReadIsr HW_EscRead
#define HW_EscReadWord(WordValue, Address) ((WordValue) = (((UINT16 *)pEsc)[((Address)>>1)]))    //the esc pointer is handled as a word pointer so the address must be devided by 2 
#define HW_EscReadWordIsr(WordValue, Address) HW_EscReadWord(WordValue, Address)    //the esc pointer is handled as a word pointer so the address must be devided by 2 
#if !BYTE_NOT_SUPPORTED
#define HW_EscReadByte(ByteValue, Address) ((ByteValue) = (((UINT8 *)pEsc)[(Address)]))
#define HW_EscReadByteIsr(ByteValue, Address) HW_EscReadByte(ByteValue, Address)
#endif
#define HW_EscReadMbxMem(pData,Address,Len)    ESCMBXMEMCPY((pData), &((UINT8 ESCMEM *) pEsc)[(Address)], (Len))


#define HW_EscWrite(pData,Address,Len)    ESCMEMCPY(&((UINT8 ESCMEM *) pEsc)[Address], pData, Len)
#define HW_EscWriteIsr HW_EscWrite
#define HW_EscWriteWord(WordValue, Address) ((((UINT16 *)pEsc)[((Address)>>1)]) = (WordValue))    //the esc pointer is handled as a word pointer so the address must be devided by 2 
#define HW_EscWriteWordIsr(WordValue, Address) HW_EscWriteWord(WordValue, Address)    //the esc pointer is handled as a word pointer so the address must be devided by 2 
#if !BYTE_NOT_SUPPORTED
#define HW_EscWriteByte(ByteValue, Address) ((((UINT8 *)pEsc)[(Address)]) = (ByteValue))
#define HW_EscWriteByteIsr(ByteValue, Address) HW_EscWriteByte(ByteValue, Address)
#endif
#define HW_EscWriteMbxMem(pData,Address,Len)    ESCMBXMEMCPY(&((UINT8 ESCMEM *) pEsc)[(Address)],(pData), (Len))



#if BOOTSTRAPMODE_SUPPORTED
PROTO    void HW_RestartTarget(void);
#endif

#define HW_DisableSyncManChannel(channel) (pEsc->Regs.SyncMan[((UINT8)(channel))].Settings.Byte[ESC_OFFS_PDIDISABLE] |= ((UINT8)SM_PDIDISABLE))
#define HW_EnableSyncManChannel(channel) (pEsc->Regs.SyncMan[((UINT8)(channel))].Settings.Byte[ESC_OFFS_PDIDISABLE] &= ~((UINT8) SM_PDIDISABLE))
PROTO    TSYNCMAN ESCMEM * HW_GetSyncMan(UINT8 channel);

#undef PROTO

#endif//_MCIHW_H_
