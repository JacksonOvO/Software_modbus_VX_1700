/*-----------------------------------------------------------------------------------------
------
------    ecatsoe.h
------
-----------------------------------------------------------------------------------------*/

#ifndef _ECATSOE_H_
#define _ECATSOE_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "mailbox.h"

/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Error Codes
*/

#define    ERROR_SOEINVALIDSERVICE        0x1001
#define    ERROR_SOENOTSUPPORTED        0x1002

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// SOE services
*/

#define    ECAT_SOE_OPCODE_RRQ        1
#define    ECAT_SOE_OPCODE_RRS        2
#define    ECAT_SOE_OPCODE_WRQ        3
#define    ECAT_SOE_OPCODE_WRS        4
#define    ECAT_SOE_OPCODE_NFC        5
#define    ECAT_SOE_OPCODE_EMCY        6

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// SOE Structures
*/

typedef struct STRUCT_PACKED
{
  UMBXHEADER        MbxHeader;
  TSOEHEADER        SoeHeader;
  UINT8              Data[(MAX_MBX_SIZE)-SIZEOF(TSOEHEADER)];
}STRUCT_PACKED2
TSOEMBX;

#endif //_ECATSOE_H_

/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#if _ECATSOE_
    #define PROTO 
#else 
    #define PROTO extern
#endif

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------    
-----------------------------------------------------------------------------------------*/

PROTO    void SOE_Init(void);
PROTO    UINT8 SOE_ServiceInd(TMBX MBXMEM *pReceiveMbx);
PROTO    void SOE_ContinueInd(TMBX MBXMEM * pMbx);
PROTO    void SOE_ReadInd(TSOEMBX MBXMEM *pSoeMbx);
PROTO    void SOE_WriteInd(TSOEMBX MBXMEM *pSoeMbx);
PROTO    UINT16 SOE_NotificationReq(UINT16 idn, UINT16 channel, UINT16 dataState);

#undef PROTO
