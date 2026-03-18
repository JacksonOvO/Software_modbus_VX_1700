/*-----------------------------------------------------------------------------------------
------
------    Description
------    
------    objdef.h
------
------    CANopen over EtherCAT object dictionary
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifndef _OBJDEF_H_
#define _OBJDEF_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "sdoserv.h"

/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Standard Types
*/

#define    DEFTYPE_NULL                0x0000
#define    DEFTYPE_BOOLEAN                0x0001
#define    DEFTYPE_INTEGER8            0x0002
#define    DEFTYPE_INTEGER16            0x0003
#define    DEFTYPE_INTEGER32            0x0004
#define    DEFTYPE_UNSIGNED8            0x0005
#define    DEFTYPE_UNSIGNED16            0x0006
#define    DEFTYPE_UNSIGNED32            0x0007
#define    DEFTYPE_REAL32                0x0008
#define    DEFTYPE_VISIBLESTRING        0x0009
#define    DEFTYPE_OCTETSTRING            0x000A
#define DEFTYPE_UNICODE_STRING        0x000B
#define DEFTYPE_TIME_OF_DAY            0x000C
#define DEFTYPE_TIME_DIFFERENCE        0x000D
#define DEFTYPE_DOMAIN                0x000F
#define DEFTYPE_INTEGER24            0x0010
#define    DEFTYPE_REAL64                0x0011    
#define    DEFTYPE_INTEGER40            0x0012
#define    DEFTYPE_INTEGER48            0x0013
#define    DEFTYPE_INTEGER56            0x0014
#define    DEFTYPE_INTEGER64            0x0015
#define    DEFTYPE_UNSIGNED24            0x0016
#define    DEFTYPE_UNSIGNED40            0x0018
#define    DEFTYPE_UNSIGNED48            0x0019
#define    DEFTYPE_UNSIGNED56            0x001A
#define    DEFTYPE_UNSIGNED64            0x001B
#define    DEFTYPE_SAFETY                0x001C
#define    DEFTYPE_PDOMAPPING            0x0021
#define    DEFTYPE_IDENTITY            0x0023
#define    DEFTYPE_COMMAND                0x0025
#define    DEFTYPE_PDOCOMPAR            0x0027
#define    DEFTYPE_ENUM                0x0028
#define    DEFTYPE_SMPAR                0x0029
#define    DEFTYPE_RECORD                0x002A
#define    DEFTYPE_BACKUP                0x002B
#define    DEFTYPE_MDP                    0x002C
#define    DEFTYPE_FSOEFRAME            0x002E
#define    DEFTYPE_FSOECOMMPAR            0x002F
#define    DEFTYPE_BIT1                0x0030
#define    DEFTYPE_BIT2                0x0031
#define    DEFTYPE_BIT3                0x0032
#define    DEFTYPE_BIT4                0x0033
#define    DEFTYPE_BIT5                0x0034
#define    DEFTYPE_BIT6                0x0035
#define    DEFTYPE_BIT7                0x0036
#define    DEFTYPE_BIT8                0x0037
#define    DEFTYPE_ERRORHANDLING        0x0038
#define    DEFTYPE_DIAGHISTORY            0x0039
#define    DEFTYPE_SYNCSTATUS            0x003A
#define    DEFTYPE_SYNCSETTINGS        0x003B
#define    DEFTYPE_CYCLICTIMES            0x003C

#define    BOOLEAN(x)                    unsigned (x):1
#define    BIT1(x)                        unsigned (x):1
#define    BIT2(x)                        unsigned (x):2
#define    BIT3(x)                        unsigned (x):3
#define    BIT4(x)                        unsigned (x):4
#define    BIT5(x)                        unsigned (x):5
#define    BIT6(x)                        unsigned (x):6
#define    BIT7(x)                        unsigned (x):7
#define    BIT8(x)                        unsigned (x):8
#define    ALIGN0(x)                        
#define    ALIGN1(x)                    unsigned (x):1;
#define    ALIGN2(x)                    unsigned (x):2;
#define    ALIGN3(x)                    unsigned (x):3;
#define    ALIGN4(x)                    unsigned (x):4;
#define    ALIGN5(x)                    unsigned (x):5;
#define    ALIGN6(x)                    unsigned (x):6;
#define    ALIGN7(x)                    unsigned (x):7;
#define    ALIGN8(x)                    unsigned (x):8;
#define    ALIGN9(x)                    unsigned x1:1; unsigned (x):8; 
#define    ALIGN10(x)                    unsigned x1:2; unsigned (x):8; 
#define    ALIGN11(x)                    unsigned x1:3; unsigned (x):8; 
#define    ALIGN12(x)                    unsigned x1:4; unsigned (x):8; 
#define    ALIGN13(x)                    unsigned x1:5; unsigned (x):8; 
#define    ALIGN14(x)                    unsigned x1:6; unsigned (x):8; 
#define    ALIGN15(x)                    unsigned x1:7; unsigned (x):8; 

#define    BYTELEN_UNKNOWN            0x0000
#define    BYTELEN_BOOLEAN            0x0001
#define    BYTELEN_INTEGER8        0x0001
#define    BYTELEN_INTEGER16        0x0002
#define    BYTELEN_INTEGER32        0x0004
#define    BYTELEN_UNSIGNED8        0x0001
#define    BYTELEN_UNSIGNED16        0x0002
#define    BYTELEN_UNSIGNED32        0x0004
#define    BYTELEN_REAL32            0x0004
#define    BYTELEN_VISIBLESTRING    0x0001
#define    BYTELEN_OCTETSTRING        0x0001
#define    BYTELEN_REAL64            0x0008
#define    BYTELEN_UNSIGNED24        0x0003
#define    BYTELEN_UNSIGNED40        0x0005
#define    BYTELEN_UNSIGNED48        0x0006
#define    BYTELEN_UNSIGNED56        0x0007
#define    BYTELEN_UNSIGNED64        0x0008

#define    BITLEN_BOOLEAN                0x0001
#define    BITLEN_INTEGER8            0x0008
#define    BITLEN_INTEGER16            0x0010
#define    BITLEN_INTEGER32            0x0020
#define    BITLEN_UNSIGNED8            0x0008
#define    BITLEN_UNSIGNED16            0x0010
#define    BITLEN_UNSIGNED32            0x0020
#define    BITLEN_REAL32                0x0020
#define    BITLEN_REAL64                0x0040
#define    BITLEN_UNSIGNED24            0x0018
#define    BITLEN_UNSIGNED40            0x0028
#define    BITLEN_UNSIGNED48            0x0030
#define    BITLEN_UNSIGNED56            0x0038
#define    BITLEN_UNSIGNED64            0x0040

#define    SYNCTYPE_FREERUN            0x0000
#define    SYNCTYPE_SYNCHRON            0x0001
#define    SYNCTYPE_DCSYNC0            0x0002
#define    SYNCTYPE_DCSYNC1            0x0003
#define    SYNCTYPE_SM2INT                0x0022
#define    SYNCTYPE_SM3INT                0x0023
#define    SYNCTYPE_FREERUNSUPP        0x0001
#define    SYNCTYPE_SYNCHRONSUPP        0x0002
#define    SYNCTYPE_DCSYNC0SUPP        0x0004
#define    SYNCTYPE_DCSYNC1SUPP        0x0008
#define    SYNCTYPE_TIMESVARIABLE        0x4000
#define    SYNCTYPE_FASTMODE            0x8000

#define    SMPAR_COMPLETESIZE        44

#define MAX_SPECIAL_CONFIG_SDO_INDEX    (0x6000)
#define MIN_SPECIAL_CONFIG_SDO_INDEX    (0x5000)

/*/////////////////////////////////////////////////////////////////////////////////////////
//
//    Object dictionary entry structure
*/

typedef struct OBJ_ENTRY STRUCT_PACKED
{
#if !STATIC_OBJECT_DIC
    struct OBJ_ENTRY *pPrev;                    //previous entry(object) in the object dictionary list
    struct OBJ_ENTRY *pNext;                    //next entry(object) in the object dictionary list
#endif //#if !STATIC_OBJECT_DIC

      UINT16                                         Index;
      TSDOINFOOBJDESC                             ObjDesc;
      OBJCONST TSDOINFOENTRYDESC OBJMEM     *pEntryDesc;
      OBJCONST UCHAR OBJMEM                     *pName;
      void MBXMEM                                 *pVarPtr;
    UINT8 (* Read)( UINT16 Index, UINT8 Subindex, UINT32 Size, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
    UINT8 (* Write)( UINT16 Index, UINT8 Subindex, UINT32 Size, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
    UINT16                                        NonVolatileOffset;
}STRUCT_PACKED2
TOBJECT;    

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// type definitions of objects 
//
*/

typedef struct STRUCT_PACKED
{
    UINT16    subindex0;
    UINT16    u16SyncType;            //SI 1
    UINT32    u32CycleTime;           //SI 2
    UINT32    u32ShiftTime;           //SI 3
    UINT16    u16SyncTypesSupported;  //SI 4
    UINT32    u32MinCycleTime;        //SI 5
    UINT32    u32CalcAndCopyTime;     //SI 6
    UINT32    u32Reserved;            //SI 7
    UINT16    u16GetCycleTime;        //SI 8
    UINT32    u32DelayTime;           //SI 9
    UINT32    u32Sync0CycleTime;      //SI 10
    UINT32    u32CycleExceededCounter;//SI 11
    UINT32    u32SmEventMissedCounter;//SI 12
    UINT32    u32ShiftTooShortCounter;        // SI 13
    UINT16    u16SyncError;            // SI 32
}STRUCT_PACKED2
TSYNCMANPAR;

typedef struct STRUCT_PACKED
{
    UINT16    syncFailedCounter;
}STRUCT_PACKED2
TCYCLEDIAG;

#if !_PIC18
typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   UINT32   u32LocalErrorReaction;
   UINT32   u32SyncErrorCounterLimit;
} STRUCT_PACKED2
TOBJ10F1;
#endif
/*-----------------------------------------------------------------------------------------
------    
------    Global variables
------    
-----------------------------------------------------------------------------------------*/

#if _OBJDEF_
    #define PROTO 
#else 
    #define PROTO extern
#endif

/* Object Variables */
PROTO TCYCLEDIAG sCycleDiag;
PROTO TSYNCMANPAR MBXMEM sSyncManOutPar;
PROTO TSYNCMANPAR MBXMEM sSyncManInPar;
#if !_PIC18
PROTO TOBJ10F1 sErrorSettings
#if _OBJDEF_
= {2, 0x00, MAX_SM_EVENT_MISSED}
#endif
;
#endif

PROTO    CHAR OBJMEM         aSubindexDesc[13]
#ifdef _OBJDEF_
 = { "SubIndex 000" }
#endif
;
/*-----------------------------------------------------------------------------------------
------  
------    Global functions
------    
-----------------------------------------------------------------------------------------*/

PROTO    OBJCONST TOBJECT OBJMEM *  OBJ_GetObjectHandle( UINT16 index );
PROTO    UINT16     OBJ_GetObjectLength( UINT16 index, UINT8 subindex, OBJCONST TOBJECT OBJMEM * pObjEntry, UINT8 bCompleteAccess);
PROTO    UINT16    OBJ_GetNoOfObjects(UINT8 listType);
PROTO    UINT16    OBJ_GetObjectList(UINT16 listType, UINT16 *pIndex, UINT16 size, UINT16 MBXMEM *pData,UINT8 *pAbort);
PROTO    UINT16     OBJ_GetDesc( UINT16 index, UINT8 subindex, OBJCONST TOBJECT OBJMEM * pObjEntry, UINT16 MBXMEM * pData );
PROTO    OBJCONST TSDOINFOENTRYDESC OBJMEM * OBJ_GetEntryDesc(OBJCONST TOBJECT OBJMEM * pObjEntry, UINT8 Subindex);
PROTO    OBJCONST TSDOINFOOBJDESC OBJMEM * OBJ_GetObjDesc(OBJCONST TOBJECT OBJMEM * pObjEntry);
PROTO    UINT16     OBJ_GetEntryOffset(UINT8 subindex, OBJCONST TOBJECT OBJMEM * pObjEntry);
PROTO    UINT8     OBJ_Read( UINT16 index, UINT8 subindex, UINT32 completeSize, OBJCONST TOBJECT OBJMEM * pObjEntry, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
PROTO    UINT8     OBJ_Write( UINT16 index, UINT8 subindex, UINT32 completeSize, OBJCONST TOBJECT OBJMEM * pObjEntry, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
PROTO    void    COE_WriteBackupEntry(UINT8 subindex, OBJCONST TOBJECT OBJMEM * pObjEntry);
#undef PROTO
#endif //_OBJDEF_H_
