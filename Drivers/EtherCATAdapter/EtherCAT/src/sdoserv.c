/** 
\defgroup sdoserv sdoserv.c: CoE (CANopen over EtherCAT) - SDO Server
\brief The SDO server handles all sdo and sdo information services\n 
\brief Changes to version V4.20:\n
\brief V4.40 SDO1: change size calculation for SDO services
\brief V4.40 MBX1: Prevent accessing odd address
\brief V4.40 COE1: Abort code is set in OBJ_GetObjectList()
\brief Changes to version V4.11:\n
\brief V4.20 PIC24: Add EL9800_4 (PIC24) required source code
\brief V4.20 SDO 2: SDO mask value bug
\brief V4.20 SDO 1: check zero size object length
\brief Changes to version V4.10:\n
\brief V4.11 SDO 1: fixed calculation of framefragments during a objectdictonary arraylist request\n
\brief V4.11 SDO 2-3: fixed size of entrydescription\n
\brief V4.11 SDO 4-7: add STRUCT_PACKED defines\n
\brief Changes to version V4.08:\a
\brief V4.10 SDO 1: fixed zero size SDO comparison\n
\brief V4.10 SDO 2: set SdoService_CommandOffset to 0\n
\brief V4.10 SDO 3: fixed zero size SDO comparison\n
\brief V4.10 SDO 4: fixed struct_packed definition\n
\brief Changes to version V4.07:\n
\brief V4.08 SDO 1: For an upload segment response the toggle bit was overwritten\n
\brief V4.08 SDO 2: For a segmented response the command was wrong in the response\n
\brief Changes to version V4.06:\n
\brief V4.07 SDO 1: In SdoRes the command specifier was not set correctly in case of an abort\n
\brief V4.07 ECAT 1: The sources for SPI and MCI were merged (in ecat_def.h 
\brief                    set the switch MCI_HW to 1 when using the MCI,
\brief                    set the switch SPI_HW to 1 when using the SPI\n
\brief Changes to version V4.05:\n
\brief V4.06 SDO 1: The variable dataSize was used wrong in function SdoRes\n
\brief Changes to version V4.03:\n
\brief V4.04 SDO 1: The SDO interface was changed in that way that a SDO response
\brief              could be sent by the application to a later time. In that case
\brief                  the functions OBJ_Read and OBJ_Write shall return the value
\brief                  ABORTIDX_WORKING. To send the SDO response the new function SDOS_SdoRes
\brief                  has to be called by the application. While waiting for the call
\brief                  of SDOS_SdoRes the SDO interface will answer to another SDO request
\brief                  with the error MBXERR_SERVICEINWORK in the mailbox protocol \n
\brief Changes to version V3.20:\n
\brief V4.00 SDO 1: The size of the written data in case of a SDO Download will be
\brief              in the function OBJ_Write to be more flexible\n
\brief V4.00 SDO 2: The object lists will be generated in the functions OBJ_GetNoOfObjects
\brief              and OBJ_GetObjectList in objdef.c to decouple the SDO services from
\brief              the implementation of the object dictionary\n
\brief V4.00 SDO 3: The name of an object or entry description will only be transmitted
\brief              if it fits in the mailbox because the fragmentation is not supported in the sample code,\n\n
\brief V4.00 SDO 4: SDOs with size greater than 65535 were not handled correctly, that is fixed now\n


\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup sdoserv    
\file    sdoserv.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

#define    SDOSRV                0x4100
#define    SDOSRVMAX            0x0E
#define    OBJDEF_ARRAYRECORD    0x03

/*---------------------------------------------------------------------------------------
------    
------    Includes
------ 
---------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#if COE_SUPPORTED

#define _SDOSERV_ 1
#include "sdoserv.h"
#undef  _SDOSERV_
#define _SDOSERV_ 0

#include "objdef.h"

extern OBJCONST TOBJECT OBJMEM asObjDef[];
extern UINT16 OBJ_GetDesc( UINT16 index, UINT8 subindex, OBJCONST TOBJECT OBJMEM * pObjEntry, UINT16 MBXMEM * pData );
extern OBJCONST TSDOINFOENTRYDESC OBJMEM * OBJ_GetEntryDesc(OBJCONST TOBJECT OBJMEM * pObjEntry, UINT8 Subindex);
extern OBJCONST TSDOINFOOBJDESC OBJMEM * OBJ_GetObjDesc(OBJCONST TOBJECT OBJMEM * pObjEntry);

/*---------------------------------------------------------------------------------------
------    
------    Modulintern variable definitions
------    
---------------------------------------------------------------------------------------*/

const UINT32 MBXMEM cAbortCode[] =
{
    ABORT_NOERROR,
    ABORT_TOGGLE_BIT_NOT_CHANGED,
    ABORT_SDO_PROTOCOL_TIMEOUT,
    ABORT_COMMAND_SPECIFIER_UNKNOWN,
    ABORT_OUT_OF_MEMORY,
    ABORT_UNSUPPORTED_ACCESS,
    ABORT_WRITE_ONLY_ENTRY,
    ABORT_READ_ONLY_ENTRY,
    ABORT_OBJECT_NOT_EXISTING,
    ABORT_OBJECT_CANT_BE_PDOMAPPED,
    ABORT_MAPPED_OBJECTS_EXCEED_PDO,
    ABORT_PARAM_IS_INCOMPATIBLE,
    ABORT_INTERNAL_DEVICE_INCOMPATIBILITY,
    ABORT_HARDWARE_ERROR,
    ABORT_PARAM_LENGTH_ERROR,
    ABORT_PARAM_LENGTH_TOO_LONG,
    ABORT_PARAM_LENGTH_TOO_SHORT,
    ABORT_SUBINDEX_NOT_EXISTING,
    ABORT_VALUE_EXCEEDED,
    ABORT_VALUE_TOO_GREAT,
    ABORT_VALUE_TOO_SMALL,
    ABORT_MAX_VALUE_IS_LESS_THAN_MIN_VALUE,
    ABORT_GENERAL_ERROR,
    ABORT_DATA_CANNOT_BE_READ_OR_STORED,
    ABORT_DATA_CANNOT_BE_READ_OR_STORED_BECAUSE_OF_LOCAL_CONTROL,
    ABORT_DATA_CANNOT_BE_READ_OR_STORED_IN_THIS_STATE,
    ABORT_NO_OBJECT_DICTIONARY_IS_PRESENT                                
};

UINT16 VARMEM                            nSdoInfoIndex;
OBJCONST TOBJECT OBJMEM * VARMEM    pSdoInfoObjEntry;

#if SDO_RES_INTERFACE
TINITSDOMBX MBXMEM *    VARMEM        pSdoResStored;
UINT8    VARMEM                            bSdoInWork;
#endif

#if SEGMENTED_SDO_SUPPORTED
UINT8    VARMEM                            nSdoSegService;
UINT8    VARMEM                            bSdoSegFollows;
UINT8    VARMEM                            bSdoSegAccess;
UINT16 VARMEM                            nSdoSegIndex;
UINT8 VARMEM                            nSdoSegSubindex;
UINT32 VARMEM                            nSdoSegBytesToHandle;
UINT8 VARMEM                            bSdoSegLastToggle;
UINT32 VARMEM                            nSdoSegCompleteSize;
OBJCONST TOBJECT OBJMEM * VARMEM    pSdoSegObjEntry;
UINT8 VARMEM * VARMEM                pSdoSegData;

#if _PIC18
UINT8                                TmpBuffer[256];
UINT8 *                            GetTmpBuffer(int x)
{
    return TmpBuffer;
}

#endif
#endif // #if SEGMENTED_SDO_SUPPORTED
/*---------------------------------------------------------------------------------------
------  
------    modulintern funktion declarations
------    
---------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------
------  
------    Functions
------    
---------------------------------------------------------------------------------------*/

/**
\addtogroup sdoserv
@{
*/

#if SEGMENTED_SDO_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pSdoInd    Pointer to the received mailbox data from the master. 

 \return    Indicates if an error occured while the operation ( good = 0 ).

 \brief    This function is called when a Download SDO Segment request 
            service is received from the master. If its the last segment
            the data will be written to the object dictionary. The 
            function sends a response by itsself.
*////////////////////////////////////////////////////////////////////////////////////////

static UINT8 SdoDownloadSegmentInd( TDOWNLOADSDOSEGREQMBX MBXMEM * pSdoInd )
{
    UINT8 abort = 0;
    UINT32 bytesToSave = 0;

    if ( (pSdoInd->SdoHeader.SegHeader & SEGHEADER_TOGGLE) == bSdoSegLastToggle )
    {
        /* toggle bit has not toggled... */
        abort = ABORTIDX_TOGGLE_BIT_NOT_CHANGED;
    }
    else
    {
        /* maxData contains the maximum data to be received with a SDO-DownloadSegment */
        UINT16 maxData =    u16ReceiveMbxSize - SIZEOF( UMBXHEADER ) - SEGMENT_NORM_HEADER_SIZE;
        /* the new toggle bit is stored in bSdoSegLastToggle */
        bSdoSegLastToggle = pSdoInd->SdoHeader.SegHeader & SEGHEADER_TOGGLE;

        /* a SDO-Download Segment is only allowed if a SDO-Dwonload Request was received before, 
           in that case a buffer for the received data was allocated in SDOS_SdoInd before */
        if ( pSdoSegData )
        {
            /* bytesToSave contains the remaining data with this and maybe the following 
               SDO-Download Segment services */
            bytesToSave = nSdoSegCompleteSize - nSdoSegBytesToHandle;

            if ( pSdoInd->SdoHeader.SegHeader & SEGHEADER_NOMOREFOLLOWS )
            {
                /* the last segment is received, check if the length of the remaining data is the 
                   same as the length of the received data */
                if ( bytesToSave <= maxData ) 
                {
                    /* for the check it is distinguished if the remaing bytes are less than 8 (in that
                       case 7 data bytes were sent and the SDO-Download Segement header contains the information
                        how much bytes are valid (CAN-compatibilty)), otherwise the length has to match exactly
                        and the SDO-Download Segment-Headerbyte is ignored */
                    if ( ( ( bytesToSave <= pSdoInd->MbxHeader.Word[MBX_OFFS_LENGTH] - SEGMENT_NORM_HEADER_SIZE )
                         &&( bytesToSave == ((UINT16) (MIN_SEGMENTED_DATA - ((pSdoInd->SdoHeader.SegHeader & SEGHEADER_SEGDATASIZE) >> SEGHEADERSHIFT_SEGDATASIZE))) )
                          ) 
                        ||( ( bytesToSave > MIN_SEGMENTED_DATA )
                          &&( bytesToSave == (pSdoInd->MbxHeader.Word[MBX_OFFS_LENGTH] - SEGMENT_NORM_HEADER_SIZE) ) 
                        ) )  
                    {
                        /* length is correct */
                        bSdoSegFollows = FALSE;
                    }
                    else
                        abort = ABORTIDX_PARAM_LENGTH_ERROR;            
                }    
                else
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;    
            }
            else
            {
                /* its not the last segment */
                bSdoSegFollows = TRUE;
                /* we have to check if we expect less bytes than the maximum size which can be send with a single 
                   SDO Download Segment */
                if ( bytesToSave <= maxData )
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                else
                    /* length is okay, bytesToSave contains the data size to be copied */
                    bytesToSave = maxData; 
            }

            if ( abort == 0 )
            {
                /* the received data is copied in the buffer */
                MBXMEMCPY( pSdoSegData + nSdoSegBytesToHandle, pSdoInd->SdoHeader.Data, bytesToSave );
                if ( bSdoSegFollows == FALSE    )
                {
                    /* it was the last segment, OBJ_Write will called to make the Write-operation */
                    abort = OBJ_Write( nSdoSegIndex, nSdoSegSubindex, nSdoSegCompleteSize, pSdoSegObjEntry, (UINT16 MBXMEM *) pSdoSegData, bSdoSegAccess );
                    /* the allocated buffer can be released */
                    FREEMEM( (void VARMEM *) pSdoSegData );
                    pSdoSegData = NULL;
#if SDO_RES_INTERFACE
                    if ( abort == ABORTIDX_WORKING )
                    {
                        /* the application generates the SDO-Response later on by calling SDOS_SdoRes */
                        bSdoInWork = TRUE;
                        pSdoResStored = (TINITSDOMBX MBXMEM *) pSdoInd;
                        return 0;
                    }
#endif // SDO_RES_INTERFACE
                }      
            }
        }
        else
        {
            abort = ABORTIDX_COMMAND_SPECIFIER_UNKNOWN;            
        }
    }

    if ( abort == 0 )
    {
        /* send the SDO Download Segment response */
        pSdoInd->MbxHeader.Word[MBX_OFFS_LENGTH] = SEGMENT_NORM_RES_SIZE;
        pSdoInd->CoeHeader.b[COEHEADER_COESERVICEOFFSET] = COESERVICE_SDORESPONSE << COEHEADER_COESERVICESHIFT;
        /* the SDO Download Segment header depends if it was the last segment or not */
        if ( bSdoSegLastToggle )
        {
           pSdoInd->SdoHeader.SegHeader        = SDOSERVICE_DOWNLOADSEGMENTRES|SEGHEADER_TOGGLE;
        }
        else
           pSdoInd->SdoHeader.SegHeader        = SDOSERVICE_DOWNLOADSEGMENTRES;

        if ( bSdoSegFollows == TRUE ) 
        {
            /* segments are still expected, nSdoSegBytesToHandle contains the number of received data bytes */
            nSdoSegBytesToHandle += bytesToSave;
        }
        else
        {
            /* the last segment was received, the variables are reset */
            nSdoSegBytesToHandle = 0;    
            nSdoSegService    = 0;
        }
    }
    else
    {    
        /* the Abort-Req will be sent in SDOS_SdoInd */
        bSdoSegFollows = FALSE;
        nSdoSegService    = 0;
        if ( pSdoSegData )
        {
            /* the memory has to be released if it is not released before */
            FREEMEM( (UINT16 VARMEM *) pSdoSegData );
            pSdoSegData = NULL;
        }

        nSdoSegBytesToHandle = 0;
    }

    return abort;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pSdoInd            Pointer to the received mailbox data from the master.

 \return    Indicates if an error occured while the operation ( good = 0 ).

 \brief    This function is called when a Upload SDO Segment request service
            is received from the master. It prepares and operates the 
            response and sends it by itself.
*////////////////////////////////////////////////////////////////////////////////////////

static UINT8 SdoUploadSegmentInd( TUPLOADSDOSEGREQMBX MBXMEM * pSdoInd )
{
    if ( (pSdoInd->SegHeader & SEGHEADER_TOGGLE) != bSdoSegLastToggle )
    {
        /* maxData contains the maximum data to be sent with a SDO-Upload Segment response */
        UINT16 maxData =    u16SendMbxSize - SIZEOF(UMBXHEADER) - SEGMENT_NORM_HEADER_SIZE;
        UINT32 size = 0;

        /* the new toggle bit is stored in bSdoSegLastToggle */
        bSdoSegLastToggle = pSdoInd->SegHeader & SEGHEADER_TOGGLE;

        if ( nSdoSegCompleteSize < (nSdoSegBytesToHandle + maxData) )
        {
            /* the remaing data can be send with one SDO Upload Segment response,
               size contains the data to be copied */
            size = nSdoSegCompleteSize - nSdoSegBytesToHandle;
            bSdoSegFollows = FALSE;
        }
        else
        { 
            /* more data will follow, size contains the data to be copied */
            size = maxData;
            bSdoSegFollows = TRUE;
        }

        /* copy the object data in the SDO Upload segment response */
        MBXMEMCPY( ((TUPLOADSDOSEGRESMBX MBXMEM *) pSdoInd)->SdoHeader.Data, &(pSdoSegData[nSdoSegBytesToHandle]), size );

        /* the SDO Upload Segment header depends if there is still data to be sent */
        ((TUPLOADSDOSEGRESMBX MBXMEM *) pSdoInd)->CoeHeader.b[COEHEADER_COESERVICEOFFSET] = COESERVICE_SDORESPONSE << COEHEADER_COESERVICESHIFT;
        if (bSdoSegFollows)
            ((TUPLOADSDOSEGRESMBX MBXMEM *) pSdoInd)->SdoHeader.SegHeader        = SDOSERVICE_UPLOADSEGMENTRES | bSdoSegLastToggle;
        else
            ((TUPLOADSDOSEGRESMBX MBXMEM *) pSdoInd)->SdoHeader.SegHeader        = SDOSERVICE_UPLOADSEGMENTRES | bSdoSegLastToggle | SEGHEADER_NOMOREFOLLOWS;

        // operate CAN specific flag segDataSize:
        /* HBu 06.02.06: the sizes were wrong */
        if ( size < MIN_SEGMENTED_DATA )
        {
            // at least    MIN_SEGMENTED_DATA bytes have to be send:
            ((TUPLOADSDOSEGRESMBX MBXMEM *) pSdoInd)->MbxHeader.Word[MBX_OFFS_LENGTH] = SEGMENT_NORM_RES_SIZE;
            ((TUPLOADSDOSEGRESMBX MBXMEM *) pSdoInd)->SdoHeader.SegHeader    |= (MIN_SEGMENTED_DATA - size) << SEGHEADERSHIFT_SEGDATASIZE;
        }
        else
        {
            ((TUPLOADSDOSEGRESMBX MBXMEM *) pSdoInd)->MbxHeader.Word[MBX_OFFS_LENGTH]         = ((UINT16) size) + SEGMENT_NORM_HEADER_SIZE;
        }                        

        if ( bSdoSegFollows == TRUE )
            // updating the val of sended bytes:
            nSdoSegBytesToHandle += size;
        else
        {
            FREEMEM( (void VARMEM *) pSdoSegData );
            pSdoSegData = NULL;
            nSdoSegBytesToHandle = 0;
            nSdoSegService    = 0;
        }
    }
  
    return 0;
}

#endif // #if SEGMENTED_SDO_SUPPORTED

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    abort                    result of the SDO access
 \param    completeAccess        indicates if complete access was requested
 \param    dataSize                size of the object data send with the response
 \param    objLength            complete size of the object
 \param     pSdoRes                Pointer to the mailbox buffer
 
 \brief    This function is called when a SDO response shall be sent
*////////////////////////////////////////////////////////////////////////////////////////

void SdoRes(UINT8 abort, UINT8 command, UINT8 completeAccess, UINT16 dataSize, UINT32 objLength, TINITSDOMBX MBXMEM *pSdoRes)
{
#if BYTE_NOT_SUPPORTED
    pSdoRes->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET] &= 0xFF00;
#else
    /* for an upload segment response the toggle bit was overwritten */
    if ( command != SDOSERVICE_UPLOADSEGMENTREQ )
    {
        pSdoRes->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET] = 0;
    }
#endif
    if ( abort == 0 )
    {
        /* SDO-Download or SDO-Upload was successful, generate the SDO- and CoE-Header */
        pSdoRes->CoeHeader.b[COEHEADER_COESERVICEOFFSET] = COESERVICE_SDORESPONSE << COEHEADER_COESERVICESHIFT;
        if ( command == SDOSERVICE_INITIATEUPLOADREQ )
        {
            // HBu 06.02.06: Complete Access Bit in the SDO-Upload-Resonse too */
            if ( (objLength <= 4) && (objLength > 0) )
            {
                /* Expedited Upload Response */
                pSdoRes->MbxHeader.Word[MBX_OFFS_LENGTH]             =         EXPEDITED_FRAME_SIZE;
                pSdoRes->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    |=     SDOHEADER_SIZEINDICATOR     |
                                                                                        SDOHEADER_TRANSFERTYPE        |
                                                                                        completeAccess |
                                                                                        ((MAX_EXPEDITED_DATA - ((UINT8)objLength)) << SDOHEADERSHIFT_DATASETSIZE) |
                                                                                        SDOSERVICE_INITIATEUPLOADRES;
            }
            else
            {
                /* Normal or Segmented Upload Response */
#if SEGMENTED_SDO_SUPPORTED
                if ( objLength > (u16SendMbxSize - SIZEOF(UMBXHEADER) - UPLOAD_NORM_RES_SIZE) )
                    pSdoRes->MbxHeader.Word[MBX_OFFS_LENGTH]         =         SWAPWORD(UPLOAD_NORM_RES_SIZE+dataSize);
                else
#endif
                    pSdoRes->MbxHeader.Word[MBX_OFFS_LENGTH]         =         SWAPWORD(UPLOAD_NORM_RES_SIZE+((UINT16)objLength));
/*ECATCHANGE_START(V4.40) MBX1*/
                   ((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoRes)->CompleteSize[0] = SWAPWORD((UINT16)objLength);
                   ((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoRes)->CompleteSize[1] = SWAPWORD((UINT16)(objLength>>16));
/*ECATCHANGE_END(V4.40) MBX1*/
                pSdoRes->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    |=     SDOHEADER_SIZEINDICATOR     |
                                                                                        completeAccess |
                                                                                        SDOSERVICE_INITIATEUPLOADRES;
            }
        }
        /* for a segmented response the command was wrong in the response */
        else if ( command == SDOSERVICE_DOWNLOADSEGMENTREQ )
        {
            /* Download segmented response */
            pSdoRes->MbxHeader.Word[MBX_OFFS_LENGTH]         = DOWNLOAD_NORM_RES_SIZE;
            pSdoRes->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    |= SDOSERVICE_DOWNLOADSEGMENTRES;
      }
        else if ( command != SDOSERVICE_UPLOADSEGMENTREQ )
        {
            /* Download response */
            pSdoRes->MbxHeader.Word[MBX_OFFS_LENGTH]         = DOWNLOAD_NORM_RES_SIZE;
            pSdoRes->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    |= SDOSERVICE_INITIATEDOWNLOADRES;
        }
    }
    else
    {
        /* generate a SDO-Abort-Request */
        pSdoRes->MbxHeader.Word[MBX_OFFS_LENGTH]         = ABORT_NORM_RES_SIZE;
        pSdoRes->CoeHeader.b[COEHEADER_COESERVICEOFFSET] = COESERVICE_SDOREQUEST << COEHEADER_COESERVICESHIFT;
        pSdoRes->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    = SDOSERVICE_ABORTTRANSFER;
#if MOTOROLA_16BIT
        ((UINT16 MBXMEM *) ((TABORTSDOTRANSFERREQMBX MBXMEM *) pSdoRes)->AbortCode)[0] = ((const UINT16 *) &cAbortCode[abort])[1];
        ((UINT16 MBXMEM *) ((TABORTSDOTRANSFERREQMBX MBXMEM *) pSdoRes)->AbortCode)[1] = ((const UINT16 *) &cAbortCode[abort])[0];
#else
        ((TABORTSDOTRANSFERREQMBX MBXMEM *) pSdoRes)->AbortCode = SWAPDWORD(cAbortCode[abort]);
#endif
    }

    // HBu 02.05.06: if the CoE-response could not be sent because the 
    //               send mailbox is full it should be stored
    if (MBX_MailboxSendReq((TMBX MBXMEM *) pSdoRes, COE_SERVICE) != 0)
    {
        /* we store the CoE mailbox service to send it later (in COE_ContinueInd) when the mailbox is read */
        pCoeSendStored = (TMBX MBXMEM *) pSdoRes;
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pCoeMbx    Pointer to the received mailbox data from the master.

 \return    Indicates if an error occured while the operation ( good = 0 ).

 \brief    This function is called when a SDO request service
            is received from the master and calls depending from
            the command the concerning function.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 SDOS_SdoInd(TINITSDOMBX MBXMEM *pSdoInd)
{
    UINT8 abort = 0; 
    UINT8 sdoHeader = pSdoInd->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET] & SDOHEADER_COMMANDMASK;
    /* the SDO-command is in bit 5-7 of the first SDO-Byte */
    UINT8 command = (sdoHeader & SDOHEADER_COMMAND);
    /* mbxSize contains the size of the mailbox (CoE-Header (2 Bytes) + SDO-Header (8 Bytes) + SDO-Data (if the data length is greater than 4)) */
    UINT16 mbxSize = pSdoInd->MbxHeader.Word[MBX_OFFS_LENGTH];
    UINT16 index;
    UINT8 subindex;
    OBJCONST TOBJECT OBJMEM * pObjEntry;
    /* this variable contains the information, if all entries of an object will be read (bCompleteAccess > 0) or a single entry */
    UINT8 bCompleteAccess = 0;
    UINT32 objLength = 0;
    UINT32 dataSize = 0;

#if SDO_RES_INTERFACE
    if ( bSdoInWork )
    {
        /* the last SDO is still in work */
        return MBXERR_SERVICEINWORK;
    }
#endif

    switch (command)
    {
    case SDOSERVICE_INITIATEDOWNLOADREQ:        
    case SDOSERVICE_INITIATEUPLOADREQ:        
        /* the variable index contains the requested index of the SDO service */
        index = pSdoInd->SdoHeader.Sdo[SDOHEADER_INDEXHIOFFSET] & SDOHEADER_INDEXHIMASK;
        index <<= 8;
        index += pSdoInd->SdoHeader.Sdo[SDOHEADER_INDEXLOOFFSET] >> SDOHEADER_INDEXLOSHIFT;
        /* the variable subindex contains the requested subindex of the SDO service */
        subindex    = pSdoInd->SdoHeader.Sdo[SDOHEADER_SUBINDEXOFFSET] >> SDOHEADER_SUBINDEXSHIFT;
        /* OBJ_GetObjectHandle checks if the requested index is defined in the object dictionary */
        pObjEntry = OBJ_GetObjectHandle( index );

        if ( pObjEntry )
        {
            /* transferType contains the information if the SDO Download Request or the SDO Upload Response 
               can be an expedited service (SDO data length <= 4, that means the data is stored in the
                SDO-Header completely */
            UINT8 bTransferType = 0;
            /* pData is the pointer to the received (SDO-Download) or sent (SDO-Upload) SDO data in the mailbox */
            UINT16 MBXMEM * pData = NULL;
#if SEGMENTED_SDO_SUPPORTED
            UINT8 segTransfer = 0;
#endif

            {
                dataSize = objLength = OBJ_GetObjectLength( index, subindex, pObjEntry, (UINT8) (sdoHeader & SDOHEADER_COMPLETEACCESS) );

                if ( command == SDOSERVICE_INITIATEUPLOADREQ )
                {
                    /* SDO Upload */
                    if ( mbxSize != EXPEDITED_FRAME_SIZE )
                        /* a SDO Upload request has always a fixed size (2 Byte CoE-Header plus 8 Byte SDO-Header) */
                        return MBXERR_INVALIDSIZE;
                    /* distinguish between expedited and normal upload response within the length of the response data */
                    if ( (objLength <= MAX_EXPEDITED_DATA) && objLength != 0 )
                    {
                        /* Expedited Upload */
                        bTransferType = 1;
                        /* pData is the pointer where the object data has to be copied for the response */
                        pData = ((TINITSDOUPLOADEXPRESMBX MBXMEM *) pSdoInd)->Data;
                        /* initialize the 4 data bytes of the SDO upload response because the requested object data
                           could be less than 4 */
                        pData[0] = 0;
                        pData[1] = 0;
                    }
                    else
                    {
#if SEGMENTED_SDO_SUPPORTED
                        /* HBu 06.02.06: the variable dataSize has to be set to the available size in one mailbox */
                        dataSize = u16SendMbxSize - SIZEOF(UMBXHEADER) - UPLOAD_NORM_RES_SIZE;
                        if ( dataSize < objLength )
                            /* Segmented Upload */
                            segTransfer = 1;
                        else
                            /* Normal Upload */
                            pData = ((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoInd)->Data;
#else
                        /* Normal Upload */
                        /* pData is the pointer where the object data has to be copied for the response */
                        pData = ((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoInd)->Data;
#endif
                    }
                }
                else
                {
                    /* SDO-Download: store if the request is a expedited or normal request  */
                    bTransferType = sdoHeader & SDOHEADER_TRANSFERTYPE;
                }
            }

            if ( command == SDOSERVICE_INITIATEDOWNLOADREQ )
            {
                /* SDO Download */
                if ( bTransferType )
                {
                    /* Expedited Download */
                    if ( mbxSize != EXPEDITED_FRAME_SIZE )
                        /* an Expedited SDO Download request has always a fixed size (2 Byte CoE-Header plus 8 Byte SDO-Header) */
                        return MBXERR_INVALIDSIZE;
                    /* dataSize gets the real size of the downloaded object data (1,2,3 or 4) */
                    dataSize = MAX_EXPEDITED_DATA - ((sdoHeader & SDOHEADER_DATASETSIZE) >> SDOHEADERSHIFT_DATASETSIZE);
                    /* pData is the pointer to the downloaded object data */
                    pData = (UINT16 MBXMEM *) &pSdoInd[1];
                }
                else
                {
                    /* Normal Download */
                    /* downloadSize gets the real size of the downloaded data */
                    /* '&' operator was too much */
/*ECATCHANGE_START(V4.40) MBX1*/
                    UINT32 downloadSize = ((UINT32)(SWAPWORD(((TINITSDODOWNLOADNORMREQMBX MBXMEM *) pSdoInd)->CompleteSize[1]))<<16) + (SWAPWORD(((TINITSDODOWNLOADNORMREQMBX MBXMEM *) pSdoInd)->CompleteSize[0]));
/*ECATCHANGE_END(V4.40) MBX1*/
                    /* HBu 29.03.06: if it is a segmented download the mbxSize has to be the complete mailbox size */
                    if ( (SIZEOF(UMBXHEADER)+EXPEDITED_FRAME_SIZE+downloadSize) > u16ReceiveMbxSize )
                    {
                        if ( mbxSize != (u16ReceiveMbxSize-SIZEOF(UMBXHEADER)) )
                            return MBXERR_INVALIDSIZE;
                    }
                    else
                    {
                        if ( mbxSize != (EXPEDITED_FRAME_SIZE+downloadSize) )
                            /* the mbxSize and the downloadSize are not consistent (mbxSize = downloadSize + 2 byte CoE-Header + 8 byte SDO Header */
                            return MBXERR_INVALIDSIZE;
                    }

                    /* pData is the pointer to the downloaded object data */
                    pData = (UINT16 MBXMEM *) ((TINITSDODOWNLOADNORMREQMBX MBXMEM *) pSdoInd)->Data;
                    /* the received dataSize will be checked in the object specific functions called from 
                       OBJ_Write (in objdef.c) */
                    dataSize = downloadSize;
                    if ( dataSize > (mbxSize-DOWNLOAD_NORM_REQ_SIZE) )
#if SEGMENTED_SDO_SUPPORTED
                        /* Segmented Download */
                        segTransfer = 1;
#else /* SEGMENTED_SDO_SUPPORTED */
                        abort = ABORTIDX_PARAM_LENGTH_ERROR;
#endif /* SEGMENTED_SDO_SUPPORTED */
                }
            }

            if ( sdoHeader & SDOHEADER_COMPLETEACCESS )
#if COMPLETE_ACCESS_SUPPORTED
            {
                bCompleteAccess = 1;
                // HBu 02.05.06: Complete Access is only supported with subindex 0 and 1
                if (subindex > 1)
                    abort = ABORTIDX_UNSUPPORTED_ACCESS;
            }
#else
                abort = ABORTIDX_UNSUPPORTED_ACCESS;
#endif
            
            if ( abort == 0 )
            {
#if SEGMENTED_SDO_SUPPORTED
                if ( segTransfer )
                {
                    bSdoSegFollows         = TRUE;
                    bSdoSegLastToggle     = 1;
#if COMPLETE_ACCESS_SUPPORTED
                    bSdoSegAccess             = bCompleteAccess;
#endif
                    nSdoSegIndex             = index;
                    nSdoSegSubindex         = subindex;
                    pSdoSegObjEntry        = pObjEntry;
                    if ( command == SDOSERVICE_INITIATEUPLOADREQ )
                        nSdoSegCompleteSize    = objLength;
                    else
                        nSdoSegCompleteSize    = dataSize;

                    if (pSdoSegData != NULL)
                    {
                        FREEMEM( (void VARMEM *) pSdoSegData);
                    }

                    pSdoSegData = (UINT8 VARMEM *) ALLOCMEM( nSdoSegCompleteSize );

                    if ( pSdoSegData == NULL )
                        abort = ABORTIDX_OUT_OF_MEMORY;
                    else
                    {
                        if ( command == SDOSERVICE_INITIATEUPLOADREQ )
                        {
                            /* Segmented Upload */
                            abort = OBJ_Read( index, subindex, objLength, pObjEntry, (UINT16 MBXMEM *) pSdoSegData, bCompleteAccess );
                            if ( abort == 0 )
                            {
                                MBXMEMCPY( ((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoInd)->Data, pSdoSegData, dataSize );
                                nSdoSegService    = SDOSERVICE_UPLOADSEGMENTREQ;
                            }
#if SDO_RES_INTERFACE
                            else if ( abort == ABORTIDX_WORKING )
                            {
                                /* the application generates the SDO-Response later on by calling SDOS_SdoRes */
                                bSdoInWork = TRUE;
                                /* we have to store the buffer and the response header */
                                pSdoResStored = pSdoInd;
                                pSdoResStored->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    = (sdoHeader & (SDOHEADER_COMPLETEACCESS | SDOHEADER_COMMAND));
                                nSdoSegService    = SDOSERVICE_UPLOADSEGMENTREQ;
                                return 0;
                            }
#endif
                        }
                        else
                        {
                            /* Segmented Download */
                            MBXMEMCPY( pSdoSegData, ((TINITSDODOWNLOADNORMREQMBX MBXMEM *) pSdoInd)->Data, mbxSize-DOWNLOAD_NORM_REQ_SIZE );            
                            nSdoSegService    = SDOSERVICE_DOWNLOADSEGMENTREQ;
                            dataSize = (mbxSize-DOWNLOAD_NORM_REQ_SIZE);
                        }
                        
                        nSdoSegBytesToHandle = dataSize;
                    }
                }
                else
#endif // SEGMENTED_SDO_SUPPORTED
                { 
#if SEGMENTED_SDO_SUPPORTED
#if SDO_RES_INTERFACE
                    if ( objLength == 0 )
                    {
                        /* the objLength is not known, therefore the variables for a possible segmented transfer 
                            should be initialized */
                        nSdoSegIndex             = index;
                        nSdoSegSubindex         = subindex;
                        pSdoSegObjEntry        = pObjEntry;
                    }
#endif // SDO_RES_INTERFACE
#endif // SEGMENTED_SDO_SUPPORTED
                    if ( command == SDOSERVICE_INITIATEUPLOADREQ )
                    {
                        /* Expedited or Normal Upload */
                        abort = OBJ_Read( index, subindex, objLength, pObjEntry, pData, bCompleteAccess );
#if SDO_RES_INTERFACE
                        if ( abort == ABORTIDX_WORKING )
                        {
                            /* the application generates the SDO-Response later on by calling SDOS_SdoRes */
                            bSdoInWork = TRUE;
                            /* we have to store the buffer and the response header */
                            pSdoResStored = pSdoInd;
                            pSdoResStored->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    = (sdoHeader & (SDOHEADER_COMPLETEACCESS | SDOHEADER_COMMAND));
                            return 0;
                        }
#endif // SDO_RES_INTERFACE
                    }
                    else
                    {
                        /* Expedited or Normal Download */
                        abort = OBJ_Write( index, subindex, dataSize, pObjEntry, pData, bCompleteAccess );
#if SDO_RES_INTERFACE
                        if ( abort == ABORTIDX_WORKING )
                        {
                            /* the application generates the SDO-Response later on by calling SDOS_SdoRes */
                            bSdoInWork = TRUE;
                            /* we have to store the buffer and the response header */
                            pSdoResStored = pSdoInd;
                            pSdoResStored->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET]    = (sdoHeader & (SDOHEADER_COMPLETEACCESS | SDOHEADER_COMMAND));
                            return 0;
                        }
#endif // SDO_RES_INTERFACE
                    }
                } /* else if ( objLength == 0 ) */
            } /* if ( abort == 0 ) */

        }
        else
        {
            abort = ABORTIDX_OBJECT_NOT_EXISTING;
            if ((index>=MIN_SPECIAL_CONFIG_SDO_INDEX) &&(index<=MAX_SPECIAL_CONFIG_SDO_INDEX))
            {
                abort = 0;
            }
        }
        break;

#if SEGMENTED_SDO_SUPPORTED
    case SDOSERVICE_DOWNLOADSEGMENTREQ:        
    case SDOSERVICE_UPLOADSEGMENTREQ:        
        if ( command == nSdoSegService )
        {
            if ( command == SDOSERVICE_DOWNLOADSEGMENTREQ )
                abort = SdoDownloadSegmentInd( (TDOWNLOADSDOSEGREQMBX MBXMEM *) pSdoInd );
            else
                abort = SdoUploadSegmentInd( (TUPLOADSDOSEGREQMBX MBXMEM *) pSdoInd );
        }
        else
            abort = ABORTIDX_COMMAND_SPECIFIER_UNKNOWN;
        break;

#endif
    default:
        abort = ABORTIDX_COMMAND_SPECIFIER_UNKNOWN;
        break;
    }

    /*  type cast was added because of warning */
    SdoRes(abort, command, (UINT8) (sdoHeader & SDOHEADER_COMPLETEACCESS), (UINT16) dataSize, objLength, pSdoInd);

    return 0;
}

#if SDO_RES_INTERFACE
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    abort                    result of the SDO access
 \param    completeAccess        indicates if complete access was requested
 \param    dataSize                size of the object data send with the response
 \param    objLength            complete size of the object
 \param     pSdoRes                Pointer to the mailbox buffer
 
 \brief    This function is called when a SDO response shall be sent
*////////////////////////////////////////////////////////////////////////////////////////

void SDOS_SdoRes(UINT8 abort, UINT32 objLength, UINT16 MBXMEM *pData)
{
    UINT16 dataSize = 0;

    if (bSdoInWork)
    {
        /* SDO-Response is expected */
        UINT8 command = pSdoResStored->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET] & SDOHEADER_COMMAND;
        UINT8 completeAccess = pSdoResStored->SdoHeader.Sdo[SDOHEADER_COMMANDOFFSET] & SDOHEADER_COMPLETEACCESS;

        if ( command == SDOSERVICE_INITIATEUPLOADREQ )
        {
#if SEGMENTED_SDO_SUPPORTED
            /* dataSize contains the available size in one mailbox */
            dataSize = u16SendMbxSize - SIZEOF(UMBXHEADER) - UPLOAD_NORM_RES_SIZE;
            if ( dataSize < objLength )
            {
                /* Segmented Upload, the variables for the segmented transfer should be initialized */
                bSdoSegFollows         = TRUE;
                bSdoSegLastToggle     = 1;
#if COMPLETE_ACCESS_SUPPORTED
                bSdoSegAccess             = completeAccess;
#endif
                nSdoSegCompleteSize    = objLength;
                nSdoSegService            = SDOSERVICE_UPLOADSEGMENTREQ;
                pSdoSegData                = (UINT8 VARMEM *) pData;
                /* the first segment shall be copied */
                MBXMEMCPY(((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoResStored)->Data, pData, dataSize);
            }
            else
#endif
            if ( (objLength <= 4) && (objLength > 0) )
            {
                /* Expedited response */
                if ( pData != ((TINITSDOUPLOADEXPRESMBX MBXMEM *) pSdoResStored)->Data )
                {
                    /* the data is not in the response buffer yet, it shall be copied */
                    MBXMEMCPY(((TINITSDOUPLOADEXPRESMBX MBXMEM *) pSdoResStored)->Data, pData, objLength);
                }
            }
            else
            {
                /* Expedited response */
                if ( pData != ((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoResStored)->Data )
                {
                    /* the data is not in the response buffer yet, it shall be copied */
                    MBXMEMCPY(((TINITSDOUPLOADNORMRESMBX MBXMEM *) pSdoResStored)->Data, pData, objLength);
                }
            }            
        }

        /* SDO access is finished, send the response */
        bSdoInWork = FALSE;
        SdoRes(abort, command, completeAccess, dataSize, objLength, pSdoResStored);
    }
}
#endif // SDO_RES_INTERFACE


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pCoeMbx            Pointer to the received mailbox data from the master.
 \param    bNextFragment    Is TRUE if a fragment of this service was send before.

 \return    Indicates if an error occured while the operation ( good = 0 ).

 \brief    This function is called when a SDO-Info request service
            is received from the master and calls depending from
            the opcode the concerning function.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 SDOS_SdoInfoInd( TSDOINFORMATION MBXMEM *pSdoInfoInd )
{                                                                                 
    UINT8 abort = 0;
    /* the variable opCode contains the requested SDO Information type */
    UINT8 opCode = pSdoInfoInd->SdoHeader.InfoHead.b[INFOHEAD_OFFS_OPCODE] & INFOHEADER_OPCODEMASK;
    OBJCONST TOBJECT OBJMEM * pObjEntry;
    UINT16 index;
    UINT8 flags = COE_SERVICE;

    /* it has to be checked if the mailbox protocol is correct, the sent mailbox data length has to 
       great enough for the service haeder of the requested SDO Information type */
    if ( opCode == SDOINFOSERVICE_ENTRYDESCRIPTION_Q )
    {
/*ECATCHANGE_START(V4.40) SDO1*/
        if ( pSdoInfoInd->MbxHeader.Word[MBX_OFFS_LENGTH] < SIZEOF_SDOINFOENTRYREQSTRUCT )
/*ECATCHANGE_END(V4.40) SDO1*/
            return MBXERR_SIZETOOSHORT;
    }
    else
    {
        if ( pSdoInfoInd->MbxHeader.Word[MBX_OFFS_LENGTH] < SIZEOF_SDOINFOLISTSTRUCT )
            return MBXERR_SIZETOOSHORT;
    }

    switch ( opCode )
    {
    case SDOINFOSERVICE_OBJDICTIONARYLIST_Q:
        /* an object list is requested, check if the list type is supported */
        if ( SWAPWORD(pSdoInfoInd->SdoHeader.Data.List.ListType) <= INFO_LIST_TYPE_MAX )
        {
            UINT16 size = 0;
            /* the variable listType contains the requested listType */
            UINT8 listType = (UINT8) SWAPWORD(pSdoInfoInd->SdoHeader.Data.List.ListType);

            /* the SDO Information Header has to be stored because this function will be
               called again if the response could not be sent with one mailbox service, the
               variable nSdoInfoFragmentsLeft is 0 zero for the first call and unequal 0
               for the following calls */
            MBXMEMCPY(aSdoInfoHeader, pSdoInfoInd, SIZEOF(aSdoInfoHeader));
            if ( listType-- == 0 )
            {
                /* List-Type 0: length of the lists */
                UINT8 i;

                /* the needed mailbox size for List-Type 0 response is just 24 bytes, the mailbox has always
                   to be at least 24 bytes to support the SDO Information service */
#if SEGMENTED_SDO_SUPPORTED
                nSdoInfoFragmentsLeft = 0;
#endif
                for (i = 0; i < INFO_LIST_TYPE_MAX; i++)
                {
                    UINT16 n = OBJ_GetNoOfObjects(i);

                    /* copy the number of objects of the list type in the SDO Information response */
                    ((UINT16 MBXMEM *) &pSdoInfoInd->CoeHeader)[(SIZEOF_SDOINFOLISTSTRUCT>>1)+i] = SWAPWORD(n);
                }
                
                /* size of the mailbox service response */
                size = (INFO_LIST_TYPE_MAX << 1) + SIZEOF_SDOINFOLISTSTRUCT;
            }
            else
            {
                /* object list with indexes is requested */
                UINT16 MBXMEM * pData;
                UINT16 n = 0;

#if SEGMENTED_SDO_SUPPORTED
                if ( nSdoInfoFragmentsLeft )
                {
                    /* the next fragment of the SDO Information response shall be sent */
                    /* initialize size with the maximum size to be sendable with one mailbox service */
                    size = u16SendMbxSize - SIZEOF_SDOINFO - SIZEOF(UMBXHEADER);
                    /* initialize pData with the pointer where the fragment has to be copied */
                    pData = &((UINT16 MBXMEM *) &pSdoInfoInd->CoeHeader)[SIZEOF_SDOINFO>>1];
                    /* initialize index with the next index to be sent */
                    index = nSdoInfoIndex;
                    /* decrement the number of fragments to be sent */
                    nSdoInfoFragmentsLeft--;
                }
                else
#endif
                {
                    /* the first fragment of the SDO Information response has to be sent */
                    /* get the number of objects of the requested object list */
                    n = OBJ_GetNoOfObjects(listType);
                    /* we start with index 0x1000 */
                    index = 0x1000;
                    /* initialize size with the maximum size to be sendable with one mailbox service */
                    size = u16SendMbxSize - SIZEOF_SDOINFOLISTSTRUCT - SIZEOF(UMBXHEADER);
                    /* initialize pData with the pointer where the fragment has to be copied */
                    pData = &((UINT16 MBXMEM *) &pSdoInfoInd->CoeHeader)[SIZEOF_SDOINFOLISTSTRUCT>>1];
                    /* check how many fragments has to be sent */
                    if ( ((n<<1)-1) > size)
#if SEGMENTED_SDO_SUPPORTED
                    {
                        // did we need more than one mailboxframe to send the data?
                        // first malboxframe is 2 bytes smaller than mailboxfragments because we need the space
                        // to transmite the listtype
                        // free mailboxspace is 2 byte bigger in CoE fragment cause the space for the listtype could be
                        // used for data
                        nSdoInfoFragmentsLeft = ((n<<1)-1)/size;
                    }
                    else
                    {
                        nSdoInfoFragmentsLeft = 0;
                    }
#else
                    {
                        abort = ABORTIDX_UNSUPPORTED_ACCESS;
                    }
#endif
                }

                /* get the next part of the requested object list */
/*ECATCHANGE_START(V4.40) COE1*/
                size = OBJ_GetObjectList(listType, &index, size, pData,&abort);
/*ECATCHANGE_END(V4.40) COE1*/

                /* store index for next fragment */
                nSdoInfoIndex = index;
                /* size contains before the instruction the size still available in the mailbox buffer 
                    and shall contain the size of the mailbox response data after the next instruction */
                size = u16SendMbxSize - size - SIZEOF(UMBXHEADER);
            }

            /* size of the mailbox response data */
            pSdoInfoInd->MbxHeader.Word[MBX_OFFS_LENGTH]    = size;

/*ECATCHANGE_START(V4.40) COE1*/
            if(abort == 0)
            {
/*ECATCHANGE_END(V4.40) COE1*/

#if !SEGMENTED_SDO_SUPPORTED
                pSdoInfoInd->SdoHeader.FragmentsLeft             = 0;
#else
                /* number of fragments still has to be sent */
                pSdoInfoInd->SdoHeader.FragmentsLeft             = SWAPWORD(nSdoInfoFragmentsLeft);

                if (nSdoInfoFragmentsLeft)
                {
                    /* there still are fragments to be sent, 
                       the InComplete flag in the SDO Information response has to be sent */
                    ((UINT8 MBXMEM *) &pSdoInfoInd->SdoHeader)[INFOHEAD_OFFS_OPCODE] = SDOINFOSERVICE_OBJDICTIONARYLIST_S | SDOINFOSERVICE_INCOMPLETE;
                    /* the FRAGMENTS_FOLLOW flag has to be set for the function MBX_MailboxSendReq to 
                       indicate the mailbox handler that still fragments has to be sent so that this
                        function shall be called again from COE_ContinueInd when the actual mailbox buffer
                        was sent */
                    flags = FRAGMENTS_FOLLOW | COE_SERVICE;
                }
                else
#endif
                {
                    ((UINT8 MBXMEM *) &pSdoInfoInd->SdoHeader)[INFOHEAD_OFFS_OPCODE] = SDOINFOSERVICE_OBJDICTIONARYLIST_S;
                }
            }
        }
        break;

    case SDOINFOSERVICE_OBJDESCRIPTION_Q:
    case SDOINFOSERVICE_ENTRYDESCRIPTION_Q:
        /* get the requested index */
        index = SWAPWORD(pSdoInfoInd->SdoHeader.Data.Obj.Index);
        /* get the object handle of the requested index */
        pObjEntry = OBJ_GetObjectHandle( index );

        if ( pObjEntry )
        {
            /* object exists */
            UINT16 size = 0;
            if ( opCode == SDOINFOSERVICE_OBJDESCRIPTION_Q )
            {
                /* object description is requested */
#if MOTOROLA_FORMAT
                OBJCONST TSDOINFOOBJDESC OBJMEM *pObjDesc = OBJ_GetObjDesc(pObjEntry);
                pSdoInfoInd->SdoHeader.Data.Obj.Res.DataType = SWAPWORD(pObjDesc->DataType);
                pSdoInfoInd->SdoHeader.Data.Obj.Res.ObjFlags = SWAPWORD(pObjDesc->ObjFlags);
#else
                OBJTOMBXMEMCPY(&pSdoInfoInd->SdoHeader.Data.Obj.Res, OBJ_GetObjDesc(pObjEntry), SIZEOF(TSDOINFOOBJDESC));
#endif
                /* the mailbox should be big enough that the maximum object description
                   fits in the mailbox (the fragmentation is not done in the sample code),
                    so it will be checked only if the object description fits */
                size = OBJ_GetDesc(index, 0, pObjEntry, NULL) + SIZEOF_SDOINFOOBJSTRUCT;

                if ( size > (u16SendMbxSize - SIZEOF(UMBXHEADER)) )
                {
                    /* size of the object description does not fit in the mailbox, 
                       the object description will be sent without the name */
/*ECATCHANGE_START(V4.40) SDO1*/
                    size = SIZEOF_SDOINFOOBJSTRUCT;
/*ECATCHANGE_END(V4.40) SDO1*/
                }
                else
                {
                    /* object description fits in the mailbox, get the name of the object */
                    size = OBJ_GetDesc(index, 0, pObjEntry, ((UINT16 MBXMEM *) &(&pSdoInfoInd->SdoHeader.Data.Obj.Res)[1])) + SIZEOF_SDOINFOOBJSTRUCT;
                }
            }
            else
            {
                /* entry description is requested,
                   get the requested subindex */
#if BYTE_NOT_SUPPORTED
                UINT8 subindex = pSdoInfoInd->SdoHeader.Data.Entry.Info.b[ENTRY_OFFS_SUBINDEX] & ENTRY_MASK_SUBINDEX;
#else
                UINT8 subindex = pSdoInfoInd->SdoHeader.Data.Entry.Info.b[ENTRY_OFFS_SUBINDEX];
#endif
                /* get the maximum subindex */
                UINT8 maxSubindex = (OBJ_GetObjDesc(pObjEntry)->ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
                

                if ( subindex <= maxSubindex )
                {
                    /* requested subindex is not too great */
                    /* get the entry description of the requested entry */
#if MOTOROLA_FORMAT
                    OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntryDesc = OBJ_GetEntryDesc(pObjEntry, subindex);
                    pSdoInfoInd->SdoHeader.Data.Entry.Res.DataType = SWAPWORD(pEntryDesc->DataType);
                    pSdoInfoInd->SdoHeader.Data.Entry.Res.BitLength = SWAPWORD(pEntryDesc->BitLength);
                    pSdoInfoInd->SdoHeader.Data.Entry.Res.ObjAccess = SWAPWORD(pEntryDesc->ObjAccess);
#else
                    OBJTOMBXMEMCPY(&pSdoInfoInd->SdoHeader.Data.Entry.Res, OBJ_GetEntryDesc(pObjEntry, subindex), SIZEOF(TSDOINFOENTRYDESC));
#endif
                    /* the transmission of the value info is not supported yet of the sample code */
#if BYTE_NOT_SUPPORTED
                    pSdoInfoInd->SdoHeader.Data.Entry.Info.b[ENTRY_OFFS_VALUEINFO] &= ~ENTRY_MASK_VALUEINFO;    
#else
                    pSdoInfoInd->SdoHeader.Data.Entry.Info.b[ENTRY_OFFS_VALUEINFO] = 0;    
#endif
                    if ( (OBJ_GetObjDesc(pObjEntry)->ObjFlags & OBJDEF_ARRAYRECORD) && (subindex == 0) )
                    {
                        OBJTOMBXSTRCPY( ((UINT16 MBXMEM *) &(&pSdoInfoInd->SdoHeader.Data.Entry.Res)[1]), aSubindexDesc, SIZEOF(aSubindexDesc) );
/*ECATCHANGE_START(V4.40) SDO1*/
                            size = 12 + SIZEOF_SDOINFO + SIZEOF(TSDOINFOENTRY); // 12 Length of "SubIndex 000"
/*ECATCHANGE_END(V4.40) SDO1*/
                    }
                    else
                    {
                        /* the mailbox should be big enough that the maximum entry description
                           fits in the mailbox (the fragmentation is not done in the sample code),
                            so it will be checked only if the entry description fits */
/*ECATCHANGE_START(V4.40) SDO1*/
                        size = OBJ_GetDesc(index, subindex, pObjEntry, NULL) + SIZEOF_SDOINFO + SIZEOF(TSDOINFOENTRY);
/*ECATCHANGE_END(V4.40) SDO1*/
                        if ( size > (u16SendMbxSize - SIZEOF(UMBXHEADER)) )
                        {
                            /* size of the object description does not fit in the mailbox, 
                               the object description will be sent without the name */
/*ECATCHANGE_START(V4.40) SDO1*/
                            size =  SIZEOF_SDOINFO + SIZEOF(TSDOINFOENTRY);
/*ECATCHANGE_END(V4.40) SDO1*/
                        }
                        else
                        {
                            /* object description fits in the mailbox, get the name of the entry */
/*ECATCHANGE_START(V4.40) SDO1*/
                            size = OBJ_GetDesc(index, subindex, pObjEntry, ((UINT16 MBXMEM *) &(&pSdoInfoInd->SdoHeader.Data.Entry.Res)[1])) + SIZEOF_SDOINFO + SIZEOF(TSDOINFOENTRY);
/*ECATCHANGE_END(V4.40) SDO1*/
                        }
                    }
                }
                else
                    abort = ABORTIDX_SUBINDEX_NOT_EXISTING;
            }

            if ( abort == 0 )
            {
                {
                    /* for the object and entry description the sample code does not support the fragmentation, 
                       the mailbox has to be big enough */
                    pSdoInfoInd->SdoHeader.FragmentsLeft = 0;
                    /* store the size of the mailbox data in the mailbox buffer */
                    pSdoInfoInd->MbxHeader.Word[MBX_OFFS_LENGTH] = size;
                    /* set the opCode of the SDO Information response */
                    ((UINT8 MBXMEM *) &pSdoInfoInd->SdoHeader)[INFOHEAD_OFFS_OPCODE] = opCode+1;
                }
            }
        }
        else
            abort = ABORTIDX_OBJECT_NOT_EXISTING;
        break;
    default:
        abort = ABORTIDX_COMMAND_SPECIFIER_UNKNOWN;
    }

    if ( abort )
    {
        /* send a SDO Information Error response */
        pSdoInfoInd->MbxHeader.Word[MBX_OFFS_LENGTH] = SIZEOF_SDOINFOERRORSTRUCT;
        ((UINT8 MBXMEM *) &pSdoInfoInd->SdoHeader)[INFOHEAD_OFFS_OPCODE] = SDOINFOSERVICE_ERROR_Q;
        pSdoInfoInd->SdoHeader.FragmentsLeft = 0;
#if MOTOROLA_16BIT
        ((UINT16 MBXMEM *) &pSdoInfoInd->SdoHeader.Data.Error.ErrorCode)[0] = ((const UINT16 *) &cAbortCode[abort])[1];
        ((UINT16 MBXMEM *) &pSdoInfoInd->SdoHeader.Data.Error.ErrorCode)[1] = ((const UINT16 *) &cAbortCode[abort])[0];
#else
        pSdoInfoInd->SdoHeader.Data.Error.ErrorCode = SWAPDWORD(cAbortCode[abort]);
#endif

#if SEGMENTED_SDO_SUPPORTED
        nSdoInfoFragmentsLeft = 0;
#endif
    }

    if (MBX_MailboxSendReq((TMBX MBXMEM *) pSdoInfoInd, flags) != 0)
    {
        /* if the mailbox response could not be sent (or stored), the response will be
           stored in the variable pCoeSendStored and will be sent automatically
            from the mailbox handler (COE_ContinueInd) when the send mailbox will be read
            the next time from the master */
        pCoeSendStored = (TMBX MBXMEM *) pSdoInfoInd;
    }

    return 0;
}

/** @} */

#endif /* COE_SUPPORTED */
