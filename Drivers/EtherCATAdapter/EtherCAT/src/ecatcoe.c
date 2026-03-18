/** 
\defgroup ecatcoe ecatcoe.c: CoE (CANopen over EtherCAT) functions
\brief This file contains the CoE mailbox interface\n
\brief Changes to version V4.08:\n
\brief V4.40 SDO1: add initial value for "nSdoInfoFragmentsLeft"
\brief V4.40 MBX6: change return value if no mailbox buffer is available
\brief V4.08 MBX 1: If the switch MAILBOX_QUEUE was set, we have to put all SDO Info Responses in the Send Queue\n

\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup ecatcoe    
\file ecatcoe.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*---------------------------------------------------------------------------------------
------    
------    Includes
------ 
---------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#if COE_SUPPORTED

#define    _ECATCOE_    1
#include "ecatcoe.h"
#undef      _ECATCOE_
#define    _ECATCOE_    0

#include "sdoserv.h"

/*---------------------------------------------------------------------------------------
------    
------    internal Types and Defines
------    
---------------------------------------------------------------------------------------*/

#define    ECATCOE        0x4300
#define    ECATCOEMAX    0x02

/*---------------------------------------------------------------------------------------
------    
------    static variables 
------    
---------------------------------------------------------------------------------------*/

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
\addtogroup ecatcoe
@{
*/

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function intializes the CoE Interface.
*////////////////////////////////////////////////////////////////////////////////////////

void COE_Init(void)
{
    pCoeSendStored = 0;
#if SEGMENTED_SDO_SUPPORTED
/* ECATCHANGE_START(V4.40) SDO1*/
    nSdoInfoFragmentsLeft = 0;
/* ECATCHANGE_END(V4.40) SDO1*/
#endif
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pCoeMbx      Pointer to the received mailbox data from the master.

 \return    result of the operation (0 (success) or mailbox error code (MBXERR_.... defined in
            mailbox.h))

 \brief    This function is called when a CoE (CANopen over EtherCAT) service is received from 
             the master.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 COE_ServiceInd(TCOEMBX MBXMEM *pCoeMbx)
{
    UINT8 result = 0;
    
    switch ((pCoeMbx->CoeHeader.b[COEHEADER_COESERVICEOFFSET] & COEHEADER_COESERVICEMASK) >> COEHEADER_COESERVICESHIFT)
    {
    case COESERVICE_SDOREQUEST:
        /* SDO-Request received, call SDOS_SdoInd to process the SDO-Request
           if an existing SDO-Stack shall be used, the corresponding function
            should be called */
        result = SDOS_SdoInd( (TINITSDOMBX MBXMEM *) pCoeMbx );
        break;

    case COESERVICE_SDOINFO:
        /* SDO-Information Request received, call SDOS_SdoInfoInd to process the SDO-Request */
        result = SDOS_SdoInfoInd( (TSDOINFORMATION MBXMEM *) pCoeMbx );
#if MAILBOX_QUEUE
        while (result == NOERROR_INWORK)
        {
            pCoeMbx = (TCOEMBX MBXMEM *) APPL_AllocMailboxBuffer(SIZEOF(TMBX));
            if (pCoeMbx)
            {
                /* copy the stored SDO-Info-Header in the request */
                MBXMEMCPY(pCoeMbx, aSdoInfoHeader, SIZEOF(aSdoInfoHeader));
                /* call SDOS_SdoInfoInd to generate and send the next fragment */
                result = SDOS_SdoInfoInd( (TSDOINFORMATION MBXMEM *) pCoeMbx );
            }
            else
            {
#if SEGMENTED_SDO_SUPPORTED
                nSdoInfoFragmentsLeft = 0;
#endif
/* ECATCHANGE_START(V4.40) MBX6*/
                return MBXERR_NOMOREMEMORY;
/* ECATCHANGE_END(V4.40) MBX6*/
            }
        } 
#endif
        break;

    case COESERVICE_EMERGENCY:        
    case COESERVICE_SDORESPONSE:
    case COESERVICE_TXPDO:            
    case COESERVICE_RXPDO:            
    case COESERVICE_TXPDOREMREQ:
    case COESERVICE_RXPDOREMREQ:
        /* these CoE services are not supported yet */
        result = MBXERR_SERVICENOTSUPPORTED;
        break;

    default:
        result = MBXERR_INVALIDHEADER;
        break;
    }        
    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pMbx      Pointer to the free mailbox to sent.

 \brief    This function is called when a CoE service to be sent is stored and can
 \brief  be put in the send mailbox.
*////////////////////////////////////////////////////////////////////////////////////////

void COE_ContinueInd(TMBX MBXMEM * pMbx)
{
    if (pCoeSendStored)
    {
        /* send the stored CoE service which could not be sent before */
        MBX_MailboxSendReq(pCoeSendStored, 0);
        pCoeSendStored = 0;
    }
    else
    {
        /* send the next fragment of the last CoE service (only for SDO-Information possible) */
#if MAILBOX_QUEUE
        /* in mailbox queue mode pMbx is always 0, so a mailbox buffer shall be get */
        pMbx = (TMBX MBXMEM *) APPL_AllocMailboxBuffer(SIZEOF(TMBX));
        /* it shall be checked if a valid pointer was returned */
        if ( pMbx != NULL )
#endif
        {
            /* copy the stored SDO-Info-Header in the request */
            MBXMEMCPY(pMbx, aSdoInfoHeader, SIZEOF(aSdoInfoHeader));
            /* call SDOS_SdoInfoInd to generate and send the next fragment */
            SDOS_SdoInfoInd( (TSDOINFORMATION MBXMEM *) pMbx );
        }
    }
}

/** @} */

#endif /* COE_SUPPORTED */

