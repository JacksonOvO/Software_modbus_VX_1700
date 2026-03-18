/**

\defgroup eoeappl eoeappl.c: EoE (Ethernet over EtherCAT) application interface
\brief This file contains an example how to use the EoE services\n
\brief Changes to version V4.06:\n
\brief V4.07 EOEAPPL 1: The memory define (for far or huge memory) was missing\n
\brief V4.07 EOEAPPL 2: The pointer pARP was not needed\n
\brief Changes to version V3.20:\n

\version 4.08
\date    24.09.2007
*/

//---------------------------------------------------------------------------------------
/**
\ingroup ecateoe    
\file eoeappl.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*---------------------------------------------------------------------------------------
------    
------    Includes
------ 
---------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#if EOE_SUPPORTED

#define    _EOEAPPL_    1
#include "eoeappl.h"
#undef      _EOEAPPL_
#define    _EOEAPPL_    0

#include "ecateoe.h"

/*---------------------------------------------------------------------------------------
------    
------    internal Types and Defines
------    
---------------------------------------------------------------------------------------*/

#define    ECATEOE        0x4300
#define    ECATEOEMAX    0x02

/*---------------------------------------------------------------------------------------
------    
------    static variables 
------    
---------------------------------------------------------------------------------------*/

const    ETHERNET_ADDRESS    BroadcastEthernetAddress={0xff,0xff,0xff,0xff,0xff,0xff};

UINT8 aIpAdd[4];
UINT8 aMacAdd[6];
UINT16 u16Identifier;

/*---------------------------------------------------------------------------------------
------  
------    static functions 
------    
---------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------
------  
------    functions
------    
---------------------------------------------------------------------------------------*/

/**
\addtogroup eoeappl
@{
*/


/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function intializes the EoE application Interface.
*////////////////////////////////////////////////////////////////////////////////////////

void EOEAPPL_Init(void)
{
}


/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function calculates a checksum (only for an even number of bytes). 
 \brief Note that if you are going to checksum a checksummed packet that includes the checksum, 
 \brief you have to compliment the output.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 EOEAPPL_CalcCheckSum (UINT16 MBXMEM *pWord, UINT16 nLen)
{
    UINT32 crc;
    UINT32 CrcLo;
    UINT32 CrcHi;
    UINT16 RetCrc;

    crc = 0;     
    while (nLen > 1)
    {
        crc += SWAPWORD(*pWord);
          pWord++;
          nLen -= 2;
    }
    if ( nLen == 1 )                          // if nLen odd
          crc += *((UINT8*)pWord);
    CrcLo = LOWORD(crc);
    CrcHi = HIWORD(crc);
    crc = CrcLo + CrcHi;

    CrcHi = HIWORD(crc);
    crc += CrcHi;
    if (crc == 0xFFFF)                     // remove the -0 ambiguity 
          crc = 0;

    RetCrc = (UINT16)crc;
    RetCrc = ~RetCrc;
    return(RetCrc);
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pFrame      Pointer to the received ethernet frame (must be returned with 
                            FREEMEM)

 \brief    This function is called when an Ethernet frame is received over EoE 
*////////////////////////////////////////////////////////////////////////////////////////

void EOEAPPL_ReceiveFrameInd(UINT8 MBXMEM * pFrame, UINT16 frameSize)
{
    ETHERNET_FRAME MBXMEM * pEthernet = (ETHERNET_FRAME MBXMEM *) pFrame;

    switch ( pEthernet->FrameType )
    {
    case ETHERNET_FRAME_TYPE_ARP1_SW:
        {
            ARP_IP_HEADER MBXMEM    * pArpIp = (ARP_IP_HEADER MBXMEM    *) &pEthernet[1];
        
            if ( ( MBXMEMCMP(BroadcastEthernetAddress.b, pEthernet->Destination.b, 4) == 0 )
                &&( pArpIp->hwAddrSpace == SWAPWORD(ARP_HW_ADDR_SPACE_ETHERNET_SW) )
                &&( pArpIp->lengthHwAddr == ETHERNET_ADDRESS_LEN )
                &&( pArpIp->protAddrSpace == SWAPWORD(ETHERNET_FRAME_TYPE_IP_SW) )
                &&( pArpIp->lengthProtAddr == SIZEOF(UINT32) )
                &&( pArpIp->opcode == SWAPWORD(ARP_OPCODE_REQUEST_SW) )
                )
            {
                MBXMEMCPY(pEthernet->Destination.b, pEthernet->Source.b, 6);
                MBXMEMCPY(pEthernet->Source.b, &aMacAdd[0], 6);
                        
                MBXMEMCPY(pArpIp->macDest.b, pArpIp->macSource.b, 6);
                MBXMEMCPY(pArpIp->macSource.b, &aMacAdd[0], 6);
            MBXMEMCPY( &pArpIp->ipSource, &aIpAdd[0], 4);
                
                pArpIp->opcode = SWAPWORD(ARP_OPCODE_REPLY_SW);
                EOE_SendFrameReq((UINT8 MBXMEM *) pEthernet, SIZEOF(ARP_IP_HEADER)+SIZEOF(ETHERNET_FRAME));
            }
        }
        break;
    case ETHERNET_FRAME_TYPE_IP_SW:
        {
            ETHERNET_IP_MAX_FRAME MBXMEM * pIPHeader = (ETHERNET_IP_MAX_FRAME MBXMEM *) pEthernet;

            if (  ( pIPHeader->Ip.protocol == IP_PROTOCOL_ICMP )
                &&( pIPHeader->IpData.Icmp.type == ICMP_TYPE_ECHO ) 
                &&( MBXMEMCMP(&pIPHeader->Ip.dest, aIpAdd, 4) == 0 )
                )
            {
                // ping requested
                UINT16 length;
                UINT16 lo = 0;
                UINT16 hi = 0; 
                UINT32 tmp;

#if MOTOROLA_FORMAT
                length = pIPHeader->Ip.length;
#else
                // length is in motorola format -> swap bytes
                lo = (( pIPHeader->Ip.length) & 0xff) << 8;
                hi = pIPHeader->Ip.length >> 8;
                length = hi + lo;
#endif
                // swap src and dest ip address
                tmp = pIPHeader->Ip.src;
                pIPHeader->Ip.src = pIPHeader->Ip.dest;
                pIPHeader->Ip.dest = tmp;

                // set ping reply command
                pIPHeader->IpData.Icmp.type = ICMP_TYPE_ECHO_REPLY;

                // swap src and dest mac address
                MBXMEMCPY(pIPHeader->Ether.Destination.b, pIPHeader->Ether.Source.b, 6);
                MBXMEMCPY(pEthernet->Source.b, aMacAdd, 6);

                // calculate ip checksum
                pIPHeader->Ip.cksum = 0;
                pIPHeader->Ip.cksum = SWAPWORD(EOEAPPL_CalcCheckSum((UINT16 MBXMEM *) &pIPHeader->Ip, IP_HEADER_MINIMUM_LEN));
                // calculate icmp checksum
                pIPHeader->IpData.Icmp.checksum = 0;
                /* type cast because of warning was added */
                pIPHeader->IpData.Icmp.checksum = SWAPWORD(EOEAPPL_CalcCheckSum((UINT16 MBXMEM *) &pIPHeader->IpData.Icmp, (UINT16) (length - 20)));

                /* type cast because of warning was added */
                EOE_SendFrameReq((UINT8 MBXMEM *) pEthernet, (UINT16) (SIZEOF(ETHERNET_FRAME) + length));
            }
        }
        break;
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pFrame      Pointer to the received ip settings

 \return               0 (IP settings were correct), != 0 (IP settings were not correct) 

 \brief    This function is called when the IP settings were received over EoE 
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 EOEAPPL_SettingsInd(ETHERCAT_EOE_INIT MBXMEM *pEoeInit)
{
    UINT16 result = 0;

    if ( SWAPWORD(pEoeInit->Flags1) & EOEINIT_CONTAINSMACADDR )
    {
        // set MAC Address
        MBXMEMCPY(aMacAdd, &pEoeInit->MacAddr, 6);
    }
    if ( pEoeInit->Flags1 & EOEINIT_CONTAINSIPADDR )
    {
        // set IP Address
        aIpAdd[0] = ((UINT8 MBXMEM *) &pEoeInit->IpAddr)[3];
        aIpAdd[1] = ((UINT8 MBXMEM *) &pEoeInit->IpAddr)[2];
        aIpAdd[2] = ((UINT8 MBXMEM *) &pEoeInit->IpAddr)[1];
        aIpAdd[3] = ((UINT8 MBXMEM *) &pEoeInit->IpAddr)[0];
    }
    
    return result;
}


/** @} */


#endif /* EOE_SUPPORTED */

