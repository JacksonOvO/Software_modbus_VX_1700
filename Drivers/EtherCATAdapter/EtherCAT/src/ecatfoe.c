/** 
\defgroup ecatfoe ecatfoe.c: FoE (File Access over EtherCAT) functions
\brief This file contains the FoE mailbox interface\n
\brief Changes to version V4.11:\n
\brief V4.40 FOE1: correct FoE busy values
\brief V4.40 MBX2: HW_CopyToSendMailbox merge to a generic function (new: MBX_CopyToSendMailbox)
\brief Changes to version V4.10:\n
\brief V4.11 FOE 1 fixed a problem with a hughe FOE_MADATA define\n 
\brief V4.11 FOE 2 u16PacketNo is now a 32bit variable (u32PacketNo) to conform with the spec\n 
\brief Changes to version V4.00:\n
\brief V4.10 FOE 1-3 when downloading the firmware the FoE state machine was not set to FOE_READY
\brief               when the last data segment was downloaded so that the next FoE service failed\n 
\brief Changes to version V3.20:\n
\brief V4.00 FOE 1 - if a FoE Error service is received it should not be acknowledged\n 
\brief V4.00 FOE 2 - if a FoE service response could not be sent because the mailbox is full
\brief               it has to be re-transmit otherwise the response get lost

\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup ecatfoe    
\file ecatfoe.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#if FOE_SUPPORTED

#define    _ECATFOE_ 1
#include "ecatfoe.h"
#undef    _ECATFOE_
#define    _ECATFOE_ 0

#if BOOTSTRAPMODE_SUPPORTED
#include "bootmode.h"
#endif
#include "ecatslv.h"
#include "mailbox.h"
#include "foeappl.h"

/*-----------------------------------------------------------------------------------------
------  
------    functions
------    
-----------------------------------------------------------------------------------------*/

/**
\addtogroup ecatfoe
@{
*/

#endif
#if FOE_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function intializes the FoE Interface.
*////////////////////////////////////////////////////////////////////////////////////////

void FOE_Init(void)
{
    /* no file transmission sequence is running */
    u16FileAccessState    = FOE_READY;
    /* initialize the expected packet number */
    u32PacketNo = 0;
    pFoeSendStored = NULL;
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pFoeInd      Pointer to the received mailbox data from the master.

 \return    result of the operation (0 (success) or mailbox error code (MBXERR_.... defined in
            mailbox.h))

 \brief    This function is called when a FoE (File Access over EtherCAT) service is received from 
             the master.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 FOE_ServiceInd(TFOEMBX MBXMEM * pFoeInd)
{
    /* initialize the result of the service checking */
    UINT16 nextState = ECAT_FOE_ERRCODE_ILLEGAL;
    /* dataSize contains the size of the file data */
    UINT16 dataSize = pFoeInd->MbxHeader.Word[MBX_OFFS_LENGTH] - SIZEOF(TFOEHEADER);

    /* it has to be checked if the mailbox protocol is correct, the sent mailbox data length has to 
       great enough for the service haeder of the FoE service */
    if ( pFoeInd->MbxHeader.Word[MBX_OFFS_LENGTH] < SIZEOF(TFOEHEADER) )
        return MBXERR_SIZETOOSHORT;

    switch ( SWAPWORD(pFoeInd->FoeHeader.OpMode) )
    {
    case ECAT_FOE_OPMODE_RRQ:
        /* file read is requested */
        if ( u16FileAccessState == FOE_READY )
        {
            /* last FoE sequence was finished, call application function */
            nextState = FOE_Read(pFoeInd->Data, dataSize, pFoeInd->Data, SWAPDWORD(pFoeInd->FoeHeader.Cmd.Password));
            /* the first data packet shall be sent */
            u32PacketNo    = 1;
            /* u32LastFileOffset contains the offset of the file which is sent now */
            u32LastFileOffset = 0;
            /* u32FileOffset contains the offset of the file which shall be sent when the next FoE ACK is received */
            u32FileOffset = nextState;
        }            
        break;

    case ECAT_FOE_OPMODE_WRQ:
        /* file write is requested */
        if ( u16FileAccessState == FOE_READY )
        {
            /* last FoE sequence was finished, call application function */
            nextState = FOE_Write(pFoeInd->Data, dataSize, SWAPDWORD(pFoeInd->FoeHeader.Cmd.Password));
            if ( nextState == 0 )
            {
                /* checking was successful, sent a FoE Ack service */
                nextState = FOE_ACK;
            }
            /* initialize the packet number */
            u32PacketNo    = 0;
        }
        break;

    case ECAT_FOE_OPMODE_DATA:
        /* file data is recievd */
        if ( u16FileAccessState == FOE_WAIT_FOR_DATA 
          || u16FileAccessState == FOE_WAIT_FOR_LAST_DATA )
        {
            /* we are waiting for file data, service is correct */
            if ( SWAPDWORD(pFoeInd->FoeHeader.Cmd.PacketNo) == u32PacketNo )
            {
                /* the packet number is correct, call application function to store the file data */
                nextState = FOE_Data(pFoeInd->Data, dataSize);
                if ( nextState == 0 )
                {
                    /* checking was successful, sent a FoE Ack service */
                    nextState = FOE_ACK;
                }
            }
            else
                nextState = ECAT_FOE_ERRCODE_PACKENO;
        }
        break;

    case ECAT_FOE_OPMODE_ACK:
        /* acknowledge is recievd, next file part can be sent */
        if ( u16FileAccessState == FOE_WAIT_FOR_ACK )
        {
            /* we are waiting for an acknowledge, service is correct, call the application function
               to get the next part of the file */
            nextState = FOE_Ack( u32FileOffset, pFoeInd->Data );
            /* u32LastFileOffset contains the offset of the file which is sent now */
            u32LastFileOffset = u32FileOffset;
            /* u32FileOffset contains the offset of the file which shall be sent when the next FoE ACK is received */
            u32FileOffset += nextState;
            /* increment the packet number */
            u32PacketNo++;
        }
        else if ( u16FileAccessState == FOE_WAIT_FOR_LAST_ACK )
        {
            /* we were waiting for the last acknowledge, now the sequence is finished */
            nextState = FOE_FINISHED_NOACK;
        }
        break;

    case ECAT_FOE_OPMODE_ERR:
        /* a FoE Error service is recievd */
        if ( u16FileAccessState != FOE_READY )
        {
            /* a file transmission sequence is active, inform the application, that this sequence
               was stopped */
            FOE_Error( SWAPDWORD(pFoeInd->FoeHeader.Cmd.ErrorCode) );        
            nextState = FOE_FINISHED;
        }
        break;

    case ECAT_FOE_OPMODE_BUSY:
        /* a FoE Busy service is recievd */
        if ( u16FileAccessState == FOE_WAIT_FOR_ACK 
          || u16FileAccessState == FOE_WAIT_FOR_LAST_ACK )
        {
            /* we are waiting for an acknowledge, service is correct, call the application function
               to resend the last part of the file */
            nextState = FOE_Busy( SWAPWORD(pFoeInd->FoeHeader.Cmd.Busy.Done), u32LastFileOffset, pFoeInd->Data );
        }
        break;

    }

    if ( nextState <= FOE_MAXDATA )
    {
        /* we send DATA and wait for ACK */
        UINT32 d = u32PacketNo;

        /* store the OpMode in the mailbox buffer */
        pFoeInd->FoeHeader.OpMode                        = SWAPWORD(ECAT_FOE_OPMODE_DATA);
        /* store the packet number in the mailbox buffer */
        pFoeInd->FoeHeader.Cmd.PacketNo                = SWAPDWORD(d);
        /* store the size of the mailbox data in the mailbox buffer */
        pFoeInd->MbxHeader.Word[MBX_OFFS_LENGTH]    = SIZEOF(TFOEHEADER) + nextState;

        if ( nextState == u16SendMbxSize-SIZEOF(TFOEHEADER)-SIZEOF(UMBXHEADER) )
        {
            /* packets still following, we wait for an ACK */
            u16FileAccessState = FOE_WAIT_FOR_ACK;
        }
        else
        {
            /* it was the last Packet, we wait for the last ACK */
            u16FileAccessState = FOE_WAIT_FOR_LAST_ACK;
        }
    }
/*ECATCHANGE_START(V4.40) FOE1*/
    else if ( nextState <= FOE_MAXBUSY )
/*ECATCHANGE_END(V4.40) FOE1*/
    {
        /* we are still storing the recieved file data (in flash for example) and 
           send BUSY and wait for the DATA to be sent again */
        /* store the OpMode in the mailbox buffer */
        pFoeInd->FoeHeader.OpMode                        = SWAPWORD(ECAT_FOE_OPMODE_BUSY);
        /* store the information how much progress we made until we can receive file data again */
/*ECATCHANGE_START(V4.40) FOE1*/
        pFoeInd->FoeHeader.Cmd.Busy.Done            = SWAPWORD(nextState-FOE_MAXBUSY);
/*ECATCHANGE_END(V4.40) FOE1*/
        pFoeInd->FoeHeader.Cmd.Busy.Entire            = 0;
        /* store the size of the mailbox data in the mailbox buffer */
        pFoeInd->MbxHeader.Word[MBX_OFFS_LENGTH]    = SIZEOF(TFOEHEADER);
    }
    else if ( nextState == FOE_ACK || nextState == FOE_ACKFINISHED )
    {
        /* we send ACK and wait for DATA 
            the next file data is expectzed with an incremented packet number, but
            we have to acknowledge the old packet first */
        UINT32 d = u32PacketNo++;
        /* store the OpMode in the mailbox buffer */
        pFoeInd->FoeHeader.OpMode                        = SWAPWORD(ECAT_FOE_OPMODE_ACK);
        /* store the packet number in the mailbox buffer */
        pFoeInd->FoeHeader.Cmd.PacketNo                = SWAPDWORD(d);
        /* store the size of the mailbox data in the mailbox buffer */
        pFoeInd->MbxHeader.Word[MBX_OFFS_LENGTH]    = SIZEOF(TFOEHEADER);

        /* we wait for the next data part */
        if ( nextState == FOE_ACK )
            /* we wait for the next data part */
            u16FileAccessState = FOE_WAIT_FOR_DATA;
        else
            /* the last data part was received */
            u16FileAccessState = FOE_READY;
    }
    else if ( nextState < FOE_ERROR )
    {
        /* the file transmission sequence is finished, we have to send nothing */
        u16FileAccessState = FOE_READY;

        return 0;
    }
    else
    {
        /* we send an ERROR service */
        UINT32 d = nextState & 0x7FFF;
        UINT8 b = 0;

        /* store the OpMode in the mailbox buffer */
        pFoeInd->FoeHeader.OpMode                    = SWAPWORD(ECAT_FOE_OPMODE_ERR);
        /* store the ErrorCode in the mailbox buffer */
        pFoeInd->FoeHeader.Cmd.ErrorCode            = SWAPDWORD(d);
        /* store the size of the mailbox data in the mailbox buffer */
        pFoeInd->MbxHeader.Word[MBX_OFFS_LENGTH]    = SIZEOF(TFOEHEADER);
        /* Error Text is returned in pFoeInd->Data */
        while (b < 32)
        {
            if ( ((UINT8 MBXMEM *) pFoeInd->Data)[b] == 0 )
                break;
            b++;
        }
        if ( b < 32 )
        {
            pFoeInd->MbxHeader.Word[MBX_OFFS_LENGTH]    += b+1;
        }

        /* the file transmission sequence is finished */
        u16FileAccessState = FOE_READY;
    }

#if BOOTSTRAPMODE_SUPPORTED
    if ( bBootMode )
    {
        /* in BOOT mode the mailbox buffer is not sent via the mailbox functions
           because only FoE is allowed in BOOT mode, so we have to include the
            mailbox data link layer counter */
        pFoeInd->MbxHeader.Byte[MBX_OFFS_COUNTER] &= ~MBX_MASK_COUNTER;
        if ( (u8MbxReadCounter & 0x07) == 0 )
            /* counter 0 is not allowed if mailbox data link layer is supported */
            u8MbxReadCounter = 1;
        /* store the counter in the mailbox header */
        pFoeInd->MbxHeader.Byte[MBX_OFFS_COUNTER] |= u8MbxReadCounter << MBX_SHIFT_COUNTER;
        /* increment the counter for the next service */
          u8MbxReadCounter++;
        /* call the function to send the mailbox service directly,
           in BOOT mode we can be sure that the send mailbox is empty
           because no parallel services are allowed */
/*ECATCHANGE_START(V4.40) MBX2*/
        MBX_CopyToSendMailbox((TMBX MBXMEM *) pFoeInd);
/*ECATCHANGE_END(V4.40) MBX2*/
    }
    else
#endif
    {
        if ( MBX_MailboxSendReq((TMBX MBXMEM *) pFoeInd, FOE_SERVICE) != 0 )
        {
            /* if the mailbox service could not be sent (or stored), the response will be
               stored in the variable pFoeSendStored and will be sent automatically
                from the mailbox handler (FOE_ContinueInd) when the send mailbox will be read
                the next time from the master */
            pFoeSendStored = (TMBX MBXMEM *) pFoeInd;
        }
    }

    return 0;
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pMbx      Pointer to the free mailbox buffer

 \brief    This function is called when the next mailbox fragment can be sent.
*////////////////////////////////////////////////////////////////////////////////////////

void FOE_ContinueInd(TMBX MBXMEM * pMbx)
{
    if ( pFoeSendStored )
    {
        /* send the stored FoE service which could not be sent before */
        MBX_MailboxSendReq(pFoeSendStored, 0);
        pFoeSendStored = 0;
    }
}

#endif // FOE_SUPPORTED
/** @} */
