/** 
\defgroup diag diag.c: Diagnose functions
\brief This file contains the Diagnose object handling\n
\brief Changes to version V4.40:\n
\brief V4.41 DIAG1: add variable to store last read diag message, add Subindex3 checking function

\version 4.41
\date    17.12.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup diag
\file diag.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*---------------------------------------------------------------------------------------
------    
------    Includes
------ 
---------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#if DIAGNOSIS_SUPPORTED

#include "objdef.h"
#include "coeappl.h"

#define    _DIAG_
#include "diag.h"
#undef  _DIAG_


/*---------------------------------------------------------------------------------------
------  
------    Local Variables
------    
---------------------------------------------------------------------------------------*/

BOOL bOverrun = FALSE;    //flag to indicate overwritten non acknowledged Messages or discard messages depending variable "bAcknowledgeMode" 
BOOL bAcknowledgeMode = FALSE;        //flag to indicate buffer operating mode (0 == overwrite enable ; 1 == overwrite disable)

/*ECATCHANGE_START(V4.41) DIAG1*/
UINT8 u8LastDiagMsgRead = 0; /*Local Index to store the last read message*/
/*ECATCHANGE_END(V4.41) DIAG1*/
/*---------------------------------------------------------------------------------------
------  
------    Functions
------    
---------------------------------------------------------------------------------------*/

/**
\addtogroup diag
@{
*/
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     index                    index of the requested object.
 \param     subindex                subindex of the requested object.
 \param    dataSize                received data size of the SDO Download
 \param    pData                    Pointer to the buffer where the written data can be copied from
 \param    bCompleteAccess    Indicates if a complete write of all subindices of the 
                                     object shall be done or not

 \return    result of the write operation (0 (success) or an abort code (ABORTIDX_.... defined in
            sdosrv.h))

 \brief    This function writes the object 0x10F3
*////////////////////////////////////////////////////////////////////////////////////////
UINT8 Write0x10F3( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess )
{
    /* "Newest Acknowledged Message" (Subindx 3) */
    UINT8 Value = ((UINT8 MBXMEM *)pData)[0];

    /* Complete Access is not supported for object 0x10F3 */
    if ( bCompleteAccess )
        return ABORTIDX_UNSUPPORTED_ACCESS;

    if(subindex == 3)
    {
/*ECATCHANGE_START(V4.41) DIAG1*/
        if(u8LastDiagMsgRead < 6 || u8LastDiagMsgRead > (UINT8)sDiagHistory.u16SubIndex0 || sDiagHistory.u8NewestMessage < 6)
        {
            /*No Valid DiagnMessage was read or no message is stored yet. Abort write operation*/
            return ABORTIDX_DATA_CANNOT_BE_ACCESSED_BECAUSE_OF_LOCAL_CONTROL;
        }
        else if (Value >= 6 && Value <= ((UINT8) sDiagHistory.u16SubIndex0))
        {
           
            if(sDiagHistory.u8NewestMessage >= u8LastDiagMsgRead)
            {
                if(Value > u8LastDiagMsgRead)
                {
                    /*Only acknowledge messages which are older or equal to last read message*/
                    Value = u8LastDiagMsgRead;
                }
            }
            else
            {
                /*Last Read index is greater than new Message index.
                Already read message are only inbetween newest Message index and last read index*/

                if(Value <= sDiagHistory.u8NewestMessage || Value > u8LastDiagMsgRead)
                {
                    /*Only acknowledge messages which are older or equal to last read message*/
                    Value = u8LastDiagMsgRead;
                
                }
            }
            
            sDiagHistory.u8NewestAckMessage = Value;

            if ( sDiagHistory.u8NewestAckMessage == sDiagHistory.u8NewestMessage )
                 sDiagHistory.u8NewMessage = FALSE;

            if(sDiagHistory.u8NewestAckMessage >= 6)
            {
                /*Reset Overrun Flag*/
                bOverrun = FALSE;      
            }

        
        }
        else if(Value == 0 && sDiagHistory.u8NewestAckMessage == 0)  //allow also write value 0 even if it's an invalid message subindex
        {
        
        }
        else
            return ABORTIDX_VALUE_EXCEEDED;
/*ECATCHANGE_END(V4.41) DIAG1*/
    }
    else if (subindex == 5)
    {
        /* "Flags" (Subindex 5) */
        UINT8 Value = (UINT8) *pData;

        /*Bit 0 enable Emergency sending is not supported*/
        if((DIAG_SEND_AS_EMCY & Value) == DIAG_SEND_AS_EMCY)
        {
            return ABORTIDX_VALUE_EXCEEDED;
        }
        else
        {
            sDiagHistory.Flags = Value;
        }
    }
    else if(subindex > (5+ MAX_DIAG_MSG))
    {
        return ABORTIDX_SUBINDEX_NOT_EXISTING;
    }
    else
    {
        return ABORTIDX_READ_ONLY_ENTRY;    
    }


    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     index                    index of the requested object.
 \param     subindex                subindex of the requested object.
 \param    objSize                size of the requested object data, calculated with OBJ_GetObjectLength
 \param    pData                    Pointer to the buffer where the data can be copied to
 \param    bCompleteAccess    Indicates if a complete read of all subindices of the 
                                     object shall be done or not

 \return    result of the read operation (0 (success) or an abort code (ABORTIDX_.... defined in
            sdosrv.h))

 \brief    This function reads the object 0x10F3
*////////////////////////////////////////////////////////////////////////////////////////
UINT8 Read0x10F3( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess )
{
    if ( bCompleteAccess )
        /* Complete Access is not supported for object 0x10F3 */
        return ABORTIDX_UNSUPPORTED_ACCESS;

    if(subindex == 0)
    {
        *pData = (UINT8)sDiagHistory.u16SubIndex0;
    }
    else if (subindex == 1)
    {
        /* Maximum Messages*/
        *pData = sDiagHistory.u8MaximumMessages;
    }
    else if (subindex == 2)
    {
        /* Newest Message*/
        *pData = sDiagHistory.u8NewestMessage;
    }
    else if (subindex == 3)
    {
        /* Newest Acknowledged Message*/
        *pData = sDiagHistory.u8NewestAckMessage;
    }
    else if (subindex == 4)
    {
        /* New Message Available*/
        *pData = sDiagHistory.u8NewMessage;
    }
    else if (subindex == 5)
    {
        /* Flags*/
        *pData = sDiagHistory.Flags;
    }
    else if(subindex <= sDiagHistory.u16SubIndex0)
    {
/*ECATCHANGE_START(V4.41) DIAG1*/
        u8LastDiagMsgRead = subindex;
/*ECATCHANGE_START(V4.40) DIAG1*/
        if(aDiagMessages[(subindex-6)].u16MessageLength > 0)
            MBXMEMCPY(pData,aDiagMessages[(subindex-6)].pMessage,dataSize);
    }
    else
    {
        return ABORTIDX_SUBINDEX_NOT_EXISTING;
    }

    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    Initialize array to handle memory for diagnosis messages 
*////////////////////////////////////////////////////////////////////////////////////////
void Diag_InitMemory()
{
    UINT16 cnt = 0;

    for(cnt = 0; cnt < MAX_DIAG_MSG;cnt++)
    {
        aDiagMessages[cnt].u16MessageLength =0;
        aDiagMessages[cnt].pMessage = NULL;
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     DiagCode            Diagnosis code according to ETG.1020 
 \param     Type                Type of the diagnosis message 
                                0 = Info
                                1 = Warning
                                2 = Error
 \param        TextID                Device unique textID defined in the device description (ETG.2000)
 \param        NumParam            Number of parameters which should be added to the message
 \param        pParam              Pointer to the first parameter information 
                                The information contains parameter flags according to ETG.1020 and 
                                a pointer to local memory which should be added as parameter
                                (Note: the parameter information passed to this function shall be loaced in continuous memory)

 \brief    This function creates a new diagnosis message
*////////////////////////////////////////////////////////////////////////////////////////
void Diag_CreateNewMessage(UINT32 DiagCode,UINT8 Type,UINT16 TextID,UINT8 NumParam, TDIAGMSGPARAMINFO *pParam)    
{
    UINT8 MaskedType = Type & DIAG_MSG_TYPE_MASK;

    /*Check if Diagnosis Message shall be stored in Diagnosis Message queue*/
/*ECATCHANGE_START(V4.41) DIAG1*/
    if((bOverrun == FALSE || bAcknowledgeMode == FALSE) &&
/*ECATCHANGE_END(V4.41) DIAG1*/
        (((MaskedType == DIAG_MSG_TYPE_INFO) && ((sDiagHistory.Flags & DIAG_DISABLE_INFO_MSG) == 0)))
        || ((MaskedType == DIAG_MSG_TYPE_WARNING) && ((sDiagHistory.Flags & DIAG_DISABLE_WARNING_MSG) == 0))
        || ((MaskedType == DIAG_MSG_TYPE_ERROR) && ((sDiagHistory.Flags & DIAG_DISABLE_ERROR_MSG) == 0)))
    {
        UINT8 NextBuffer = 0;
        TDIAGMESSAGE *pNewDiagMsg = NULL;
        UINT8 cnt = 0;
        TDIAGMSGPARAMINFO *pParamWorking = pParam;

        /* get next buffer if a diagnosis message was already stored */
        if(sDiagHistory.u8NewestMessage > 5)
        {
            /*Get current array index*/
            NextBuffer = sDiagHistory.u8NewestMessage - 6;

            NextBuffer++;

            /*Wrap around if last buffer was used*/
            if(NextBuffer >= MAX_DIAG_MSG)
            {
                NextBuffer = 0;

                if(sDiagHistory.u8NewestAckMessage == 0) 
                {
                    /*no message was acknowledged yet*/
                    bOverrun = TRUE;
                }
            }

            /*Overrun flag need to be set if the next Message index would be equal to newest acknowlegded Message */
            if(sDiagHistory.u8NewestAckMessage == (NextBuffer + 6)) 
            {
                bOverrun = TRUE;
                
                /* if non acknowledged messages will be overwritten reset entry "Newest acknowledged Message" and LastReadIndex*/
                if(bAcknowledgeMode == FALSE)
                {
                    sDiagHistory.u8NewestAckMessage = 0;
/*ECATCHANGE_START(V4.41) DIAG1*/
                    u8LastDiagMsgRead = 0;
/*ECATCHANGE_START(V4.40) DIAG1*/
                }
            }
        }


        /*Continue if Overrun is 0 or Buffer Mode is set to "overwrite non acknowledged messages"*/
        if(bOverrun == FALSE || bAcknowledgeMode == FALSE)
        {
            aDiagMessages[NextBuffer].u16MessageLength = DIAG_MSG_DEFAULT_LEN;

            if(NumParam > 0 && pParam != NULL)
            {
                UINT16 ParamLength = 0;
                UINT8 ParamType = 0;
                /*Calculate additional buffer length for parameters*/
                for(cnt = 0; cnt < NumParam ; cnt++)
                {
                    ParamLength = 2; //add length for parameter flags
                    ParamType = pParamWorking->ParamFlags >> DIAG_MSG_PARAM_TYPE_OFFSET;

                    if(ParamType == DIAG_MSG_PARAM_TYPE_DATA)
                    {
                        if(((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_INTEGER8)
                            ||((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_UNSIGNED8))
                        {
                            ParamLength += 1;
                        }
                        else if(((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_INTEGER16)
                            ||((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_UNSIGNED16))
                        {
                            ParamLength += 2;
                        }
                        else if(((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_INTEGER32)
                            ||((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_UNSIGNED32))
                        {
                            ParamLength += 4;
                        }
                    }
                    else if((ParamType == DIAG_MSG_PARAM_TYPE_B_ARRY)
                        || (ParamType == DIAG_MSG_PARAM_TYPE_ASCII)
                        || (ParamType == DIAG_MSG_PARAM_TYPE_UNICODE))
                    {
                        /*The length for Byte arrays, ASCII and UNICODE ist stored in bit 0 - 11*/
                        ParamLength += pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK;
                    }
                    /*parameter types 4 -15 reserved for future standardization*/

                    aDiagMessages[NextBuffer].u16MessageLength += ParamLength;

                    /*Get next parameter*/
                    pParamWorking++;
                }
            }//Parameters available

            /*free already allocated buffer*/
            if(aDiagMessages[NextBuffer].pMessage != NULL)
            {
                FREEMEM(aDiagMessages[NextBuffer].pMessage);
                aDiagMessages[NextBuffer].pMessage = NULL;
            }

            /*Allocate required buffer*/
            aDiagMessages[NextBuffer].pMessage = (TDIAGMESSAGE *) ALLOCMEM(aDiagMessages[NextBuffer].u16MessageLength);
            MBXMEMSET(aDiagMessages[NextBuffer].pMessage,0x00,aDiagMessages[NextBuffer].u16MessageLength);

            if(aDiagMessages[NextBuffer].pMessage != NULL)
            {
                /*Initialize new allocated buffer*/
                pNewDiagMsg = (TDIAGMESSAGE *)aDiagMessages[NextBuffer].pMessage;

                pNewDiagMsg->u32DiagCode = SWAPDWORD(DiagCode);
                pNewDiagMsg->u16Flags = SWAPWORD((((UINT16)NumParam) << 8) | Type);
                pNewDiagMsg->u16TextID = SWAPWORD(TextID);

                /*only read time stamp if synchronisation is established (State SAFEOP or OP)*/
                if(bEcatInputUpdateRunning || bEcatOutputUpdateRunning)
                {
                    /*Read the System time register independet if the local application supports DC (if the DC Unit is disabled the return value is 0)*/
                    HW_EscRead((UINT8*)pNewDiagMsg->TimeStamp,ESC_ADDR_SYSTEMTIME,8);
                    pNewDiagMsg->TimeStamp[0] = SWAPDWORD(pNewDiagMsg->TimeStamp[0]);
                    pNewDiagMsg->TimeStamp[1] = SWAPDWORD(pNewDiagMsg->TimeStamp[0]);
                }
                else
                {
                    pNewDiagMsg->TimeStamp[0] = 0;
                    pNewDiagMsg->TimeStamp[1] = 0;
                }

                /*copy parameters to message buffer*/
                if(NumParam > 0 && pParam != NULL)
                {
                    UINT8 *pMsgParamBuffer = (UINT8 *)&pNewDiagMsg->Parameter;
                    UINT16 LengthToCopy = 0;
                    UINT8 ParamType;
                    pParamWorking = pParam;

                    for(cnt = 0; cnt < NumParam ; cnt++)
                    {
                        UINT16 u16PFlag = SWAPWORD(pParamWorking->ParamFlags);

                        MBXMEMCPY(pMsgParamBuffer,&u16PFlag,2);
                        pMsgParamBuffer+=2;
                        ParamType = pParamWorking->ParamFlags >> DIAG_MSG_PARAM_TYPE_OFFSET;

                        if(ParamType == DIAG_MSG_PARAM_TYPE_DATA)
                        {
                            if(((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_INTEGER8)
                                ||((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_UNSIGNED8))
                            {
                                LengthToCopy = 1;
                            }
                            else if(((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_INTEGER16)
                                ||((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_UNSIGNED16))
                            {
                                LengthToCopy = 2;
                            }
                            else if(((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_INTEGER32)
                                ||((pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK) == DEFTYPE_UNSIGNED32))
                            {
                                LengthToCopy = 4;
                            }
                        }
                        else if((ParamType == DIAG_MSG_PARAM_TYPE_B_ARRY)
                            || (ParamType == DIAG_MSG_PARAM_TYPE_ASCII)
                            || (ParamType == DIAG_MSG_PARAM_TYPE_UNICODE))
                        {
                            /*The length for Byte arrays, ASCII and UNICODE ist stored in bit 0 - 11*/
                            LengthToCopy = pParamWorking->ParamFlags & ~DIAG_MSG_PARAM_TYPE_MASK;
                        }
                        /*parameter types 4 -15 reserved for future standardization*/

                        /*Copy Parameter Value to message buffer*/
                        if(LengthToCopy > 0 )
                        {
                            MBXMEMCPY(pMsgParamBuffer,(UINT8 *)pParamWorking->Address,LengthToCopy);
                            pMsgParamBuffer += LengthToCopy;
                            LengthToCopy = 0;
                        }
                        /*Get next parameter*/
                        pParamWorking++;
                    }
                }

                /*Update newest message index */
                sDiagHistory.u8NewestMessage = (NextBuffer + 6);

                /*indicate new DiagMessage*/
                sDiagHistory.u8NewMessage = TRUE;


                
                 /*increment subindex 0 until all message entries used at least once*/
                if(sDiagHistory.u16SubIndex0 < (MAX_DIAG_MSG +5))
                {
                    OBJCONST TOBJECT OBJMEM * pObjEntry;

                    sDiagHistory.u16SubIndex0++;

                    /*Update dictionary entry*/
                    pObjEntry = OBJ_GetObjectHandle( 0x10F3 );
                    
                    if(pObjEntry != 0)
                    {
                        /* unmask max Subindex*/
                        UINT16 DataType = (pObjEntry->ObjDesc.DataType & ~OBJFLAGS_MAXSUBINDEXMASK);
                        
                        /*Write new max subindex*/
                        DataType |= ((UINT8) (sDiagHistory.u16SubIndex0 >> 8));

                        pObjEntry->ObjDesc.DataType = DataType;
                    }
                }
            }
            else
            {
                /*No valid buffer allocated*/
                aDiagMessages[NextBuffer].u16MessageLength = 0;
            }
        }// overrun is 0 or Mode is set to overwritten mode
    }
}

#endif // #if DIAGNOSIS_SUPPORTED

/** @} */
