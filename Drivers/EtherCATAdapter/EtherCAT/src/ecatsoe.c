/** 
\defgroup ecatsoe ecatsoe.c SoE (Servo Profile over EtherCAT) functions
\brief This file shows a short example for SoE\n
\brief Changes to version V3.00:\n
\brief V4.40 MBX6: Change retunr value if no mailbox buffer is available
\brief V4.40 SOE1: adapt code to mailbox structure changes 

\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup ecatsoe    
\file ecatsoe.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*---------------------------------------------------------------------------------------
------    
------    Includes
------ 
---------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#if SOE_SUPPORTED

#include "ecatsoe.h"
/* ECATCHANGE_START(V4.40) SOE1*/
#if EMERGENCY_SUPPORTED
#include "emcy.h"
#endif
/* ECATCHANGE_END(V4.40) SOE1*/

//---------------------------------------------------------------------------------------

/*---------------------------------------------------------------------------------------
------  
------    Functions
------    
---------------------------------------------------------------------------------------*/

/**
\addtogroup ecatsoe
@{
*/
#endif


#if SOE_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pReceiveMbx      Pointer to the received mailbox data from the master.

 \brief    This function is called when a CANopen over EtherCAT service is received from 
             the master.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 SOE_ServiceInd(TMBX MBXMEM *pReceiveMbx)
{
    UINT8 result = 0;
    TSOEMBX MBXMEM *pSoeMbx = (TSOEMBX MBXMEM *) pReceiveMbx;
/* ECATCHANGE_START(V4.40) SOE1*/    
    switch (pSoeMbx->SoeHeader.Flags.Word & SOEFLAGS_OPCODE)
/* ECATCHANGE_END(V4.40) SOE1*/
    {
    case ECAT_SOE_OPCODE_RRQ:        
        SOE_ReadInd( pSoeMbx );
        break;

    case ECAT_SOE_OPCODE_WRQ:        
        SOE_WriteInd( pSoeMbx );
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

 \brief    This function is called when the next mailbox fragment can be stored the ESC.
*////////////////////////////////////////////////////////////////////////////////////////

void SOE_ContinueInd(TMBX MBXMEM * pMbx)
{
    TSOEMBX MBXMEM *pSoeMbx = (TSOEMBX MBXMEM *) pMbx;
    
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pSoeMbx    Pointer to the received mailbox data from the master.

 \return    Indicates if an error occured while the operation ( good = 0 ).

 \brief    This function is called when a SDO request service
            is received from the master and calls depending from
            the command the concerning function.
*////////////////////////////////////////////////////////////////////////////////////////

void SOE_ReadInd(TSOEMBX MBXMEM *pSoeMbx)
{
    UINT32 data=0x12345678;
/* ECATCHANGE_START(V4.40) SOE1*/
    pSoeMbx->SoeHeader.Flags.Word &= ~SOEFLAGS_OPCODE;
    pSoeMbx->SoeHeader.Flags.Word |= ECAT_SOE_OPCODE_RRS;
    MBXMEMCPY( ( UINT8 MBXMEM * ) &pSoeMbx->Data[0], ( UINT8 MBXMEM * ) &data, SIZEOF( data ) );
    pSoeMbx->MbxHeader.Word[MBX_OFFS_LENGTH]     = SIZEOF( TSOEHEADER ) + SIZEOF(data);

    MBX_MailboxSendReq( (TMBX MBXMEM *) pSoeMbx, SOE_SERVICE);
/* ECATCHANGE_END(V4.40)  SOE1*/
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pSoeMbx    Pointer to the received mailbox data from the master.

 \return    Indicates if an error occured while the operation ( good = 0 ).

 \brief    This function is called when a SDO request service
            is received from the master and calls depending from
            the command the concerning function.
*////////////////////////////////////////////////////////////////////////////////////////

void SOE_WriteInd(TSOEMBX MBXMEM *pSoeMbx)
{
    UINT16 dataLen;
    UINT16 errorCode = 0; 

/* ECATCHANGE_START(V4.40) SOE1*/
    dataLen     = pSoeMbx->MbxHeader.Word[MBX_OFFS_LENGTH] - SIZEOF(TSOEHEADER);

    pSoeMbx->SoeHeader.Flags.Word &= ~SOEFLAGS_OPCODE;
    pSoeMbx->SoeHeader.Flags.Word |= ECAT_SOE_OPCODE_WRS;
    pSoeMbx->MbxHeader.Word[MBX_OFFS_LENGTH] = SIZEOF(TSOEHEADER);
/* ECATCHANGE_END(V4.40) SOE1*/
    if ( dataLen < SIZEOF(UINT32) )
        errorCode = 0x7002; 
    else if ( dataLen > SIZEOF(UINT32) )
        errorCode = 0x7003; 
    if ( errorCode != 0 )
    {
/* ECATCHANGE_START(V4.40) SOE1*/
        pSoeMbx->SoeHeader.Flags.Word |= SOEFLAGS_ERROR;
        pSoeMbx->MbxHeader.Word[MBX_OFFS_LENGTH]      += SIZEOF( errorCode );
/* ECATCHANGE_END(V4.40) SOE1*/
        MBXMEMCPY( (UINT8 MBXMEM *) &pSoeMbx->Data[0], ( UINT8 MBXMEM * ) &errorCode, SIZEOF(errorCode) );
    }
/* ECATCHANGE_START(V4.40) SOE1*/
    MBX_MailboxSendReq( (TMBX MBXMEM *) pSoeMbx,SOE_SERVICE);
/* ECATCHANGE_END(V4.40) SOE1*/
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pSoeMbx    Pointer to the received mailbox data from the master.

 \return    Indicates if an error occured while the operation ( good = 0 ).

 \brief    This function is called when a SDO request service
            is received from the master and calls depending from
            the command the concerning function.
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 SOE_NotificationReq(UINT16 idn, UINT16 channel, UINT16 dataState)
{
    TEMCYMESSAGE EMCYMEM *    pNotiReq    = EMCY_GetEmcyBuffer();

    if (pNotiReq)
    {
/* ECATCHANGE_START(V4.40) SOE1*/
        ((TSOEHEADER EMCYMEM *) &pNotiReq->SoeHeader)->Flags.Word      = 0;
        ((TSOEHEADER EMCYMEM *) &pNotiReq->SoeHeader)->Flags.Word     |= ECAT_SOE_OPCODE_NFC;
        ((TSOEHEADER EMCYMEM *) &pNotiReq->SoeHeader)->Flags.Word    |= (channel<<5) & SOEFLAGS_DRIVENO;
        ((TSOEHEADER EMCYMEM *) &pNotiReq->SoeHeader)->Flags.Word   |= SOEFLAGS_DATASTATE;
/* ECATCHANGE_END(V4.40) SOE1*/
        ((TSOEHEADER EMCYMEM *) &pNotiReq->SoeHeader)->IDN_Frag                    = idn;
        pNotiReq->Emcy.Word[0]                                                                = dataState;

        EMCY_SendEmergency(pNotiReq);

        return 0;        
    }
    else
    {
        /* ECATCHANGE_START(V4.40) MBX6*/
        return MBXERR_NOMOREMEMORY;    // error, no buffer!
        /* ECATCHANGE_END(V4.40) MBX6*/        
    }
}


#endif // SOE_SUPPORTED
/** @} */
