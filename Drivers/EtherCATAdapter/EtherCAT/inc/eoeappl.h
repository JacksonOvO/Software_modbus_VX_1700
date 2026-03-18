/*-----------------------------------------------------------------------------------------
------
------    eoeappl.h
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifndef _EOEAPPL_H_

#define _EOEAPPL_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/
#if EOE_SUPPORTED
#include "ecateoe.h"

/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/

#define    ETHERNET_MAX_FRAME_LEN            1514
#define    ETHERNET_MAX_VLAN_FRAME_LEN    1518
#define    ETHERNET_MAX_FRAMEBUF_LEN        1536

#define    ARP_HW_ADDR_SPACE_ETHERNET_SW        0x0100
#define    ETHERNET_FRAME_TYPE_IP_SW            0x0008
#define    ETHERNET_FRAME_TYPE_ARP1_SW        0x0608

#ifdef _WINDOWS
#pragma pack(push, 1)
#endif

typedef struct STRUCT_PACKED
{
    ETHERNET_ADDRESS    Destination;
    ETHERNET_ADDRESS    Source;
    UINT16                FrameType;            // in host-order
}STRUCT_PACKED2
ETHERNET_FRAME, *PETHERNET_FRAME;
#define    ETHERNET_FRAME_LEN        (SIZEOF(ETHERNET_FRAME))
#define    ETHERNET_FRAMETYPE_LEN    (SIZEOF(USHORT))

typedef struct STRUCT_PACKED
{
    UINT16                hwAddrSpace;        // Hardware Address Space: 1 = Ethernet
    UINT16                protAddrSpace;        // ETHERNET_FRAME_TYPE_IP
    UINT8                    lengthHwAddr;        // 6
    UINT8                    lengthProtAddr;    // 4
    UINT16                opcode;                // 1 = request, 2 = reply
    ETHERNET_ADDRESS    macSource;
    UINT32                ipSource;
    ETHERNET_ADDRESS    macDest;
    UINT32                ipDest;
}STRUCT_PACKED2
ARP_IP_HEADER, *PARP_IP_HEADER;

#define    ARP_IP_REPLY_PATTERN_LEN        18
#define    ARP_AMS_REPLY_PATTERN_LEN        14

#define    ARP_IP_HEADER_LEN                    (SIZEOF(ARP_IP_HEADER))
#define    ARP_IP_REPLY_HEADER_LEN            (SIZEOF(ARP_IP_HEADER)+(ARP_IP_REPLY_PATTERN_LEN))

#define    ARP_OPCODE_REQUEST_SW            0x0100
#define    ARP_OPCODE_REPLY_SW                0x0200

typedef struct STRUCT_PACKED
{
    ETHERNET_FRAME        ether;
    ARP_IP_HEADER        arp;
}STRUCT_PACKED2
ARP_IP_DATA, *PARP_IP_DATA;

///////////////////////////////////////////////////////////////////////////////
typedef struct STRUCT_PACKED
{
    UINT8        x;
    UINT8        tos;
    UINT16        length;
    UINT16        identifier;
#define IP_MF 0x2000
    UINT16        fragment;
    UINT8        ttl;
    UINT8        protocol;
    UINT16        cksum;
    UINT32        src;
    UINT32        dest;
}STRUCT_PACKED2
IP_HEADER, *PIP_HEADER;

#define    IP_HEADER_DEFAULT_X        0x45        // version 4, header length 20
#define    IP_HEADER_DEFAULT_TTL    0x80        // 
#define    IP_HEADER_DEFAULT_TOS    0x00        // 
#define    IP_HEADER_DEFAULT_FRAG    0x0000    // 

#define    IP_HEADER_MINIMUM_LEN    20

#define    IP_PROTOCOL_ICMP            1
#define    IP_PROTOCOL_TCP            6
#define    IP_PROTOCOL_UDP            17

///////////////////////////////////////////////////////////////////////////////
typedef struct STRUCT_PACKED
{
    UINT16    src_port;
    UINT16    dest_port;
    UINT16    length;            // including this header
    UINT16    checksum;
}STRUCT_PACKED2
UDP_HEADER, *PUDP_HEADER;

#define    UDP_HEADER_LEN            8

#define    UDP_PORT_BKHF                0x88A4

#define    UDP_PORT_BKHF_SW            (SWAPWORD(UDP_PORT_BKHF))

///////////////////////////////////////////////////////////////////////////////
typedef struct STRUCT_PACKED
{
    UINT16        portSource;
    UINT16        portDest;
    UINT32        seqNo;
    UINT32        ackNo;
    UINT16        flags;
/*    struct
    {
        UINT16        dataOffset    : 4;
        UINT16        reserved        : 6;
        UINT16        urg            : 1;
        UINT16        ack            : 1;
        UINT16        psh            : 1;
        UINT16        rst            : 1;
        UINT16        syn            : 1;
        UINT16        fin            : 1;
    };*/
    UINT16        window;
    UINT16        checksum;
    UINT16        urgentPtr;
    UINT32        options;
/*    struct
    {
        UINT32        options        : 24;
        UINT32        padding        : 8;
    };*/

}STRUCT_PACKED2
TCP_HEADER, *PTCP_HEADER;

///////////////////////////////////////////////////////////////////////////////
typedef struct STRUCT_PACKED
{
    UINT8        type;
    UINT8        code;
    UINT16    checksum;
    union
    {
        struct 
        {
            UINT8        pointer;
        } p;
        struct 
        {
            UINT16    id;
            UINT16    seqNo;
        } i;
        UINT32    gatewayAddr;
    } u;
}STRUCT_PACKED2
ICMP_HEADER, *PICMP_HEADER;

#define    ICMP_HEADER_LEN            8

#define    ICMP_TYPE_ECHO_REPLY                0  //    Echo Reply
#define    ICMP_TYPE_DEST_UNREACHABLE    3  //    Destination Unreachable
#define    ICMP_TYPE_SOURCE_QUENCH            4  //    Source Quench
#define    ICMP_TYPE_REDIRECT                5  //    Redirect
#define    ICMP_TYPE_ECHO                        8  //    Echo
#define    ICMP_TYPE_TIME_EXCEEDED            11    //    Time Exceeded
#define    ICMP_TYPE_PARA_PROBLEM            12    //    Parameter Problem
#define    ICMP_TYPE_TIMESTAMP                13    //    Timestamp
#define    ICMP_TYPE_TIMESTAMP_REPLY        14    // Timestamp Reply
#define    ICMP_TYPE_INFO_REQUEST            15    //    Information Request
#define    ICMP_TYPE_INFO_REPLY                16    //    Information Reply

///////////////////////////////////////////////////////////////////////////////
typedef struct STRUCT_PACKED
{
    ETHERNET_FRAME            Ether;
    IP_HEADER                Ip;
    union
    {
        UDP_HEADER            Udp;
        TCP_HEADER            Tcp;
        ICMP_HEADER            Icmp;
        UINT8                    Data[(ETHERNET_MAX_FRAME_LEN)-(ETHERNET_FRAME_LEN)-(IP_HEADER_MINIMUM_LEN)];
    } IpData;
}STRUCT_PACKED2
ETHERNET_IP_MAX_FRAME, *PETHERNET_IP_MAX_FRAME;

#ifdef _WINDOWS
#pragma pack(pop)
#endif

/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#if _EOEAPPL_
    #define PROTO
#else 
    #define PROTO extern
#endif

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------    
-----------------------------------------------------------------------------------------*/

PROTO    void EOEAPPL_Init(void);
PROTO    void EOEAPPL_ReceiveFrameInd(UINT8 MBXMEM * pFrame, UINT16 frameSize);
PROTO    UINT16 EOEAPPL_CalcCheckSum (UINT16 MBXMEM *pWord, UINT16 nLen);
PROTO    UINT16 EOEAPPL_SettingsInd(ETHERCAT_EOE_INIT MBXMEM *pEoeInit);

#undef PROTO
#endif

#endif //_EOEAPPL_H_
