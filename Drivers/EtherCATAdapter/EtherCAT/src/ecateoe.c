/** 
\defgroup ecateoe ecateoe.c: EoE (Ethernet over EtherCAT) functions
\brief This file contains the EoE mailbox interface\n
\brief Changes to version V4.20:\n
\brief V4.40 EoE1: Prevent free empty frame buffer
\brief Changes to version V4.11:\n
\brief V4.20 PIC24: Add EL9800_4 (PIC24) required source code
\brief V4.11 EOE 1: Additional memory allocation check\n
\brief Changes to version V4.06:\n
\brief V4.07 ECAT 1: the sources for SPI and MCI were merged (in ecat_def.h),
\brief                    set the switch MCI_HW to 1 when using the MCI,
\brief                    set the switch SPI_HW to 1 when using the SPI\n
\brief V4.07 ECATEOE 1: For the PIC18 the size of the Ethernet frame has to be checked
\brief                        before copying it the recieve buffer\n


\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup ecateoe    
\file ecateoe.c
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

#define    _ECATEOE_    1
#include "ecateoe.h"
#undef      _ECATEOE_
#define    _ECATEOE_    0

#include "eoeappl.h"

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

UINT8                u8ReceiveFragmentNo;                    /* stores the next expected fragment number
                                                                    to be received, if the last frame was
                                                                    received completely, u8ReceiveFragmentNo is 0 */
UINT16            u16EthernetReceiveSize;                /* stores the size of the actual received
                                                                    Ethernet frame */
UINT16            u16EthernetReceiveOffset;            /* stores the actual offset where the received
                                                                    fragment shall be copied to */
UINT16            u16ReceiveFrameNo;                    /* store the frameNo, which has to be the same 
                                                                    for all fragments of the whole Ethernet frame */
UINT8 MBXMEM *    pEthernetReceiveFrame;                /* stores the buffer for actual received 
                                                                    Ethernet frame */
BOOL                bSendFramePending;                    /* is set while an Ethernet frame is sent
                                                                    with several fragments, the next Ethernet frame 
                                                                    could not be sent before the actual frame
                                                                    is sent completely (EOE_SendFrameReq returns 1 in that case) */
UINT8                u8SendFragmentNo;                        /* stores the fragment number of the next fragment to be sent */
UINT16            u16EthernetSendSize;                    /* stores the size of the actual Ethernet frame to be sent */
UINT16            u16EthernetSendOffset;                /* stores the actual offset of the Ethernet frame, which
                                                                    points to the next fragment to be sent */
UINT16            u16SendFrameNo;                        /* stores the frame number of the actual Ethernet frame to be sent */
UINT8 MBXMEM *    pEthernetSendFrame;                    /* stores the buffer of the Ethernet frame to be sent */
TMBX MBXMEM *    pEoeSendStored;                        /* if the mailbox service could not be sent (or stored), 
                                                                    the EoE service will be stored in this variable 
                                                                    and will be sent automatically from the mailbox handler 
                                                                    (EOE_ContinueInd) when the send mailbox will be read
                                                                    the next time from the master */
#if _PIC18
UINT8                aEthernetReceiveBuffer[100];        /* the PIC18 has not enough memory for dynamic memory
                                                                    management, so this buffer is used to send and receive
                                                                    Ethernet frames */
#endif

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
\addtogroup ecateoe
@{
*/

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function intializes the EoE Interface.
*////////////////////////////////////////////////////////////////////////////////////////

void EOE_Init(void)
{
    pEoeSendStored = 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pMbx      Pointer to the received mailbox data from the master.

 \return    result of the operation (0 (success) or mailbox error code (MBXERR_.... defined in
            mailbox.h))

 \brief    This function is called when a EoE (Ethernet over EtherCAT) service is received from 
             the master.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 EOE_ServiceInd(TMBX MBXMEM *pMbx)
{
    UINT16 result = 0;
    ETHERCAT_EOE_HEADER MBXMEM * pEoe = (ETHERCAT_EOE_HEADER MBXMEM *) pMbx->Data;
    ETHERCAT_EOE_INIT MBXMEM * pEoeInit;
    UINT16 mbxSize = pMbx->MbxHeader.Word[MBX_OFFS_LENGTH];
    UINT16 expSize = SIZEOF(ETHERCAT_EOE_HEADER);
    
    /* check, if mailbox header is correct for EoE */
    if ( mbxSize > SIZEOF(ETHERCAT_EOE_HEADER) )
    {
        /* enough bytes were received, check EoE service */
        switch ( SWAPWORD(pEoe->Flags1) & EOEHEADER_TYPE )
        {
#if EOE_SUPPORTED
        case EOE_TYPE_FRAME_FRAG:
            /* EoE fragment received, check fragment number, the fragments are expected one after another 
               and u8ReceiveFragmentNo stores the next expected fragmentNo to be received */
            if ( (SWAPWORD(pEoe->Flags2) & EOEHEADER_FRAGMENT) != u8ReceiveFragmentNo )
            {
                /* wrong fragment received, that means fragments got lost, we have to check if fragments 
                   of an old Ethernet frame are still stored in the buffer pEthernetReceiveFrame */
                if ( u8ReceiveFragmentNo != 0 )
                {
                    /* expected fragmentNo was unequal 0, that means fragments of an old Ethernet frame were stored,
                       so we have to free the old buffer (because the old ethernet frame was not received completely) */
#if !_PIC18
                    /* for the PIC18 (Eva-Board demo) there is only one buffer for an Ethernet frame available, 
                       for all other microcontroller we have to free the buffer here to dynamic memory handling */
/*ECATCHANGE_START(V4.40) EoE1*/
                    if (pEthernetReceiveFrame != NULL)
                    {
                        FREEMEM((void MBXMEM *) pEthernetReceiveFrame);
                    }
/*ECATCHANGE_END(V4.40) EoE1*/
#endif
                    /* next fragment which will be accepted is a the beginning of a new EoE frame (fragmentNo=0) */
                    u8ReceiveFragmentNo = 0;
                }

                /* ignore fragment if it is not the beginning of a new EoE frame */
                if ( SWAPWORD(pEoe->Flags2) & EOEHEADER_FRAGMENT )
                    /* fragmentNo != 0 -> ignore */
                    return 0;
            }

            if ( u8ReceiveFragmentNo == 0 )
            {
                /* fragmentNo = 0, the fragment is the beginning of a new frame, get buffer for the whole Ethernet frame */
                u16EthernetReceiveSize = ((SWAPWORD(pEoe->Flags2) & EOEHEADER_OFFSETBUFFER) >> EOEHEADERSHIFT_OFFSETBUFFER) << 5;    // * 32
                /* for the PIC18 (Eva-Board demo) there is only one buffer for an Ethernet frame available, 
                   for all other microcontroller we have to get a buffer from the dynamic memory handling */
#if _PIC18
                pEthernetReceiveFrame = aEthernetReceiveBuffer;
                if ( u16EthernetReceiveSize > SIZEOF(aEthernetReceiveBuffer) )
                    return MBXERR_NOMOREMEMORY;
#else
                if (pEthernetReceiveFrame != NULL)
                {
                    FREEMEM((void MBXMEM *) pEthernetReceiveFrame);
                }
                pEthernetReceiveFrame =(unsigned char *) (void MBXMEM *) ALLOCMEM( u16EthernetReceiveSize );    
#endif
                if ( pEthernetReceiveFrame == NULL )
                    return MBXERR_NOMOREMEMORY;

                /* u16EthernetReceiveOffset stores the actual offset of the Ethernet frame, 
                   where the next fragment is copied to */
                u16EthernetReceiveOffset = 0; 
                /* store the frameNo, which has to be the same for all fragments of the whole Ethernet frame */
                u16ReceiveFrameNo = SWAPWORD(pEoe->Flags2) & EOEHEADER_FRAMENO;
            }
            else
            {
                /* fragment > 0, the next correct fragment is received,
                   get the offset of the fragment inside the Ethernet frame */
                UINT16 offset = ((SWAPWORD(pEoe->Flags2) & EOEHEADER_OFFSETBUFFER) >> EOEHEADERSHIFT_OFFSETBUFFER) << 5;    // * 32
                /* get the sent frameNo */
                UINT16 frameNo = SWAPWORD(pEoe->Flags2) & EOEHEADER_FRAMENO;

                /* check if offset is correct and frameNo match to the expected values */
                if ( offset != u16EthernetReceiveOffset || frameNo != u16ReceiveFrameNo )
                {
                    /* wrong offset or wrong frameNo -> free buffer, ignore fragment */
#if !_PIC18
/*ECATCHANGE_START(V4.40) EoE1*/
                    if (pEthernetReceiveFrame != NULL)
                    {
                        FREEMEM((void MBXMEM *) pEthernetReceiveFrame);
                    }
/*ECATCHANGE_END(V4.40) EoE1*/
#endif    
                    /* next fragment which will be accepted is a the beginning of a new EoE frame (fragmentNo=0) */
                    u8ReceiveFragmentNo = 0;
                    return 0;
                }
            }

            /* substract the EoE header from the mailbox data size to get the size of the fragment */
            mbxSize -= 4;
            /* check if new fragment fits in the allocated buffer (u16EthernetReceiveSize stores the size 
               of the whole Ethernet frame) */
            if ( (u16EthernetReceiveOffset+mbxSize) <= u16EthernetReceiveSize )
            {
                /* fragment fits in buffer, copy fragment data */
                MBXMEMCPY(&pEthernetReceiveFrame[u16EthernetReceiveOffset], &pEoe[1], mbxSize);
                /* increment the offset, where the next fragment has to be stored */
                u16EthernetReceiveOffset += mbxSize;
                /* increment the expected fragmentNo */
                u8ReceiveFragmentNo++;
            }
            else
            {
                /* too much data -> free buffer, ignore fragment */
#if !_PIC18
/*ECATCHANGE_START(V4.40) EoE1*/
                if (pEthernetReceiveFrame != NULL)
                {
                    FREEMEM((void MBXMEM *) pEthernetReceiveFrame);
                }
/*ECATCHANGE_END(V4.40) EoE1*/
#endif
                /* next fragment which will be accepted is a the beginning of a new EoE frame (fragmentNo=0) */
                u8ReceiveFragmentNo = 0;
                return 0;
            }

            if ( SWAPWORD(pEoe->Flags1) & EOEHEADER_LASTFRAGMENT )
            {
                /* Ethernet frame is completely received */
                if ( SWAPWORD(pEoe->Flags1) & EOEHEADER_TIMESTAMPAPPENDED )
                {
                    /* time stamp appended, ignore time stamp (only for gateways), u16EthernetReceiveOffset holds 
                       the length of the received Ethernet frame, substract the size of the time stamp */
                    u16EthernetReceiveOffset -= 4;
                }

                /* call application function with the received frame and size */
                EOEAPPL_ReceiveFrameInd( pEthernetReceiveFrame, u16EthernetReceiveOffset );
                /* next fragment which will be accepted is a the beginning of a new EoE frame (fragmentNo=0) */
                u8ReceiveFragmentNo = 0;
            }
            return 0;

        case EOE_TYPE_INIT_REQ:
            /* EoE datagram with IP settings received */
            pEoeInit = (ETHERCAT_EOE_INIT MBXMEM *) &pEoe[1];
            if ( SWAPWORD(pEoeInit->Flags1) & EOEINIT_CONTAINSMACADDR )
            {
                /* EoE datagram contains MAC Address, so the MAC Address is expected (6 bytes) */
                expSize += 6;
                /* check if enough bytes were received */
                if ( mbxSize < expSize )
                    return MBXERR_SIZETOOSHORT;
            }
            if ( SWAPWORD(pEoeInit->Flags1) & EOEINIT_CONTAINSIPADDR )
            {
                /* EoE datagram contains IP Address, so the IP Address is expected (4 bytes) */
                expSize += 4;
                /* check if enough bytes were received */
                if ( mbxSize < expSize )
                    return MBXERR_SIZETOOSHORT;
            }
            if ( SWAPWORD(pEoeInit->Flags1) & EOEINIT_CONTAINSSUBNETMASK )
            {
                /* EoE datagram contains Subnet Mask, so the Subnet Mask is expected (4 bytes) */
                expSize += 4;
                /* check if enough bytes were received */
                if ( mbxSize < expSize )
                    return MBXERR_SIZETOOSHORT;
            }
            if ( SWAPWORD(pEoeInit->Flags1) & EOEINIT_CONTAINSDEFAULTGATEWAY )
            {
                /* EoE datagram contains Default Gateway, so the Default Gateway is expected (4 bytes) */
                expSize += 4;
                /* check if enough bytes were received */
                if ( mbxSize < expSize )
                    return MBXERR_SIZETOOSHORT;
            }
            if ( SWAPWORD(pEoeInit->Flags1) & EOEINIT_CONTAINSDNSSERVER )
            {
                /* EoE datagram contains Dns Server, so the Dns Server is expected (4 bytes) */
                expSize += 4;
                /* check if enough bytes were received */
                if ( mbxSize < expSize )
                    return MBXERR_SIZETOOSHORT;
            }
            if ( SWAPWORD(pEoeInit->Flags1) & EOEINIT_CONTAINSDNSNAME )
            {
                /* EoE datagram contains DNS name, so the DNS name is expected (1-32 bytes) */
                /* check if enough bytes were received */
                if ( mbxSize < (expSize+1) )
                    return MBXERR_SIZETOOSHORT;
            }
            
            /* EoE datagram is correct, call application function to store the settings */
            result = EOEAPPL_SettingsInd(pEoeInit);
            break;
#endif //EoE Support
        case EOE_TYPE_INIT_RES: // not needed for slave
        case EOE_TYPE_TIMESTAMP_RES: // only supported by gateways
        case EOE_TYPE_MACFILTER_REQ: // only supported by gateways
        case EOE_TYPE_MACFILTER_RES: // only supported by gateways
        default:
            result = EOE_RESULT_UNSUPPORTED_TYPE;
            break;
        }
    }
    else
        return MBXERR_SIZETOOSHORT;

    pMbx->MbxHeader.Word[MBX_OFFS_LENGTH] = SIZEOF(ETHERCAT_EOE_HEADER);
    pMbx->Data[0] = SWAPWORD(EOE_TYPE_INIT_RES);
    pMbx->Data[1] = SWAPWORD(result);
     
    if ( MBX_MailboxSendReq(pMbx, EOE_SERVICE) != 0 )
    {
        /* if the mailbox service could not be sent (or stored), the response will be
           stored in the variable pEoeSendStored and will be sent automatically
            from the mailbox handler (EOE_ContinueInd) when the send mailbox will be read
            the next time from the master */
        pEoeSendStored = pMbx;
    }

    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function sends an EoE fragment
*////////////////////////////////////////////////////////////////////////////////////////

void SendFragment(void)
{
    /* size contains the number of bytes which still has to be sent of the Ethernet frame */
    UINT16 size = u16EthernetSendSize - u16EthernetSendOffset;
    ETHERCAT_EOE_HEADER MBXMEM * pEoe;

    if ( (size+SIZEOF(ETHERCAT_EOE_HEADER)+SIZEOF(UMBXHEADER)) > u16SendMbxSize )
        /* the remaining bytes cannot be sent with one mailbox service, so we have to
           send the next fragment which must be dividable by 32,
           the available mailbox size shall be rounded down to a value dividable by 32 */
        size = ((u16SendMbxSize-SIZEOF(ETHERCAT_EOE_HEADER)-SIZEOF(UMBXHEADER)) >> 5) << 5;

#if MAILBOX_QUEUE
    /* get a mailbox buffer to be sent */
    psWriteMbx = (TMBX MBXMEM *) APPL_AllocMailboxBuffer(size+SIZEOF(ETHERCAT_EOE_HEADER));    
    if (psWriteMbx == NULL)
    {
        /* set flag that the processing of the mailbox service will be checked in the
            function MBX_Main (called from ECAT_Main) */
        bReceiveMbxIsLocked = TRUE;
        return;
    }
#endif
    /* size of the mailbox data */
    psWriteMbx->MbxHeader.Word[MBX_OFFS_LENGTH] = size+SIZEOF(ETHERCAT_EOE_HEADER);
    /* initialize the mailbox header */
    psWriteMbx->MbxHeader.Word[MBX_OFFS_ADDRESS] = 0;
    psWriteMbx->MbxHeader.Word[MBX_OFFS_FLAGS] = 0;
    psWriteMbx->MbxHeader.Byte[MBX_OFFS_TYPE] = (MBX_TYPE_EOE << MBX_SHIFT_TYPE);

    /* pEoe is a pointer to the EoE part of the mailbox service */
    pEoe = (ETHERCAT_EOE_HEADER MBXMEM *) psWriteMbx->Data;
    /* check if it is the last fragment */
    if ( size == (u16EthernetSendSize - u16EthernetSendOffset) )
        pEoe->Flags1 = SWAPWORD(EOEHEADER_LASTFRAGMENT);
    else        
        pEoe->Flags1 = 0;

    /* store the actual fragment number in the mailbox buffer */
    pEoe->Flags2 = SWAPWORD(u8SendFragmentNo);
    if ( u8SendFragmentNo )
    {
        /* it is not the first fragment, store the offset of the actual fragment to be sent
           in the mailbox buffer */
        pEoe->Flags2 |= SWAPWORD((u16EthernetSendOffset >> 5) << EOEHEADERSHIFT_OFFSETBUFFER);
    }
    else
    {
        /* it is the first fragment, store the size of the Ethernet frame (in 32 bytes blocks)
           in the mailbox buffer */
        pEoe->Flags2 |= SWAPWORD(((u16EthernetSendSize+31) >> 5) << EOEHEADERSHIFT_OFFSETBUFFER);
        /* the frame number is a 4-bit-field (bit 12-15) so we increment it here */
        u16SendFrameNo += 0x1000;
    }
    /* store the frame number in the mailbox buffer */
    pEoe->Flags2 |= SWAPWORD(u16SendFrameNo);
    
    /* copy the actual fragment in the mailbox buffer */
    MBXMEMCPY(&pEoe[1], &pEthernetSendFrame[u16EthernetSendOffset], size);

    if ( MBX_MailboxSendReq(psWriteMbx, EOE_SERVICE) != 0 )
    {
        /* if the mailbox service could not be sent (or stored), the response will be
           stored in the variable pEoeSendStored and will be sent automatically
            from the mailbox handler (EOE_ContinueInd) when the send mailbox will be read
            the next time from the master */
        pEoeSendStored = psWriteMbx;
    }

    if ( size == (u16EthernetSendSize - u16EthernetSendOffset) )
    {
        /* it was the last fragment, we can return the buffer to the memory management */
#if !_PIC18
        FREEMEM((void MBXMEM *) pEthernetSendFrame);
#endif
        /* next frame can be sent */
        bSendFramePending = FALSE;
    }
    else
    {
        /* we have to increment the offset for the next fragment to be sent */
        u16EthernetSendOffset += size;
        /* increment the fragment number */
        u8SendFragmentNo++;
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pMbx      Pointer to the free mailbox buffer

 \brief    This function is called when the next mailbox fragment can be sent.
*////////////////////////////////////////////////////////////////////////////////////////

void EOE_ContinueInd(TMBX MBXMEM * pMbx)
{
    if ( pEoeSendStored )
    {
        /* send the stored EoE service which could not be sent before */
        MBX_MailboxSendReq(pEoeSendStored, 0);
        pEoeSendStored = 0;
    }
    else if ( bSendFramePending )
    {
        /* send the next fragment of the actual frame */
        SendFragment();
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pFrame      Pointer to the Ethernet frame to be sent
 \param     frameSize  size of the Ethernet frame to be sent

 \return    0 = sending of frame started, 1 = frame could not be sent, try it later

 \brief    This function is called from the application to sent an Ethernet frame
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 EOE_SendFrameReq(UINT8 MBXMEM * pFrame, UINT16 frameSize)
{
    if ( !bSendFramePending && nAlStatus != STATE_INIT )
    {
        /* no Ethernet is sent yet and the slave is at least in PRE-OP, 
           so we could sent the requested frame */
        DISABLE_MBX_INT;
        /* Ethernet frame is to be sent */
        bSendFramePending         = TRUE;
        /* store the size of the Ethernet frame to be sent */
        u16EthernetSendSize         = frameSize;
        /* store the buffer of the Ethernet frame to be sent */
        pEthernetSendFrame         = pFrame;
        /* we start with the first fragment */
        u16EthernetSendOffset    = 0;
        u8SendFragmentNo            = 0;

        SendFragment();    

        ENABLE_MBX_INT;
    }
    else
        /* frame could not be sent, try it later */
        return 1;
    
    return 0;
}

/** @} */

#endif /* EOE_SUPPORTED */

