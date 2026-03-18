/*-----------------------------------------------------------------------------------------
------
------    ecataoe.h
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifndef _ECATAOE_H_

#define _ECATAOE_H_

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

////////////////////////////////////////////////////////////////////////////////
// ADS Service Ids

#define     ADSSRVID_READ                     0x02
#define     ADSSRVID_WRITE                    0x03
#define     ADSSRVID_READWRITE              0x09
#define     ROUTERCMD_FRAGMENT                0x902

////////////////////////////////////////////////////////////////////////////////
// ADS error codes

#define     ERR_ADSERRS                                    0x700    

#define     ERR_NOERROR                                    0x00
#define    ERR_TARGETPORTNOTFOUND                    0x06
#define    ERR_TARGETMACHINENOTFOUND                0x07

//
#define     ADSERR_DEVICE_ERROR                        (0x00+(ERR_ADSERRS)) // Error class < device error >
#define     ADSERR_DEVICE_SRVNOTSUPP                (0x01+(ERR_ADSERRS)) // Service is not supported by server
#define     ADSERR_DEVICE_INVALIDGRP                 (0x02+(ERR_ADSERRS)) // invalid indexGroup
#define     ADSERR_DEVICE_INVALIDOFFSET                (0x03+(ERR_ADSERRS)) // invalid indexOffset
#define     ADSERR_DEVICE_INVALIDACCESS                (0x04+(ERR_ADSERRS)) // reading/writing not permitted
#define     ADSERR_DEVICE_INVALIDSIZE                (0x05+(ERR_ADSERRS)) // parameter size not correct
#define     ADSERR_DEVICE_INVALIDDATA                (0x06+(ERR_ADSERRS)) // invalid parameter value(s)
#define     ADSERR_DEVICE_NOTREADY                    (0x07+(ERR_ADSERRS)) // device is not in a ready state
#define     ADSERR_DEVICE_BUSY                        (0x08+(ERR_ADSERRS)) // device is busy
#define     ADSERR_DEVICE_NOMEMORY                    (0x0A+(ERR_ADSERRS)) // out of memory
#define     ADSERR_DEVICE_INVALIDPARM                (0x0B+(ERR_ADSERRS)) // invalid parameter value(s)
#define     ADSERR_DEVICE_NOTFOUND                    (0x0C+(ERR_ADSERRS)) // not found (files, ...)
#define     ADSERR_DEVICE_SYNTAX                    (0x0D+(ERR_ADSERRS)) // syntax error in comand or file
#define     ADSERR_DEVICE_INCOMPATIBLE                (0x0E+(ERR_ADSERRS)) // objects do not match
#define     ADSERR_DEVICE_EXISTS                    (0x0F+(ERR_ADSERRS)) // object already exists
#define     ADSERR_DEVICE_INVALIDSTATE                (0x12+(ERR_ADSERRS)) // server is in invalid state
#define     ADSERR_DEVICE_NOTINIT                    (0x18+(ERR_ADSERRS)) // device not initialized    
#define     ADSERR_DEVICE_TIMEOUT                    (0x19+(ERR_ADSERRS)) // device has a timeout

////////////////////////////////////////////////////////////////////////////////
// ADS index groups

#define ADSIGRP_CANOPEN_SDO                0xF302        // index = HIWORD(iOffs), subIndex = LOBYTE(LOWORD(iOffs))
    #define    ADSIOFFS_ECAT_COE_COMPLETEACCESS    0x00000100
#define ADSIGRP_CANOPEN_SDO_INFO_LIST    0xF3FC        // listType = HIWORD(iOffs)
#define ADSIGRP_CANOPEN_SDO_INFO_OBJ    0xF3FD        // index = HIWORD(iOffs)
#define ADSIGRP_CANOPEN_SDO_INFO_ENTRY    0xF3FE        // index = HIWORD(iOffs), subIndex = LOBYTE(LOWORD(iOffs))

////////////////////////////////////////////////////////////////////////////////
// ADS replacements

#ifndef    ALLOCADSMEM
    #define    ALLOCADSMEM                        ALLOCMEM
#endif

#ifndef    FREEADSMEM
    #define    FREEADSMEM                        FREEMEM
#endif

///////////////////////////////////////////////////////////////////////////////
//    State flags

#define    AMSCMDSF_RESPONSE            0x0001                
#define    AMSCMDSF_NORETURN            0x0002
#define    AMSCMDSF_ADSCMD            0x0004

///////////////////////////////////////////////////////////////////////////////
//    type definitions

#ifdef _WINDOWS
#pragma pack(push, 1)
#endif

typedef struct AmsNetId_
{
    UINT8            b[6];
} AmsNetId, *PAmsNetId;

typedef struct AmsAddr_
{
    AmsNetId    netId;
    UINT16        port;
} AmsAddr, *PAmsAddr;

typedef struct
{ 
    AmsAddr        target;
    AmsAddr        sender;
    UINT16        cmdId;            // command id
    UINT16        stateFlags;        // state flags        
    UINT32        cbData;            // count UINT8s for actual command (excl. AmsHead)
    long            errCode;            // error code
    union 
    {
        long    invokeId;                //    invokeId 
        struct
        {
            UINT16    fragmentNo;        // increasing no
            UINT16    packetNo;        //    unique no of all fragments in a packet
        } frag;
    } hUser;
//    long            hUser;            //    user handle
} AmsHead, *PAmsHead;

typedef struct AmsFirstFragmentHead
{ 
    struct addr
    {
        AmsAddr        target;
        AmsAddr        sender;
    } addr;
    struct frag
    {
        UINT16        cmdId;            // command id
        UINT16        stateFlags;        // state flags        
        UINT32        cbData;            // count UINT8s for actual command (excl. AmsHead)
        UINT32        errCode;            // error code
        UINT16        fragmentNo;        // increasing no
        UINT16        packetNo;        //    unique no of all fragments in a packet
    } frag;
    struct org
    {
        UINT16        cmdId;            // command id
        UINT16        stateFlags;        // state flags        
        UINT32        cbData;            // count UINT8s for actual command (excl. AmsHead)
        UINT32        errCode;            // error code
        UINT32        hUser;            //    user handle 
    } org;
} AmsFirstFragmentHead, *PAmsFirstFragmentHead;

///////////////////////////////////////////////////////////////////////////////
//    AmsCmd

typedef struct
{
    AmsHead    head;                    // head for the string command
} AmsCmd, *PAmsCmd;

typedef struct
{
    AmsHead    head;
    UINT32    indexGroup;
    UINT32    indexOffset;
    UINT32    cbLength;
} TAdsReadReq, *PTAdsReadReq, TAdsReadInd, *PTAdsReadInd;

typedef struct
{
    AmsHead    head;
    UINT32    result;
    UINT32    cbLength;
} TAdsReadRes, *PTAdsReadRes, TAdsReadCon, *PTAdsReadCon;
#define    SIZEOF_TAdsReadRes    ((SIZEOF(TAdsReadRes))-(SIZEOF(AmsHead)))

typedef struct
{
    AmsHead    head;
    UINT32    indexGroup;
    UINT32    indexOffset;
    UINT32    cbLength;
} TAdsWriteReq, *PTAdsWriteReq, TAdsWriteInd, *PTAdsWriteInd;

typedef struct
{
    AmsHead    head;
    UINT32    result;
} TAdsWriteRes, *PTAdsWriteRes, TAdsWriteCon, *PTAdsWriteCon;
#define    SIZEOF_TAdsWriteRes    ((SIZEOF(TAdsWriteRes))-(SIZEOF(AmsHead)))

typedef struct
{
    AmsHead    head;
    UINT32    indexGroup;
    UINT32    indexOffset;
    UINT32    cbReadLength;
    UINT32    cbWriteLength;
} TAdsReadWriteReq, *PTAdsReadWriteReq, TAdsReadWriteInd, *PTAdsReadWriteInd;

typedef struct
{
    AmsHead    head;
    UINT32    result;
    UINT32    cbLength;
} TAdsReadWriteRes, *PTAdsReadWriteRes, TAdsReadWriteCon, *PTAdsReadWriteCon;

#ifdef _WINDOWS
#pragma pack(pop)
#endif


/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#if _ECATAOE_
    #define PROTO
#else 
    #define PROTO extern
#endif

PROTO    BOOL            bAoeWaitForNetId;
PROTO    BOOL            bAoeRelativeNetIds;
PROTO    AmsNetId        sRouterNetId;
PROTO    UINT16        u16AmsFragSize;

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------    
-----------------------------------------------------------------------------------------*/


PROTO    void AOE_Init(void);
PROTO AmsCmd MBXMEM * AOE_FragmentedCmdInd(AmsCmd MBXMEM *pCmd);
PROTO    UINT8 AOE_AmsNetIdsEqual(AmsNetId MBXMEM *pNetId1, AmsNetId MBXMEM *pNetId2);
PROTO UINT16 AOE_AmsRes(AmsCmd MBXMEM *pCmd, UINT16 amsErrCode, UINT16 dataLen);
PROTO    UINT8 AOE_ServiceInd(TMBX MBXMEM * pMbx);

#undef PROTO

#endif //_ECATCOE_H_
