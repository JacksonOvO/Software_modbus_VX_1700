/** 
\defgroup foeappl foeappl.c: FoE (File Access over EtherCAT) - application interface
\brief This file contains an example how to use the FoE services\n
\brief Changes to version V4.11:\n
\brief V4.20 FOE 2: Add File store compiler switch
\brief V4.20 FOE 1: Removed FILESUPPORT
\brief V4.11 FOE 1: nFileWriteOffset is now a 32bit variable to extend the maximum file size\n
\brief Changes to version V3.20:\n
\brief V4.10 FOE 1-14: Filetransfer over FoE: Files can be read and stored to harddisk
\brief                      without any filesizelimitation (FILESUPPORT must defined)


\version 4.20
\date    12.06.2009
*/

//---------------------------------------------------------------------------------------
/**
\ingroup foeappl    
\file foeappl.c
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

#define _FOEAPPL_ 1
    #include "foeappl.h"
#undef _FOEAPPL_
#define _FOEAPPL_ 0

#include "ecatfoe.h"
#if BOOTSTRAPMODE_SUPPORTED
#include "bootmode.h"
#endif

/*-----------------------------------------------------------------------------------------
------    
------    internal Types and Defines
------    
-----------------------------------------------------------------------------------------*/

    #define    MAX_FILE_NAME_SIZE    16

/*-----------------------------------------------------------------------------------------
------  
------    Module internal function declarations
------    
-----------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------
------    
------    Module internal variable definitions
------    
-----------------------------------------------------------------------------------------*/
UINT32             nFileSize;
UINT32             nFileWriteOffset;
#if FOE_SAVE_FILES
CHAR             aFileName[MAX_FILE_NAME_SIZE];
UINT8 MBXMEM     aFileData[MAX_FILE_SIZE];
#endif
#if BOOTSTRAPMODE_SUPPORTED
const UINT16 HUGE aFirmwareDownloadHeader[4] = {0x4345,0x5441,0x5746,0x5F5F}; // "ECATFW__"

#endif
/*-----------------------------------------------------------------------------------------
------  
------    Functions
------    
-----------------------------------------------------------------------------------------*/
/**
\addtogroup foeappl
@{
*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pName         pointer to the name of the file
            nameSize        length of the file name
            pData            pointer to the response data
            password        password for the file read

 \return size of the data to be sent, busy or an error code
            1..MAX_FILE_SIZE (size of data to be sent)
            FOE_MAXBUSY-100 (0%)    (busy)
            FOE_MAXBUSY (100%) (busy)
            ECAT_FOE_ERRCODE_NOTDEFINED (error)        
            ECAT_FOE_ERRCODE_NOTFOUND (error)            
            ECAT_FOE_ERRCODE_ACCESS    (error)            
            ECAT_FOE_ERRCODE_DISKFULL (error)            
            ECAT_FOE_ERRCODE_ILLEGAL (error)            
            ECAT_FOE_ERRCODE_PACKENO (error)            
            ECAT_FOE_ERRCODE_EXISTS    (error)            
            ECAT_FOE_ERRCODE_NOUSER    (error)            

 \brief    The function starts a file reading

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 FOE_Read(UINT16 MBXMEM * pName, UINT16 nameSize, UINT16 MBXMEM * pData, UINT32 password)
{
#if FOE_SAVE_FILES
    UINT16 i    = 0;
    UINT16 size = 0;

    /* for test only the written file name can be read */
    for (i = 0; i < nameSize; i++)
    {
        if ( ((UINT8 MBXMEM *) pName)[i] != aFileName[i] )
            /* file name not found */
            return ECAT_FOE_ERRCODE_NOTFOUND;
    }

    if ( nFileSize >= (u16SendMbxSize-SIZEOF(TFOEHEADER)-SIZEOF(UMBXHEADER)) )
        size = (u16SendMbxSize-SIZEOF(TFOEHEADER)-SIZEOF(UMBXHEADER));
    else
        size = (unsigned short) nFileSize;

    MBXMEMCPY(pData, aFileData, size);

    return size;
#else
    return ECAT_FOE_ERRCODE_NOTFOUND;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pName         pointer to the name of the file
            nameSize        length of the file name
            password        password for the file read

 \return okay, busy or an error code
            0 (okay)
            FOE_MAXBUSY-100 (0%)    (busy)
            FOE_MAXBUSY (100%) (busy)
            ECAT_FOE_ERRCODE_NOTDEFINED (error)        
            ECAT_FOE_ERRCODE_NOTFOUND (error)            
            ECAT_FOE_ERRCODE_ACCESS    (error)            
            ECAT_FOE_ERRCODE_DISKFULL (error)            
            ECAT_FOE_ERRCODE_ILLEGAL (error)            
            ECAT_FOE_ERRCODE_PACKENO (error)            
            ECAT_FOE_ERRCODE_EXISTS    (error)            
            ECAT_FOE_ERRCODE_NOUSER    (error)            

 \brief    The function starts a file writing

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 FOE_Write(UINT16 MBXMEM * pName, UINT16 nameSize, UINT32 password)
{
#if BOOTSTRAPMODE_SUPPORTED
    if ( ( nameSize >= SIZEOF(aFirmwareDownloadHeader) ) 
        &&( pName[0] == aFirmwareDownloadHeader[0] )
        &&( pName[1] == aFirmwareDownloadHeader[1] )
        &&( pName[2] == aFirmwareDownloadHeader[2] )
        )
    {
        if ( bBootMode )
        {
            BL_StartDownload(password);
            return 0;
        }
        else
            return ECAT_FOE_ERRCODE_BOOTSTRAPONLY;
    }
    else
    if ( bBootMode )
        return ECAT_FOE_ERRCODE_NOTINBOOTSTRAP;
    else 
#endif
#if FOE_SAVE_FILES
    if ( nameSize < MAX_FILE_NAME_SIZE )
    {
        /* for test every file name can be written */
        MBXMEMCPY(aFileName, pName, nameSize);
        MBXMEMCPY(aFileName+nameSize, "\0", 1); //Abschlusszeichen


        nFileWriteOffset = 0;
        nFileSize = 0;
        return 0;
    }
    else
        return ECAT_FOE_ERRCODE_DISKFULL;
#else
        return 0;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     pData         received file data
            Size            length of received file data

 \return okay, busy or an error code
            0 (okay)
            FOE_MAXBUSY-100 (0%)    (busy)
            FOE_MAXBUSY (100%) (busy)
            ECAT_FOE_ERRCODE_NOTDEFINED (error)        
            ECAT_FOE_ERRCODE_NOTFOUND (error)            
            ECAT_FOE_ERRCODE_ACCESS    (error)            
            ECAT_FOE_ERRCODE_DISKFULL (error)            
            ECAT_FOE_ERRCODE_ILLEGAL (error)            
            ECAT_FOE_ERRCODE_PACKENO (error)            
            ECAT_FOE_ERRCODE_EXISTS    (error)            
            ECAT_FOE_ERRCODE_NOUSER    (error)            

 \brief    The function is called to write the next part of a file

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 FOE_Data(UINT16 MBXMEM * pData, UINT16 Size)
{
#if BOOTSTRAPMODE_SUPPORTED
    if ( bBootMode )
    {
        return BL_Data(pData, Size);
    }
    else
#endif
#if FOE_SAVE_FILES
        if((nFileWriteOffset + Size) > FOE_MAXDATA)
            return ECAT_FOE_ERRCODE_DISKFULL;

        if ( Size )
        {

                MBXMEMCPY(&aFileData[nFileWriteOffset], pData, Size);
        }
#endif
        if ( Size == (u16ReceiveMbxSize-SIZEOF(UMBXHEADER)-SIZEOF(TFOEHEADER)) )
        {
            /* FoE-Data services will follow */
            nFileWriteOffset += Size;
            return 0;
        }
        else
        {
            /* last part of the file is written */
            nFileSize = nFileWriteOffset + Size;
            nFileWriteOffset = 0;

            return FOE_ACKFINISHED;
        }


}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     fileOffset    offset of the next file data to be sent
             pData         buffer for file data to be sent

 \return size of the data to be sent, busy or an error code
            0 (all data was sent before)
            1..MAX_FILE_SIZE (size of data to be sent)
            FOE_MAXBUSY-100 (0%)    (busy)
            FOE_MAXBUSY (100%) (busy)
            ECAT_FOE_ERRCODE_NOTDEFINED (error)        
            ECAT_FOE_ERRCODE_NOTFOUND (error)            
            ECAT_FOE_ERRCODE_ACCESS    (error)            
            ECAT_FOE_ERRCODE_DISKFULL (error)            
            ECAT_FOE_ERRCODE_ILLEGAL (error)            
            ECAT_FOE_ERRCODE_PACKENO (error)            
            ECAT_FOE_ERRCODE_EXISTS    (error)            
            ECAT_FOE_ERRCODE_NOUSER    (error)            

 \brief    The function is called when the reading of a part of a file is acknowledged

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 FOE_Ack(UINT32 fileOffset, UINT16 MBXMEM * pData)
{
#if FOE_SAVE_FILES
    if ( fileOffset < nFileSize )
    {
        /* send next part of the file */
        UINT32 size;
        UINT32 sendSize = nFileSize-fileOffset;

        if ( sendSize >= (u16SendMbxSize-SIZEOF(TFOEHEADER)-SIZEOF(UMBXHEADER)) )
        {
            size = (u16SendMbxSize-SIZEOF(TFOEHEADER)-SIZEOF(UMBXHEADER));
        }
        else
        {
            size = sendSize;
        }
        MBXMEMCPY(pData, &aFileData[fileOffset], size);
        return ((UINT16) size);
    }
    else if ( fileOffset == nFileSize )
    {
        /* file transfer is finished */
        return 0; // size = 0
    }
    else
        return ECAT_FOE_ERRCODE_ILLEGAL;
#else
return 0; 
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     done            shows how much of the busy action is done
             fileOffset    offset of the next file data to be sent
             pData         buffer for file data to be sent

 \return size of the data to be sent, busy or an error code
            0 (all data was sent before)
            1..MAX_FILE_SIZE (size of data to be sent)
            FOE_MAXBUSY-100 (0%)    (busy)
            FOE_MAXBUSY (100%) (busy)
            ECAT_FOE_ERRCODE_NOTDEFINED (error)        
            ECAT_FOE_ERRCODE_NOTFOUND (error)            
            ECAT_FOE_ERRCODE_ACCESS    (error)            
            ECAT_FOE_ERRCODE_DISKFULL (error)            
            ECAT_FOE_ERRCODE_ILLEGAL (error)            
            ECAT_FOE_ERRCODE_PACKENO (error)            
            ECAT_FOE_ERRCODE_EXISTS    (error)            
            ECAT_FOE_ERRCODE_NOUSER    (error)            

 \brief    The function is called when the reading of a part of a file should be repeated

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 FOE_Busy(UINT16 done, UINT32 fileOffset, UINT16 MBXMEM * pData)
{
    /* send last part again */
    return FOE_Ack(fileOffset, pData);
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     errorCode    error code

 \brief    The function is called when a file transfer is aborted from the other station

*////////////////////////////////////////////////////////////////////////////////////////

void FOE_Error(UINT32 errorCode)
{
#if FOE_SAVE_FILES
    if ( nFileWriteOffset )
    {
        /* no file is stored */
        memset(aFileName, 0, MAX_FILE_NAME_SIZE);
        nFileWriteOffset = 0;
        nFileSize = 0;
    }
#endif
}



#endif // FOE_SUPPORTED
/** @} */
