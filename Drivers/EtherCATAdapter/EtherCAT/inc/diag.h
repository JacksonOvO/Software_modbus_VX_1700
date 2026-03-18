/*-----------------------------------------------------------------------------------------
------    
------    diag.h
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/


#ifdef _WINDOWS
#pragma pack(push, 1)
#endif

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "ecat_def.h"

/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/


#define DIAG_MSG_TYPE_MASK            0xF
#define DIAG_MSG_TYPE_INFO            0x0
#define DIAG_MSG_TYPE_WARNING        0x1
#define DIAG_MSG_TYPE_ERROR            0x2

#define DIAG_MSG_PARAM_TYPE_MASK    0xF000
#define DIAG_MSG_PARAM_TYPE_OFFSET  12
#define DIAG_MSG_PARAM_TYPE_DATA    0x0
#define DIAG_MSG_PARAM_TYPE_B_ARRY  0x1
#define DIAG_MSG_PARAM_TYPE_ASCII   0x2
#define DIAG_MSG_PARAM_TYPE_UNICODE 0x3

#define DIAG_SEND_AS_EMCY            0x1
#define DIAG_DISABLE_INFO_MSG        0x2
#define DIAG_DISABLE_WARNING_MSG    0x4
#define DIAG_DISABLE_ERROR_MSG        0x8

#define DIAG_MSG_DEFAULT_LEN        16 //default Length: DiagCode + Flags + TextID + TimeStamp


#define DIAG_CREATE_PARAM_FLAG(type,info)   ((UINT32)((((UINT16)type)<<DIAG_MSG_PARAM_TYPE_OFFSET) | ((UINT16)info)))

/*Defined Diagnosis Codes*/
#define DIAG_CODE_EMCY(Code)        (((UINT32)0xE800)<< 16 | (UINT16)(Code))
#define DIAG_CODE_APPL_SYNC         0xE001

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Data Types
*/

/*This structure handles parameter information passed to diagnosis message create function */
typedef struct STRUCT_PACKED {
   UINT16   ParamFlags;
   MEM_ADDR   Address;
} STRUCT_PACKED2
TDIAGMSGPARAMINFO;


/*Basic structure to handle message parameter*/
typedef struct STRUCT_PACKED {
   UINT16   ParamFlags;
   UINT8    pData[1];
} STRUCT_PACKED2
TDIAGMSGPARAM;

/*generic diagnosis message structure*/
typedef struct STRUCT_PACKED {
   UINT32   u32DiagCode;
   UINT16   u16Flags; 
   UINT16   u16TextID;
   UINT32   TimeStamp[2];
   TDIAGMSGPARAM Parameter;
} STRUCT_PACKED2
TDIAGMESSAGE;

/*structure is used to handle allocated message memory*/
typedef struct STRUCT_PACKED {
   UINT16    u16MessageLength;
   TDIAGMESSAGE *pMessage;
} STRUCT_PACKED2
TDIAGMSGHANDLE;


/******************************************************************************
** Object 0x10F3 - Diagnosis History (messages are handle by aDiagMessages[])
******************************************************************************/
typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   UINT8    u8MaximumMessages;
   UINT8    u8NewestMessage;
   UINT8    u8NewestAckMessage;
   UINT8    u8NewMessage;
   UINT16   Flags;
} STRUCT_PACKED2
TOBJ10F3;

#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x10F3[7] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ}, /* SubIndex 001: Maximum Messages*/
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ}, /* SubIndex 002: Newest Message*/
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READWRITE}, /* SubIndex 003: Newest Acknowledged Message*/
   {DEFTYPE_BOOLEAN, 0x1, (ACCESS_READ | OBJACCESS_TXPDOMAPPING)}, /* SubIndex 004: New Message Available*/
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READWRITE}, /* SubIndex 005: Flags*/
   {DEFTYPE_OCTETSTRING, 0x00, ACCESS_READ}}; /* SubIndex 006: Diagnosis Message*/    //default message length is 0, the individual length of each diag message will be written in the function OBJ_GetEntryDesc
OBJCONST UCHAR OBJMEM aName0x10F3[] = "Diagnosis History\000Maximum Messages\000Newest Message\000Newest Acknowledged Message\000New Message Available\000Flags\000Diagnosis Message\000\377";
#endif

#ifdef _WINDOWS
#pragma pack(pop)
#endif

/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#ifdef _DIAG_
    #define PROTO
#else 
    #define PROTO extern
#endif

/*Global Array to handle messages*/
PROTO TDIAGMSGHANDLE aDiagMessages[MAX_DIAG_MSG];

PROTO TOBJ10F3 sDiagHistory
#ifdef _DIAG_
    = {5, MAX_DIAG_MSG,0,0, 0,0} //Subindex 0 will be increment if new diagnosis messages are added
#endif
;

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------    
-----------------------------------------------------------------------------------------*/

PROTO UINT8 Write0x10F3( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
PROTO UINT8 Read0x10F3( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
PROTO void Diag_InitMemory();
PROTO void Diag_CreateNewMessage(UINT32 DiagCode,UINT8 Type,UINT16 TextID,UINT8 NumParam, TDIAGMSGPARAMINFO *pParam);

#undef PROTO

