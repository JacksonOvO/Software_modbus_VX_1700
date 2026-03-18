/** 
\defgroup mailbox mailbox.c: Mailbox functions
\brief Changes to version V4.11:\n
\brief V4.40 MBX8: Handle pending mailbox data even if mailbox queue is enabled
\brief V4.40 MBX7: Reset SyncManger 1 Repeat Acknowledge bit if local variable is reset
\brief V4.40 EMCY2: Send queued emergency messages
\brief V4.40 BOOT2: Support only FoE in Bootstrap state
\brief V4.40 MBX5: Prevent multiple free buffer
\brief V4.40 MBX6: change return value if no mailbox buiffer is available
\brief Changes to version V4.08:\n
\brief V4.11 MBX 1: free some dynamic memory to avoid memoryleakys in the mailboxqueue\n
\brief Changes to version V4.07:\n
\brief V4.10 MBX 1: check Mailbox messagebuffer and print emergency messages 
\brief                during statechange Init -> PreOP\n    
\brief Changes to version V4.07:\n
\brief V4.08 MBX 1: The mailbox queue was added (switch MAILBOX_QUEUE), if the
\brief              mailbox should be handled in the ESC-Interrupt Service Routine
\brief              the defines ENTER_MBX_CRITICAL and LEAVE_MBX_CRITICAL could be used
\brief              to disable the interrupts or change the priority\n
\brief V4.08 AOE 1:    AoE was added\n
\brief Changes to version V4.06:\n
\brief V4.07 ECAT 1: The sources for SPI and MCI were merged (in ecat_def.h 
\brief                    set the switch MCI_HW to 1 when using the MCI,
\brief                    set the switch SPI_HW to 1 when using the SPI\n
\brief Changes to version V3.20:\n

\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup mailbox    
\file    mailbox.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*
\brief Description of the mailbox buffer handling (MAILBOX_QUEUE = 0):\n
\brief There are two mailbox buffer for sending and receiving mailbox services.\n
\brief Normal operation:\n
\brief When starting the mailbox handler psWriteMbx contains mailbox buffer 1,\n
\brief psReadMbx, psRepeatMbx and psStoreMbx are 0.\n
\brief In this state a repeat request would be ignored because there was no service sent yet.\n
\brief When the first mailbox service is sent (in MBX_CopyToSendMailbox), psWriteMbx gets mailbox buffer 2\n
\brief and psReadMbx gets the sent mailbox buffer 1, psRepeatMbx and psStoreMbx are still 0.\n
\brief When the first mailbox service was read from the master, the sent mailbox buffer 1 is stored\n
\brief in psRepeatMbx (in MBX_MailboxReadInd).\n
\brief After that psReadMbx gets always the actual sent mailbox buffer, psWriteMbx is set to 0 (another\n
\brief received mailbox service from the master will not be handled until the sent mailbox service was read\n
\brief and MBX_MailboxReadInd was called).\n
\brief When the mailbox service is read, psWriteMbx gets the Buffer of psRepeatMbx and psRepeatMbx gets the \n
\brief buffer of psReadMbx.\n
\brief Repeat Request from the master:\n
\brief When a Repeat from the master is requested (MBX_MailboxRepeatReq), there are three different possibilities:\n
\brief 1. no mailbox service was sent since the mailbox handler was started (psRepeatMbx = 0): nothing to do\n
\brief 2. the acknowledge of the last sent mailbox service was received (in MBX_MailboxReadInd) (bSendMbxIsFull = 0):\n
\brief    the last sent mailbox service (psRepeatMbx) will be sent again (in MBX_CopyToSendMailbox) and stored in psReadMbx,\n
\brief    psRepeatMbx will be set to 0\n
\brief 3. the acknowledge of the last sent mailbox service was not received (psReadMbx and psRepeatMbx contain different buffers,\n
\brief    psReadMbx is still in the mailbox (because MBX_MailboxReadInd is not called yet, bSendMbxIsFull = 1): \n
\brief    psReadMbx will be deleted in the mailbox (call of HW_DisableSyncManChannel and HW_EnableSyncManChannel) and\n
\brief    stored in psStoreMbx, psRepeatMbx will be sent again (in MBX_CopyToSendMailbox) and stored in psReadMbx,\n
\brief    psRepeatMbx will be set to 0.\n
\brief    When the repeated mailbox service was sent (call of MBX_MailboxReadInd), psReadMbx will be stored in psRepeatMbx\n
\brief    and psStoreMbx will be sent (in MBX_CopyToSendMailbox) and stored in psReadMbx, psStoreMbx will be set to 0.\n

\brief Description of the mailbox buffer handling (MAILBOX_QUEUE = 1):\n
\brief There are two mailbox buffer for sending and receiving mailbox services.\n
\brief Normal operation (psWriteMbx is only used for local storage):\n
\brief When starting the mailbox handler psReadMbx, psRepeatMbx and psStoreMbx are 0.\n
\brief In this state a repeat request would be ignored because there was no service sent yet.\n
\brief When a mailbox service is received from the master (in MBX_CheckAndCopyMailbox) a mailbox buffer\n
\brief will be get with APPL_AllocMailboxBuffer and the corresponding protocol service function will\n
\brief be called (in MBX_WriteMailboxInd). This buffer shall be used for the protocol service response.\n
\brief When the first mailbox service is sent (in MBX_CopyToSendMailbox), psReadMbx gets the sent mailbox buffer,\n
\brief psRepeatMbx and psStoreMbx are still 0.\n
\brief When the first mailbox service was read from the master, the sent mailbox buffer (psReadMbx) is stored\n
\brief in psRepeatMbx (in MBX_MailboxReadInd).\n
\brief After that psReadMbx gets always the actual sent mailbox buffer (in MBX_CopyToSendMailbox)\n
\brief When the mailbox service is read, psRepeatMbx is returned (with APPL_FreeMailboxBuffer) and psRepeatMbx gets the \n
\brief buffer of psReadMbx.\n
\brief Repeat Request from the master:\n
\brief When a Repeat from the master is requested (MBX_MailboxRepeatReq), there are three different possibilities:\n
\brief 1. no mailbox service was sent since the mailbox handler was started (psRepeatMbx = 0): nothing to do\n
\brief 2. the acknowledge of the last sent mailbox service was received (in MBX_MailboxReadInd) (bSendMbxIsFull = 0):\n
\brief    the last sent mailbox service (psRepeatMbx) will be sent again (in MBX_CopyToSendMailbox) and stored in psReadMbx,\n
\brief    psRepeatMbx will be set to 0\n
\brief 3. the acknowledge of the last sent mailbox service was not received (psReadMbx and psRepeatMbx contain different buffers,\n
\brief    psReadMbx is still in the mailbox (because MBX_MailboxReadInd is not called yet, bSendMbxIsFull = 1): \n
\brief    psReadMbx will be deleted in the mailbox (call of HW_DisableSyncManChannel and HW_EnableSyncManChannel) and\n
\brief    stored in psStoreMbx, psRepeatMbx will be sent again (in MBX_CopyToSendMailbox) and stored in psReadMbx,\n
\brief    psRepeatMbx will be set to 0.\n
\brief    When the repeated mailbox service was sent (call of MBX_MailboxReadInd), psReadMbx will be stored in psRepeatMbx\n
\brief    and psStoreMbx will be sent (in MBX_CopyToSendMailbox) and stored in psReadMbx, psStoreMbx will be set to 0.\n
*/

/*---------------------------------------------------------------------------------------
------    
------    Includes
------ 
---------------------------------------------------------------------------------------*/

#include "ecat_def.h"


#define    _MAILBOX_    1
#include "mailbox.h"
#undef _MAILBOX_
#define    _MAILBOX_    0
#if SOE_SUPPORTED
/* ECATCHANGE_START(V4.40) SOE1*/
#include "ecatsoe.h"
/* ECATCHANGE_END(V4.40) SOE1*/
#endif
#if AOE_SUPPORTED
#include "ecataoe.h"
#endif
#if COE_SUPPORTED
#include "ecatcoe.h"
#endif
#if EOE_SUPPORTED
#include "ecateoe.h"
#endif
#if FOE_SUPPORTED
#include "ecatfoe.h"
#endif
#if EMERGENCY_SUPPORTED
#include "emcy.h"
#endif

/*--------------------------------------------------------------------------------------
------    
------    internal Types and Defines
------    
--------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------------------
------    
------    internal Variables
------    
--------------------------------------------------------------------------------------*/


/*--------------------------------------------------------------------------------------
------  
------    internal functions
------    
--------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------
------  
------    functions
------    
---------------------------------------------------------------------------------------*/

/**
\addtogroup mailbox
@{
*/


#if MAILBOX_QUEUE
///////////////////////////////////////////////////////////////////////////////////////////
//
//    PutInMbxQueue
//

UINT8 PutInMbxQueue(TMBX MBXMEM * pMbx, TMBXQUEUE MBXMEM * pQueue)
{
    UINT16 lastInQueue;
    ENTER_MBX_CRITICAL;


    lastInQueue = pQueue->lastInQueue+1;
    if (lastInQueue == pQueue->maxQueueSize)
    {
        // Umbruch der Queue
        lastInQueue = 0;
    }

    if (pQueue->firstInQueue == lastInQueue)
    {
        // Ueberlauf der Queue -> letztes Element wieder herausnehmen
        LEAVE_MBX_CRITICAL;
        /* ECATCHANGE_START(V4.40) MBX6*/
        return MBXERR_NOMOREMEMORY;
        /* ECATCHANGE_END(V4.40) MBX6*/
    }

    pQueue->queue[pQueue->lastInQueue] = pMbx;
    pQueue->lastInQueue = lastInQueue;

    LEAVE_MBX_CRITICAL;

    return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////
//
//    GetOutOfMbxQueue
//

TMBX MBXMEM * GetOutOfMbxQueue(TMBXQUEUE MBXMEM * pQueue)
{
    TMBX MBXMEM * pMbx;
    ENTER_MBX_CRITICAL;

    if (pQueue->firstInQueue != pQueue->lastInQueue)
    {
        // Queue ist nicht leer
        UINT16 firstInQueue = pQueue->firstInQueue;
        pMbx = pQueue->queue[firstInQueue++];
        pQueue->firstInQueue = firstInQueue;
        if (pQueue->firstInQueue == pQueue->maxQueueSize)
        {
            // Umbruch der Queue
            pQueue->firstInQueue = 0;
        }
    }
    else
        pMbx = 0;


    LEAVE_MBX_CRITICAL;

    return pMbx;
}

#endif // MAILBOX_QUEUE
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    This function intializes the Mailbox Interface.
*////////////////////////////////////////////////////////////////////////////////////////

void MBX_Init(void)
{
    u16ReceiveMbxSize = MIN_MBX_SIZE;
    u16SendMbxSize = MAX_MBX_SIZE;
    u16EscAddrReceiveMbx = MIN_MBX_WRITE_ADDRESS;
    u16EscAddrSendMbx = MIN_MBX_READ_ADDRESS;

#if MAILBOX_QUEUE
    sMbxReceiveQueue.firstInQueue    = 0;
    sMbxReceiveQueue.lastInQueue     = 0;
    sMbxReceiveQueue.maxQueueSize = MAX_MBX_QUEUE_SIZE;
    sMbxSendQueue.firstInQueue        = 0;
    sMbxSendQueue.lastInQueue         = 0;
    sMbxSendQueue.maxQueueSize     = MAX_MBX_QUEUE_SIZE;
    psWriteMbx  = NULL;
#else // MAILBOX_QUEUE
    psWriteMbx = &asMbx[0];
#endif // MAILBOX_QUEUE

    psRepeatMbx = NULL;
    psReadMbx    = NULL;
    psStoreMbx    = NULL;

    bMbxRepeatToggle    = FALSE;
/* ECATCHANGE_START(V4.40) MBX7*/
    /*Reset Repeat acknowledge bit of SyncManager1 (0x80F bit 2)*/
#if BYTE_NOT_SUPPORTED
    {
        UINT16 TempSMReg = 0;
        HW_EscReadWord(TempSMReg,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_ECATENABLE));
        TempSMReg = SWAPWORD(TempSMReg & ~0x0200);
        HW_EscWriteWord(TempSMReg,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
    }
#else
    {
        UINT8 sm1Activate = 0;
        HW_EscReadByte(sm1Activate,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
        sm1Activate &= ~0x02;
        HW_EscWriteByte(sm1Activate,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
    }
#endif
/* ECATCHANGE_END(V4.40) MBX7*/
    bMbxRunning = FALSE;
    bSendMbxIsFull = FALSE;
    bReceiveMbxIsLocked = FALSE;
    u8MailboxSendReqStored    = 0;
    u8MbxWriteCounter = 0;
    u8MbxReadCounter    = 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function includes the state transtion from INIT to
 \brief    PRE-OPERATIONAL in the EtherCAT Slave corresponding to 
 \brief  local management service Start Mailbox Handler
 \brief  it is checked if the mailbox areas overlaps each other
 \brief  and the Sync Manager channels 0 and 1 are enabled
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 MBX_StartMailboxHandler(void)
{
    /* get address of the receive mailbox sync manager */
    TSYNCMAN ESCMEM * pSyncMan = HW_GetSyncMan(MAILBOX_WRITE);//读取主站配置的邮箱的信息
       // pSyncMan_Length = ( (UINT16)(pSyncMan->Length[0]))| (((UINT16)(pSyncMan->Length[1])<<8) );
    //pSyncMan_PhysicalStartAddress = ( (UINT16)(pSyncMan->PhysicalStartAddress[0]))| (((UINT16)(pSyncMan->PhysicalStartAddress[1])<<8) );
    /* store size of the receive mailbox */
    u16ReceiveMbxSize     = pSyncMan->Length;
    /* store the address of the receive mailbox */
    u16EscAddrReceiveMbx = pSyncMan->PhysicalStartAddress;

    /* get address of the send mailbox sync manager */
    pSyncMan = HW_GetSyncMan(MAILBOX_READ);
    /* store the size of the send mailbox */
    u16SendMbxSize = pSyncMan->Length;
    /* store the address of the send mailbox */
    u16EscAddrSendMbx = pSyncMan->PhysicalStartAddress;

    // HBu 02.05.06: it should be checked if there are overlaps in the sync manager areas
    if ((u16EscAddrReceiveMbx+u16ReceiveMbxSize) > u16EscAddrSendMbx && (u16EscAddrReceiveMbx < (u16EscAddrSendMbx+u16SendMbxSize)))
    {
        return ALSTATUSCODE_INVALIDMBXCFGINPREOP;
    }
    /* enable the receive mailbox sync manager channel */
    HW_EnableSyncManChannel(MAILBOX_WRITE);
    /* enable the send mailbox sync manager channel */
    HW_EnableSyncManChannel(MAILBOX_READ);
    /* mailbox handler is running */
    bMbxRunning = TRUE;

    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function includes the state transtion from 
 \brief    PRE-OPERATIONAL to INIT in the EtherCAT Slave corresponding to 
 \brief  local management service Stop Mailbox Handler
 \brief  the Sync Manager channels 0 and 1 are disabled
*////////////////////////////////////////////////////////////////////////////////////////

void MBX_StopMailboxHandler(void)
{
#if MAILBOX_QUEUE
    TMBX MBXMEM * pMbx;

#endif
    /* mailbox handler is stopped */
    bMbxRunning = FALSE;
    /* disable the receive mailbox sync manager channel */
    HW_DisableSyncManChannel(MAILBOX_WRITE);
    /* disable the send mailbox sync manager channel */
    HW_DisableSyncManChannel(MAILBOX_READ);
    /* initialize variables again */

#if MAILBOX_QUEUE
    if (psRepeatMbx != NULL)
        APPL_FreeMailboxBuffer(psRepeatMbx);

    if (psStoreMbx != NULL && psStoreMbx != psRepeatMbx)
        APPL_FreeMailboxBuffer(psStoreMbx);
/* ECATCHANGE_START(V4.40) MBX5*/
    if (psReadMbx != NULL && psReadMbx != psRepeatMbx && psReadMbx != psStoreMbx)
        APPL_FreeMailboxBuffer(psReadMbx);
#else
    psWriteMbx = &asMbx[0];
#endif

    psRepeatMbx = NULL;
    psReadMbx = NULL;
    psStoreMbx = NULL;
/* ECATCHANGE_END(V4.40) MBX5*/

    bMbxRepeatToggle    = FALSE;
    /* ECATCHANGE_START(V4.40) MBX7*/
    /*Reset Repeat acknowledge bit of SyncManager1 (0x80F bit 2)*/
#if BYTE_NOT_SUPPORTED
    {
        UINT16 TempSMReg = 0;
        HW_EscReadWord(TempSMReg,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_ECATENABLE));
        TempSMReg = SWAPWORD(TempSMReg & ~0x0200);
        HW_EscWriteWord(TempSMReg,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
    }
#else
    {
        UINT8 sm1Activate = 0;
        HW_EscReadByte(sm1Activate,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
        sm1Activate &= ~0x02;
        HW_EscWriteByte(sm1Activate,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
    }
#endif
/* ECATCHANGE_END(V4.40) MBX7*/
    bSendMbxIsFull         = FALSE;
    bReceiveMbxIsLocked = FALSE;
    u8MailboxSendReqStored    = 0;
    u8MbxWriteCounter         = 0;
    u8MbxReadCounter        = 0;

#if MAILBOX_QUEUE
    do
    {
        pMbx = GetOutOfMbxQueue(&sMbxReceiveQueue);
        if (pMbx)
            APPL_FreeMailboxBuffer(pMbx);
    } while (pMbx != NULL);
    do
    {
        pMbx = GetOutOfMbxQueue(&sMbxSendQueue);
        if (pMbx)
            APPL_FreeMailboxBuffer(pMbx);
    } while (pMbx != NULL);
#endif

#if EMERGENCY_SUPPORTED
    EMCY_Init();
#endif
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pMbx        Pointer to the received Mailbox command from Master.
  
 \brief    The function checks the mailbox header for the requested service and calls the 
 \brief    corresponding XXXX_ServiceInd-function
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 MailboxServiceInd(TMBX MBXMEM *pMbx)
{
    UINT8 result;

#if BOOTSTRAPMODE_SUPPORTED
/* ECATCHANGE_START(V4.40) BOOT2*/
    /*only FoE is allowed in Boot mode*/
    if(bBootMode == TRUE && (MBX_TYPE_FOE != ((pMbx->MbxHeader.Byte[MBX_OFFS_TYPE] & MBX_MASK_TYPE) >> MBX_SHIFT_TYPE )))
        return MBXERR_UNSUPPORTEDPROTOCOL;
/* ECATCHANGE_END(V4.40) BOOT2*/
#endif
    
    switch ( (pMbx->MbxHeader.Byte[MBX_OFFS_TYPE] & MBX_MASK_TYPE) >> MBX_SHIFT_TYPE )
    {
#if AOE_SUPPORTED
    case MBX_TYPE_AOE:
        /* AoE datagram received */
        result = AOE_ServiceInd(pMbx);
        break;

#endif /* AOE_SUPPORTED */
#if COE_SUPPORTED
    case MBX_TYPE_COE:
        /* CoE datagram received */
        result = COE_ServiceInd((TCOEMBX MBXMEM *) pMbx);
        break;

#endif
#if SOE_SUPPORTED
    case MBX_TYPE_SOE:
        /* SoE datagram received */
        result = SOE_ServiceInd(pMbx);
        break;

#endif /* SOE_SUPPORTED */
#if EOE_SUPPORTED
    case MBX_TYPE_EOE:
        /* EoE datagram received */
        result = EOE_ServiceInd(pMbx);
        break;

#endif /* EOE_SUPPORTED */
#if FOE_SUPPORTED
    case MBX_TYPE_FOE:
        /* FoE datagram received */
        result = FOE_ServiceInd((TFOEMBX MBXMEM *) pMbx);
        break;

#endif /* FOE_SUPPORTED */
#if VOE_SUPPORTED
    case MBX_TYPE_VOE:
        /* VoE datagram received */
        result = VOE_ServiceInd((TVOEMBX MBXMEM *) pMbx);
        break;

#endif /* VOE_SUPPORTED */
    default:
        
        result = MBXERR_UNSUPPORTEDPROTOCOL;
        break;
    }
    
    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pMbx        Pointer to the received Mailbox command from Master.
  
 \brief    This function is called when the Master has written the Receive-Mailbox. 
 \brief    It will only be called if the send mailbox is empty, that a response for the
 \brief    mailbox service could be stored.
 \brief    The function checks the mailbox header for the requested service and calls the 
 \brief    corresponding XXXX_ServiceInd-function
*////////////////////////////////////////////////////////////////////////////////////////

void MBX_MailboxWriteInd(TMBX MBXMEM *pMbx)
{
    UINT8 result = 0;
    UINT8 mbxCounter = pMbx->MbxHeader.Byte[MBX_OFFS_COUNTER] >> MBX_SHIFT_COUNTER;

    /* if the mailbox datagram counter (Bit 4-6 of Byte 5 of the mailbox header) is unequal zero, 
       the master supports the mailbox data link layer,
        in that case a repeated mailbox write request will be detected, if the counter is unequal zero
        and unchanged */
    if ( mbxCounter == 0 || mbxCounter != u8MbxWriteCounter )
    {
        /* new mailbox service received */
        /* mbxCounter = 0: old EtherCAT master */
        /* new MBX service received, store the new mailbox counter */
        u8MbxWriteCounter = mbxCounter;

        {
            /* check the protocol type and call the XXXX_ServiceInd-function */    

#if MAILBOX_QUEUE
            result = PutInMbxQueue(pMbx, &sMbxReceiveQueue);
#else 
            result = MailboxServiceInd(pMbx);
#endif // else MAILBOX_QUEUE
        }

        if ( result != 0 )
        {
            /* Mailbox error response: type 0 (mailbox service protocol) */
            pMbx->MbxHeader.Word[MBX_OFFS_LENGTH]     = 4;
            pMbx->MbxHeader.Byte[MBX_OFFS_TYPE]        &= ~((UINT8) MBX_MASK_TYPE);
            pMbx->Data[0]                        = SWAPWORD(MBXSERVICE_MBXERRORCMD);
            pMbx->Data[1]                        = SWAPWORD(result);
            MBX_MailboxSendReq(pMbx, 0);
        }
    }
#if MAILBOX_QUEUE
    // the mailbox buffer has to be freed here
    else
    {
        APPL_FreeMailboxBuffer(pMbx);
    }
#endif    
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief This function is called when the Master has read the Send-Mailbox.
*////////////////////////////////////////////////////////////////////////////////////////

void MBX_MailboxReadInd(void)
{
    bSendMbxIsFull = FALSE;

    // HBu 02.05.06: the pointer psRepeatMbx is only free if there is no stored
    //               mailbox service from the last repeat 
    if ( psRepeatMbx && psStoreMbx == NULL )
    {
    /* the last sent service is not stored for repeat any longer */
#if MAILBOX_QUEUE
        APPL_FreeMailboxBuffer(psRepeatMbx);
#else
        psWriteMbx = psRepeatMbx;
#endif
    }
    
    /* the actual sent service has to be stored for repeat */    
    psRepeatMbx = psReadMbx;
    
      if ( psStoreMbx )
      {
        /* there was a buffer stored */
        MBX_CopyToSendMailbox(psStoreMbx);
        /* no more buffer to be stored any more */
        psStoreMbx = NULL;
      }
      else
#if MAILBOX_QUEUE
    {
        TMBX MBXMEM *pMbx = GetOutOfMbxQueue(&sMbxSendQueue);
        if (pMbx)
        {
            MBX_CopyToSendMailbox(pMbx);
        }
    }
/*ECATCHANGE_START(V4.40) MBX8*/
#endif // MAILBOX_QUEUE
/*ECATCHANGE_END(V4.40) MBX8*/

      if ( u8MailboxSendReqStored ) 
    {
        /* there are mailbox services stored to be sent */
/*ECATCHANGE_START(V4.40) DIAG1*/
#if EMERGENCY_SUPPORTED
/*ECATCHANGE_END(V4.40) DIAG1*/
        if ( u8MailboxSendReqStored & EMCY_SERVICE )
        {
            /* call EMCY function that will send the stored Emergency service */
            EMCY_ContinueInd(psWriteMbx);
            if (EMCY_IsQueueEmpty())
            {
                u8MailboxSendReqStored &= ~EMCY_SERVICE;            
            }
        }
        else
#endif
#if COE_SUPPORTED
        if ( u8MailboxSendReqStored & COE_SERVICE )
        {
            /* reset the flag indicating that CoE service to be sent was stored */
            u8MailboxSendReqStored &= ~COE_SERVICE;
            /* call CoE function that will send the stored CoE service */
            COE_ContinueInd(psWriteMbx);
        }
        else
#endif
#if SOE_SUPPORTED
        if ( u8MailboxSendReqStored & SOE_SERVICE )
        {
            /* reset the flag indicating that SoE service to be sent was stored */
            u8MailboxSendReqStored &= ~SOE_SERVICE;
            /* call CoE function that will send the stored SoE service */
            SOE_ContinueInd(psWriteMbx);
        }
        else
#endif
#if EOE_SUPPORTED
        if ( u8MailboxSendReqStored & EOE_SERVICE )
        {
            /* reset the flag indicating that EoE service to be sent was stored */
            u8MailboxSendReqStored &= ~EOE_SERVICE;
            /* call EoE function that will send the stored EoE service */
            EOE_ContinueInd(psWriteMbx);
        }
        else
#endif
#if FOE_SUPPORTED
        if ( u8MailboxSendReqStored & FOE_SERVICE )
        {
            /* reset the flag indicating that FoE service to be sent was stored */
            u8MailboxSendReqStored &= ~FOE_SERVICE;
            /* call FoE function that will send the stored FoE service */
            FOE_ContinueInd(psWriteMbx);
        }
        else
#endif
#if VOE_SUPPORTED
        if ( u8MailboxSendReqStored & VOE_SERVICE )
        {
            /* reset the flag indicating that VoE service to be sent was stored */
            u8MailboxSendReqStored &= ~VOE_SERVICE;
            /* call VoE function that will send the stored VoE service */
            VOE_ContinueInd(psWriteMbx);
        }
        else
#endif
        {
        }
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief This function is called if the Master has requested a resending of the last
 \brief sent mailbox
*////////////////////////////////////////////////////////////////////////////////////////

void MBX_MailboxRepeatReq(void)
{
    if (psRepeatMbx)
    {
        TMBX MBXMEM *pMbx = psRepeatMbx;
        /* send mailbox service stored for repeat */
        /* HBu 13.10.06: if a repeat request is received (again) before the previuosly repeated mailbox telegram
           was read from the master (psStoreMbx != NULL) the next mailbox telegram to be sent is still in the
            read mailbox so it has not to updated exchanged */
        ENTER_MBX_CRITICAL;

        if (bSendMbxIsFull && psStoreMbx == NULL)
        {
            UINT8 smStatus = (UINT8) SM_BUFFERWRITTEN;
            /* mailbox is full, take the buffer off */
            HW_DisableSyncManChannel(MAILBOX_READ);
            /* HBu 13.10.06: if the ESC is receiving a telegram it waits with disabling the sync manager 
                             until the telegram is completely received, so we have to wait here until
                                  the buffer is empty */
            while (smStatus & SM_BUFFERWRITTEN)
            {
/*ECATCHANGE_START(V4.40) HW0*/
                HW_EscReadByte(smStatus, (ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_SMSTATUS));
/*ECATCHANGE_END(V4.40) HW0*/
            }
            /* store the buffer to be sent next */
            psStoreMbx = psReadMbx;
            /* enable the mailbox again */
            HW_EnableSyncManChannel(MAILBOX_READ);
            /* HBu 15.02.06: flag has to be reset otherwise the mailbox service 
                             will not be copied by MBX_CopyToSendMailbox */
            bSendMbxIsFull = FALSE;
        }

        MBX_CopyToSendMailbox(pMbx);
#if MAILBOX_QUEUE
        // HBu 17.06.06: psRepeatMbx has to be set to 0, when it was repeated, otherwise it would be returned twice
        // to the empty queue (MAILBOX_QUEUE=1) or a buffer get lost, if the the next repeat request will happen before 
        // the repeated buffer was read
        psRepeatMbx = NULL;
#endif
        LEAVE_MBX_CRITICAL;
    }

    // Repeat was finished, toggle the acknowledge bit
    bMbxRepeatToggle = !bMbxRepeatToggle;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param pMbx            Pointer to a Mailbox command to be sent (read by the Master)
 \param flags            Bit 0-6:    mailbox protocol type:
                                        0x01 - emergency service
                                        0x02 - CoE service
                                        0x04 - SoE service
                                        0x80 - EoE service
                                        0x10 - AoE service
                                        0x20 - VoE service
                             Bit 7:   0 - no more fragments to be sent for the requested mailbox service
                                       1 - additional fragments to be sent for the mailbox service, the
                                            correspondig XXXX_ContinueInd-function will be called to get
                                            the next fragment

 \return    0: Success - mailbox command could be stored in the send mailbox
            1: Failed - mailbox command could not be stored in the send mailbox, the 
                            XXXX_ContinueInd service will be called when the mailbox was
                            read from the master to 

 \brief        This function puts a new Mailbox service in the Send Mailbox
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 MBX_MailboxSendReq( TMBX MBXMEM * pMbx, UINT8 flags )
{
    UINT8 result = 0;

    /* HBu 06.02.06: in INIT-state a mailbox send request shall be refused */
    if ( (nAlStatus & STATE_MASK) == STATE_INIT )
        return ERROR_INVALIDSTATE;


    ENTER_MBX_CRITICAL;
    DISABLE_MBX_INT;
    /* the counter in the mailbox header has to be incremented with every new mailbox service to be sent 
       if the mailbox data link layer is supported (software switch MAILBOX_REPEAT_SUPPORTED set)*/
    pMbx->MbxHeader.Byte[MBX_OFFS_COUNTER] &= ~MBX_MASK_COUNTER;
    /* HBu 13.02.06: Repeat-Counter was incremented too much if the mailbox service could not be sent */
    /* u8MbxCounter holds the actual counter for the mailbox header, only the values
       1-7 are allowed if the mailbox data link layer is supported  */
    if ( (u8MbxReadCounter & 0x07) == 0 )
        u8MbxReadCounter = 1;
    pMbx->MbxHeader.Byte[MBX_OFFS_COUNTER] |= u8MbxReadCounter << MBX_SHIFT_COUNTER;

    /* try to copy the mailbox command in the ESC */
    if ( MBX_CopyToSendMailbox(pMbx) != 0 )      
    {
        /* no success, send mailbox was full, set flag  */
#if MAILBOX_QUEUE
        result = PutInMbxQueue(pMbx, &sMbxSendQueue);
        if (result != 0)
            flags |= FRAGMENTS_FOLLOW;
        else
            u8MbxReadCounter++;
#else
        flags |= FRAGMENTS_FOLLOW;
        result = 1;
#endif
    }
    /* HBu 13.02.06: Repeat-Counter was incremented too much if the mailbox service could not be sent */
    else
    {
        u8MbxReadCounter++;
    }

    if ( flags & FRAGMENTS_FOLLOW )
    {
        /* store the mailbox service that the corresponding XXX_ContinueInd function will
           be called when the send mailbox will have been read by the master because there
           are mailbox commands to be sent for this service */
        u8MailboxSendReqStored |= (flags & ((UINT8) ~FRAGMENTS_FOLLOW));
    }

    ENABLE_MBX_INT;

    LEAVE_MBX_CRITICAL;

    return result;
}

/*ECATCHANGE_START(V4.40) MBX3*/
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    This function is used to check if the received mailbox command can be processed.

        Also the contents of the Receive Mailbox will be copied in the variable sMbx. 
*////////////////////////////////////////////////////////////////////////////////////////

void MBX_CheckAndCopyMailbox( void )
{
    UINT16 mbxLen;

    /* get the size of the received mailbox command and acknowledge the event*/
    HW_EscReadWord(mbxLen,u16EscAddrReceiveMbx);

    /* the size has to be swapped here, all other bytes of the mailbox service will be swapped later */
    mbxLen = SWAPWORD(mbxLen);

    /* the length of the mailbox data is in the first two bytes of the mailbox,
       so the length of the mailbox header has to be added */
    mbxLen += SIZEOF(UMBXHEADER);

    /* in this example there are only two mailbox buffers available in the firmware (one for processing and
       one to stored the last sent response for a possible repeat request), so a
       received mailbox service can only be processed if a free buffer is available */
    if ( ( bSendMbxIsFull )                /* a received mailbox service will not be processed
                                                    as long as the send mailbox is still full 
                                                    (waits to be read from the master) */
        ||( u8MailboxSendReqStored )    /* a mailbox service to be sent is still stored
                                                    so the received mailbox service will not be processed
                                                    until all stored mailbox services are sent */
        )
    {
        /* set flag that the processing of the mailbox service will be checked in the
            function MBX_Main (called from ECAT_Main) */
        bReceiveMbxIsLocked = TRUE;
    }
    else
    {
        /* received mailbox command can be processed, reset flag */ 
        bReceiveMbxIsLocked = FALSE;
        /* if the read mailbox size is too big for the buffer, set the copy size to the maximum buffer size, otherwise
           memory could be overwritten,
           the evaluation of the mailbox size will be done in the mailbox protocols called from MBX_WriteMailboxInd */
        if (mbxLen > sizeof(TMBX))
            mbxLen = sizeof(TMBX);
#if MAILBOX_QUEUE
        psWriteMbx = (TMBX MBXMEM *) APPL_AllocMailboxBuffer(SIZEOF(TMBX));
        /* if there is no more memory for mailbox buffer, the mailbox should not be read */
        if (psWriteMbx == NULL)
        {
            /* set flag that the processing of the mailbox service will be checked in the
                function MBX_Main (called from ECAT_Main) */
            bReceiveMbxIsLocked = TRUE;
            return;
        }
#endif
        /* copy the mailbox header and data except the first two bytes */
        
        HW_EscReadMbxMem((UINT8 MBXMEM *) &psWriteMbx->MbxHeader.Word[MBX_OFFS_ADDRESS],(u16EscAddrReceiveMbx+2),(mbxLen-2));
        if ( mbxLen < u16ReceiveMbxSize )
        {
#if BYTE_NOT_SUPPORTED
            VARVOLATILE UINT16 dummy = 0;

            /*Unlock the mailbox SyncManger buffer*/
            HW_EscReadWord(dummy,(u16EscAddrReceiveMbx + u16ReceiveMbxSize - 2));
#else
            VARVOLATILE UINT8 dummy = 0;

            /*Unlock the mailbox SyncManger buffer*/
            HW_EscReadByte(dummy,(u16EscAddrReceiveMbx + u16ReceiveMbxSize - 1));
#endif
        }

        /* store the mailbox data length in the buffer */
        psWriteMbx->MbxHeader.Word[MBX_OFFS_LENGTH] = mbxLen - SIZEOF(UMBXHEADER);
        /* in MBX_MailboxWriteInd the mailbox protocol will be processed */
        MBX_MailboxWriteInd( psWriteMbx );
    }
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pMbx        Pointer to the Mailbox command to be send to the master.

 \brief    This function copies data to the Send Mailbox.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 MBX_CopyToSendMailbox( TMBX MBXMEM *pMbx )
{
    UINT16 alStatus = HW_GetALEventRegister();
    alStatus = SWAPWORD(alStatus);

    if ( (alStatus & STATE_MASK) == STATE_INIT)
    {
        /* the mailbox is disabled if the slave is in the INIT state */
        return( ERROR_INVALIDSTATE );
    }


    if ( !bMbxRunning )
    {
        /* the mailbox is disabled if the slave is in the INIT state */
        return( ERROR_INVALIDSTATE );
    }

    if ( bSendMbxIsFull )
    {
        /* mailbox service cannot be sent because the send mailbox is still full */
        /* ECATCHANGE_START(V4.40) MBX6*/
        return MBXERR_NOMOREMEMORY;
        /* ECATCHANGE_END(V4.40) MBX6*/        
    }
    else
    {
        /* the variable mbxSize contains the size of the mailbox data to be sent */
        UINT16 mbxSize = pMbx->MbxHeader.Word[MBX_OFFS_LENGTH];
#if MOTOROLA_FORMAT
        /* the size has to be swapped here, all other bytes of the mailbox service were swapped before */
        pMbx->MbxHeader.Word[MBX_OFFS_LENGTH] = SWAPWORD(mbxSize);
#endif
        HW_EscWriteMbxMem((UINT8 *) pMbx, u16EscAddrSendMbx, (mbxSize + sizeof(UMBXHEADER)));

        if ( (mbxSize + sizeof(UMBXHEADER)) < u16SendMbxSize )
        {    
                // unlock the Mailbox SyncManger
#if BYTE_NOT_SUPPORTED
            UINT16 dummy = 0;
            HW_EscWriteWord(dummy,(u16EscAddrSendMbx + u16SendMbxSize - 2));
#else
            UINT8 dummy = 0;
            HW_EscWriteByte(dummy,(u16EscAddrSendMbx + u16SendMbxSize - 1));
#endif
        }

#if !MAILBOX_QUEUE
    // return buffer only if it is not zero
    if ( pMbx != psWriteMbx && psWriteMbx != 0 )
    {
        /* MBX_MailboxSendReq was called with a buffer unequal asMbx[0] or asMbx[1],
           so the mailbox response has to copied for repeat */
        MBXMEMCPY(psWriteMbx, pMbx, mbxSize + SIZEOF(UMBXHEADER));
        pMbx = psWriteMbx;
    }
#endif
        /* store last send mailbox service for a possible repeat 
            one buffer includes the last send service (psRepeatMbx), 
            the other one the actual service to be sent (psReadMbx),
            there is no buffer available for a mailbox receive service
            until the last sent buffer was read from the master 
            the exception is after the INIT2PREOP transition, in that
            case there is no last sent service (psReadMbx = 0) */
        if ( psReadMbx )
            psWriteMbx = NULL;
        else
        {
            /* only the first time after the INIT2PREOP-transition */
            psWriteMbx = &asMbx[1];
        }
        // HBu 17.06.06: psRepeatMbx was already updated in MBX_MailboxReadInd
        // psRepeatMbx = psReadMbx;
        psReadMbx = pMbx;

        /* set flag that send mailbox is full now */
        bSendMbxIsFull = TRUE;
        return 0;
    }
}
/*ECATCHANGE_END(V4.40) MBX3*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    This function is called cyclically to check if a received Mailbox service was 
             stored.
*////////////////////////////////////////////////////////////////////////////////////////

void MBX_Main(void)
{
#if MAILBOX_QUEUE
    TMBX MBXMEM *pMbx;

    do
    {
        UINT8 result = 0;

        pMbx = GetOutOfMbxQueue(&sMbxReceiveQueue);
        if ( pMbx )
            result = MailboxServiceInd(pMbx);

        if ( result != 0 )
        {
            /* Mailbox error response: type 0 (mailbox service protocol) */
            pMbx->MbxHeader.Word[MBX_OFFS_LENGTH]     = 4;
            pMbx->MbxHeader.Byte[MBX_OFFS_TYPE]        &= ~((UINT8) MBX_MASK_TYPE);
            pMbx->Data[0]                        = SWAPWORD(MBXSERVICE_MBXERRORCMD);
            pMbx->Data[1]                        = SWAPWORD(result);
            MBX_MailboxSendReq(pMbx, 0);
        }
    }
    while ( pMbx != NULL );

#endif // MAILBOX_QUEUE
    
#if EMERGENCY_SUPPORTED
/*ECATCHANGE_START(V4.40) EMCY2*/
    //dump queued emcy message if send mailbox buffer is empty
    if(bMbxRunning && !bSendMbxIsFull && !EMCY_IsQueueEmpty())
    {
        TEMCYMESSAGE EMCYMEM *pEmcy = GetOutOfSendEmcyQueue();
        EMCY_SendEmergency(pEmcy);
    }
/*ECATCHANGE_END(V4.40) EMCY2*/
#endif

      if ( bReceiveMbxIsLocked )
      {
          /* the work on the receive mailbox is locked, check if it can be unlocked (if all
             mailbox commands has been sent */
          MBX_CheckAndCopyMailbox();
      }
}

/** @} */
