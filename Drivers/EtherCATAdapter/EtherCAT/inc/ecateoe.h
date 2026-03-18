/*-----------------------------------------------------------------------------------------
------
------    ecateoe.h
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifndef _ECATEOE_H_

#define _ECATEOE_H_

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

#define    ETHERNET_FRAGMENT_GRANULAR        32                // length of each fragment (except the last fragment) must be dividable by 32
#define    ETHERNET_FRAGMENT_MASK            0xFFFFFFE0
#define    ETHERNET_FRAGMENT_BUFFER(n)    (((n)+31)/32)
#define    ETHERNET_MAX_FRAGMENTS            48
#define    ETHERNET_MAX_FRAGMENTBUFFER    ((ETHERNET_MAX_FRAGMENTS)*(ETHERNET_FRAGMENT_GRANULAR))    // 1536

#define    ETHERNET_FRAMENO_MASK            0x0000000F

#define    EOE_TYPE_FRAME_FRAG        0    // ETHERCAT_EOE_HEADER followed by frame fragment (ETHERCAT_EOE_TIMESTAMP may included)
#define    EOE_TYPE_TIMESTAMP_RES    1    // ETHERCAT_EOE_HEADER followed by ETHERCAT_EOE_TIMESTAMP
#define    EOE_TYPE_INIT_REQ            2    // ETHERCAT_EOE_HEADER followed by ETHERCAT_EOE_INIT 
#define    EOE_TYPE_INIT_RES            3    // ETHERCAT_EOE_HEADER 
#define    EOE_TYPE_MACFILTER_REQ    4    // ETHERCAT_EOE_HEADER followed by ETHERCAT_EOE_MACFILTER 
#define    EOE_TYPE_MACFILTER_RES    5    // ETHERCAT_EOE_HEADER 

#define    EOE_RESULT_NOERROR                            0x0000
#define    EOE_RESULT_UNSPECIFIED_ERROR                0x0001
#define    EOE_RESULT_UNSUPPORTED_TYPE                0x0002
#define    EOE_RESULT_NO_IP_SUPPORT                    0x0201
#define    EOE_RESULT_NO_MACFILTERMASK_SUPPORT        0x0401

#ifdef _WINDOWS
#pragma pack(push, 1)
#endif

typedef struct STRUCT_PACKED TETHERNET_ADDRESS
{
    UINT8 b[6];
}STRUCT_PACKED2
ETHERNET_ADDRESS, *PETHERNET_ADDRESS;
#define    ETHERNET_ADDRESS_LEN    (SIZEOF(ETHERNET_ADDRESS))

typedef struct STRUCT_PACKED TETHERCAT_EOE_INIT
{
    UINT16                    Flags1;
                                #define    EOEINIT_CONTAINSMACADDR                0x0001
                                #define    EOEINIT_CONTAINSIPADDR                0x0002
                                #define    EOEINIT_CONTAINSSUBNETMASK            0x0004
                                #define    EOEINIT_CONTAINSDEFAULTGATEWAY    0x0008
                                #define    EOEINIT_CONTAINSDNSSERVER            0x0010
                                #define    EOEINIT_CONTAINSDNSNAME                0x0020
    UINT16                    Flags2;
                                #define    EOEINIT_APPENDTIMESTAMP                0x0001
    ETHERNET_ADDRESS        MacAddr;
    UINT32                    IpAddr;
    UINT32                    SubnetMask;
    UINT32                    DefaultGateway;
    UINT32                    DnsServer;
    CHAR                        DnsName[32];
}STRUCT_PACKED2
ETHERCAT_EOE_INIT, *PETHERCAT_EOE_INIT;
#define    ETHERCAT_EOE_INIT_LEN    SIZEOF(ETHERCAT_EOE_INIT)

typedef struct STRUCT_PACKED TETHERCAT_EOE_MACFILTER
{
    UINT16                    Flags;
                                #define    EOEMACFILTER_MACFILTERCOUNT                0x000F
                                #define    EOEMACFILTER_MACFILTERMASKCOUNT            0x0030
                                #define    EOEMACFILTERSHIFT_MACFILTERMASKCOUNT    4
                                #define    EOEMACFILTER_NOBROADCASTS                    0x0080
    ETHERNET_ADDRESS        MacFilter[16];                
    ETHERNET_ADDRESS        MacFilterMask[4];                
}STRUCT_PACKED2
ETHERCAT_EOE_MACFILTER, *PETHERCAT_EOE_MACFILTER;
#define    ETHERCAT_EOE_MACFILTER_LEN    (SIZEOF(ETHERCAT_EOE_MACFILTER))

typedef struct STRUCT_PACKED TETHERCAT_EOE_TIMESTAMP
{
    UINT32                        TimeStamp;                    // 32 bit time stamp
}STRUCT_PACKED2
ETHERCAT_EOE_TIMESTAMP, *PETHERCAT_EOE_TIMESTAMP;
#define    ETHERCAT_EOE_TIMESTAMP_LEN    (SIZEOF(ETHERCAT_EOE_TIMESTAMP))

typedef struct STRUCT_PACKED TETHERCAT_EOE_HEADER
{
    UINT16                    Flags1;
                                #define    EOEHEADER_TYPE                            0x000F // specifies following data
                                #define    EOEHEADER_PORTASSIGN                    0x00F0 // 0 = unspecified, 1 = port 1...
                                #define    EOEHEADER_LASTFRAGMENT                0x0100 // TRUE if last fragment (EOE_TYPE_FRAME_FRAG only)
                                #define    EOEHEADER_TIMESTAMPAPPENDED        0x0200 // 32 bit time stamp appended  (EOE_TYPE_FRAME_FRAG with LastFragment=1 only)
                                #define    EOEHEADER_TIMESTAMPREQUESTED        0x0400 // time stamp response requested (EOE_TYPE_FRAME_FRAG only)
     
    UINT16                    Flags2;
                                // EOE_TYPE_FRAME_FRAG and EOE_TYPE_TIMESTAMP_RES only
                                #define    EOEHEADER_FRAGMENT                    0x003F // fragment number (EOE_TYPE_FRAME_FRAG only)
                                #define    EOEHEADER_OFFSETBUFFER                0x0FC0 // byte offset multiplied by 32 (if Fragment != 0)  (EOE_TYPE_FRAME_FRAG only)
                                                                                                 // buffer size multiplied by 32 (if Fragment == 0) (EOE_TYPE_FRAME_FRAG only)
                                #define    EOEHEADERSHIFT_OFFSETBUFFER        6
                                #define    EOEHEADER_FRAMENO                        0xF000 // frame number (EOE_TYPE_FRAME_FRAG and EOE_TYPE_TIMESTAMP_RES only)
                                #define    EOEHEADER_RESULT                        0xFFFF // EOE_TYPE_INIT_RES and EOE_TYPE_MACFILTER_RES only
}STRUCT_PACKED2
ETHERCAT_EOE_HEADER, *PETHERCAT_EOE_HEADER;
#define    ETHERCAT_EOE_HEADER_LEN    (SIZEOF(ETHERCAT_EOE_HEADER))

#ifdef _WINDOWS
#pragma pack(pop)
#endif

/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#if _ECATEOE_
    #define PROTO
#else 
    #define PROTO extern
#endif

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------    
-----------------------------------------------------------------------------------------*/

PROTO    void     EOE_Init(void);
PROTO    UINT8 EOE_ServiceInd(TMBX MBXMEM * pMbx);
PROTO    void     EOE_ContinueInd(TMBX MBXMEM * pMbx);
PROTO    UINT8 EOE_SendFrameReq(UINT8 MBXMEM * pFrame, UINT16 frameSize);

#undef PROTO

#endif //_ECATEOE_H_
