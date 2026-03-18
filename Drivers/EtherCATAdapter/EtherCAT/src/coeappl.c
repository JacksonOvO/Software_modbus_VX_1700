/** 
\defgroup coeappl coeappl.c: CoE (CANopen over EtherCAT) - application interface
\brief This file contains an example for CoE services and the CoE object dictionary\n
\brief Changes to version V4.30:\n
\brief V4.40 COE 6: change dynamic object dictionary handling
\brief V4.40 CiA402 2: enable freerun Sync Mode for CiA402 Device (The motion controller application will only be triggered if DC Synchronisation is disabled)
\brief V4.40 COE5: move identification and synchronisation object values to ecat_def.h
\brief V4.40 DIAG1: Add diagnosis object 0x10F3
\brief V4.40 OBJ3: Update the global object dictionary pointer if a new list head is added
\brief V4.40 COE4: Prevent access NULL pointer
\brief V4.40 SYNC1: Initialize 0x1C3x objects
\brief V4.40 HW1: Add (adapt) objects for FC1100 support
\brief Changes to version V4.20:\n
\brief V4.30 OBJ 3: Handle object dictionary in double link list
\brief V4.30 OBJ 2: General EtherCAT device objects are moved from chnappl.h to coeappl.c
\brief V4.30 SYNC: set 0x1C32:05; 0x1C33:05 (minCyleTime) to MIN_PD_CYCLE_TIME
                    (should be set dynamic if required)
\brief V4.30 PDO: rename PDO specific function calls
                    (PDO specific functions are moved to ecatappl.c)
\brief V4.20 PIC24: Add EL9800_4 (PIC24) required source code
\brief V4.11 ECAT 1: C166: MinDelayTime renamed in CalcAndCopyTime\n
\brief Changes to version V4.07:\n
\brief V4.10 ECAT 1: To save and restore arrays in the object directory.
\brief                    The code to get the size of an array entry was changed.\n
\brief V4.10 COE 1:  The SM-Parameter were extended\n
\brief Changes to version V4.06:\n
\brief V4.07 COEAPPL 1: The PDO numbers were adapted according top the modular device profile,
\brief                        the PDO numbers increment now with every module (in chnappl.h)
\brief V4.07 COEAPPL 2: The example is working for the NIOS with the evaluation board DBC2C20 V1.2
\brief                        which is available by Altera\n
\brief V4.07 ECAT 1: The sources for SPI and MCI were merged (in ecat_def.h 
\brief                    set the switch MCI_HW to 1 when using the MCI,
\brief                    set the switch SPI_HW to 1 when using the SPI\n
\brief Changes to version V4.03:\n
\brief V4.04 SDO 1: The SDO interface was changed in that way that a SDO response
\brief              could be sent by the application to a later time. In that case
\brief                  the functions OBJ_Read and OBJ_Write shall return the value
\brief                  ABORTIDX_WORKING. To send the SDO response the new function SDOS_SdoRes
\brief                  has to be called by the application. While waiting for the call
\brief                  of SDOS_SdoRes the SDO interface will answer to another SDO request
\brief                  with the error MBXERR_SERVICEINWORK in the mailbox protocol. 
\brief                  In this example the reading and writing of object 0x8020 is delayed,
\brief                  the function SDOS_SdoRes will be called from COE_Main. 
\brief Changes to version V4.00:\n
\brief V4.01 COEAPPL 1: The object dictionary and the mapping functions are now defined
\brief                  in chnappl.h (chnappl.inc made problems with some developping tools)\n
\brief Changes to version V3.20:\n
\brief V4.00 COEAPPL 1: The object dictionary and the mapping functions are now defined
\brief                  in chnappl.c and were adapted to the modular device profile\n
\brief V4.00 COEAPPL 2: The handling of backup parameters was included according to
\brief                  the EtherCAT Guidelines and Protocol Enhancements Specification\n
\brief V4.00 COEAPPL 3: The handling of the TxPDO Toggle was included according to
\brief                  the EtherCAT Guidelines and Protocol Enhancements Specification\n
\brief V4.00 COEAPPL 4: The handling of the TxPDO State was included according to
\brief                  the EtherCAT Guidelines and Protocol Enhancements Specification\n
\brief V4.00 ECAT 1: The handling of the Sync Manager Parameter was included according to
\brief               the EtherCAT Guidelines and Protocol Enhancements Specification\n


\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup coeappl    
\file coeappl.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#include "objdef.h"

#define _COEAPPL_    1
#include "coeappl.h"
#undef _COEAPPL_
#define _COEAPPL_ 0

#define _OBJD_
#include "ecatappl.h"
#if DIAGNOSIS_SUPPORTED
/* ECATCHANGE_START(V4.40) DIAG1*/
#include "diag.h"
/* ECATCHANGE_END(V4.40) DIAG1*/
#endif
#undef _OBJD_
/*-----------------------------------------------------------------------------------------
------    
------    Backup Parameter
------    
-----------------------------------------------------------------------------------------*/
#if BACKUP_PARAMETER_SUPPORTED
#error "Backup functions need to be implemented"
/* the following functions has to be defined microcontroller specific */
void        EE_ResetFlashData(void);
UINT32     EE_GetChecksum(void);
UINT8     EE_IsDefaultDataInitialized(void);
void         EE_StoreDefaultData(void);
void         EE_LoadDefaultData(void);
void         EE_ReadWordsFromNonVolatileMemory(UINT16 HUGE *pDest, UINT16 srcOffset, UINT16 n);
UINT32     EE_WriteWordsToNonVolatileMemory(UINT16 destOffset, UINT16 HUGE * pSrc, UINT16 n);

/* the following fucntions are defined in this file */
void         InitDefaultEntries(void);
void         LoadBackupEntries(void);
void         StoreBackupEntries(void);
void         LoadDefaultEntries(void);
#endif //#if BACKUP_PARAMETER_SUPPORTED

#if SDO_RES_INTERFACE
BOOL        bWriteSettings;
BOOL        bReadSettings;
BOOL        bStoreCompleteAccess;
UINT8        u8StoreSubindex;
UINT32    u32StoreDataSize;
UINT16 MBXMEM *pStoreData;
#endif
extern TOBJECT    OBJMEM *gpSDOObjectDictionary ;
extern TOBJECT    OBJMEM *gpPDOObjectDictionary ;

/*-----------------------------------------------------------------------------------------
------    
------    Generic EtherCAT device object
------    
-----------------------------------------------------------------------------------------*/
/*Add Application specific Objects*/
#define _OBJD_
#if CiA402_DEVICE
#include "cia402appl.h"
#elif EL9800_APPLICATION
#include "el9800appl.h"
#endif 
#undef _OBJD_

/******************************************************************************
** Object Dictionary
******************************************************************************/
#if !STATIC_OBJECT_DIC
TOBJECT    OBJMEM * ObjDicList = NULL;

#else

#endif //#else #if !STATIC_OBJECT_DIC

/*-----------------------------------------------------------------------------------------
------  
------    Functions
------    
-----------------------------------------------------------------------------------------*/
/**
\addtogroup coeappl
@{
*/


#if 1  //test常用OBJ

/******************************************************************************
	** Object 0x1000
	******************************************************************************/
	/* ECATCHANGE_START(V4.40) COE5*/
	UINT32 u32Devicetype = (DEVICE_PROFILE_TYPE);
	/* ECATCHANGE_END(V4.40) COE5*/
	OBJCONST TSDOINFOENTRYDESC	OBJMEM sEntryDesc0x1000 = {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ};
	OBJCONST UCHAR OBJMEM aName0x1000[] = "Device type";
	
	/******************************************************************************
	** Object 0x1001
	******************************************************************************/
	UINT16 u16ErrorRegister = 0x0;
	OBJCONST TSDOINFOENTRYDESC	OBJMEM sEntryDesc0x1001 = {DEFTYPE_UNSIGNED8, 0x08, ACCESS_READ};
	OBJCONST UCHAR OBJMEM aName0x1001[] = "Error register";
	
	/******************************************************************************
	** Object 0x1008
	******************************************************************************/
	/* ECATCHANGE_START(V4.40) COE5*/
	CHAR acDevicename[] = DEVICE_NAME;
	/* ECATCHANGE_END(V4.40) COE5*/
	OBJCONST TSDOINFOENTRYDESC	OBJMEM sEntryDesc0x1008 = {DEFTYPE_VISIBLESTRING, BYTE2BIT(sizeof(acDevicename)), ACCESS_READ};
	OBJCONST UCHAR OBJMEM aName0x1008[] = "Device name";
	
	/******************************************************************************
	** Object 0x1009
	******************************************************************************/
	/* ECATCHANGE_START(V4.40) COE5*/
	CHAR acHardwareversion[] = DEVICE_HW_VERSION;
	/* ECATCHANGE_END(V4.40) COE5*/
	OBJCONST TSDOINFOENTRYDESC	OBJMEM sEntryDesc0x1009 = {DEFTYPE_VISIBLESTRING,BYTE2BIT(DEVICE_HW_VERSION_LEN), ACCESS_READ};
	OBJCONST UCHAR OBJMEM aName0x1009[] = "Hardware version";
	
	/******************************************************************************
	** Object 0x100A
	******************************************************************************/
	/* ECATCHANGE_START(V4.40) COE5*/
	CHAR acSoftwareversion[] = DEVICE_SW_VERSION;
	/* ECATCHANGE_END(V4.40) COE5*/
	OBJCONST TSDOINFOENTRYDESC	OBJMEM sEntryDesc0x100A = {DEFTYPE_VISIBLESTRING,BYTE2BIT(DEVICE_SW_VERSION_LEN), ACCESS_READ};
	OBJCONST UCHAR OBJMEM aName0x100A[] = "Software version";

	typedef struct STRUCT_PACKED {
	   UINT16	u16SubIndex0;
	   UINT32	u32VendorID;
	   UINT32	u32Productcode;
	   UINT32	u32Revision;
	   UINT32	u32Serialnumber;
	} STRUCT_PACKED2
	TOBJ1018;

	/* ECATCHANGE_START(V4.40) COE5*/
	TOBJ1018 sIdentity = {4, (VENDOR_ID), (PRODUCT_CODE), (REVISION_NUMBER), (SERIAL_NUMBER)};
	/* ECATCHANGE_END(V4.40) COE5*/
	OBJCONST TSDOINFOENTRYDESC	OBJMEM asEntryDesc0x1018[5] = {
	   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
	   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 001: Vendor ID */
	   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 002: Product code */
	   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 003: Revision */
	   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}}; /* SubIndex 004: Serial number */
	OBJCONST UCHAR OBJMEM aName0x1018[] = "Identity\000Vendor ID\000Product code\000Revision\000Serial number\000\377";

TOBJECT    OBJMEM GenObjDic[] = {

 /* Object 0x1000 */
   {NULL,NULL,  0x1000, {DEFTYPE_UNSIGNED32, 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x1000, aName0x1000, &u32Devicetype, NULL, NULL, 0x0000 },
   /* Object 0x1001 */
   {NULL,NULL,  0x1001, {DEFTYPE_UNSIGNED8, 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x1001, aName0x1001, &u16ErrorRegister, NULL, NULL, 0x0000 },
/* Object 0x1008 */
   {NULL,NULL,  0x1008, {DEFTYPE_VISIBLESTRING, 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x1008, aName0x1008, acDevicename, NULL, NULL, 0x0000 },
   /* Object 0x1009 */
   {NULL,NULL,  0x1009, {DEFTYPE_VISIBLESTRING, 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x1009, aName0x1009, acHardwareversion, NULL, NULL, 0x0000 },
   /* Object 0x100A */
   {NULL,NULL,  0x100A, {DEFTYPE_VISIBLESTRING, 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x100A, aName0x100A, acSoftwareversion, NULL, NULL, 0x0000 },
   /* Object 0x1018 */
   {NULL,NULL,  0x1018, {DEFTYPE_IDENTITY, 4 | (OBJCODE_REC << 8)}, asEntryDesc0x1018, aName0x1018, &sIdentity, NULL, NULL, 0x0000 },

	 /*end of entries*/
   {NULL,NULL,    0xFFFF, {0, 0}, NULL, NULL, NULL, NULL}
 };


#endif



/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    returns the pointer to the object dictionary
*////////////////////////////////////////////////////////////////////////////////////////

OBJCONST TOBJECT OBJMEM * COE_GetObjectDictionary(void)
{
    return (OBJCONST TOBJECT OBJMEM *) ObjDicList;
}

#if BACKUP_PARAMETER_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function initializes the non-volatile memory with the default values
         of all backup entries
*////////////////////////////////////////////////////////////////////////////////////////

void InitDefaultEntries(void)
{
    if(ObjDicList != NULL)
    {

    OBJCONST TOBJECT OBJMEM * pObjEntry = (OBJCONST TOBJECT OBJMEM *) ObjDicList;

    /* call the microcontroller specific function to store the actual values of the Non-Volatile Memory as Default data */ 
    EE_ResetFlashData();
    /* we make a loop over all objects */
#if !STATIC_OBJECT_DIC
    while (pObjEntry!= NULL)
#else
    while (pObjEntry->Index != 0xFFFF)
#endif
    {
        if (pObjEntry->NonVolatileOffset != 0)
        {
            /* object contains backup entries, in this example we store the complete object 
               in non-volatile memory */
            UINT16 size = OBJ_GetObjectLength( pObjEntry->Index, 0, pObjEntry, 1);
            /* call the microcontroller specific function to store the data in the non-volatile memory */
            EE_WriteWordsToNonVolatileMemory(pObjEntry->NonVolatileOffset,(UINT16 *) pObjEntry->pVarPtr, BYTE2WORD(size));
        }
#if !STATIC_OBJECT_DIC
        pObjEntry = (TOBJECT OBJMEM *) pObjEntry->pNext;
#else
        pObjEntry++;
#endif
    }
    /* call the microcontroller specific function to store the actual values of the Non-Volatile Memory as Default data */ 
    EE_StoreDefaultData();
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function loads all backup entries from the non-volatile memory
*////////////////////////////////////////////////////////////////////////////////////////

void LoadBackupEntries(void)
{
    if(ObjDicList != NULL)
    {

    OBJCONST TOBJECT OBJMEM * pObjEntry = (OBJCONST TOBJECT OBJMEM *) ObjDicList;

    /* we make a loop over all objects */
#if !STATIC_OBJECT_DIC
    while (pObjEntry!= NULL)
#else
    while (pObjEntry->Index != 0xFFFF)
#endif
    {
        if (pObjEntry->NonVolatileOffset != 0)
        {
            /* object contains backup entries */
#if !_PIC24
UINT8 objCode = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_OBJCODEMASK) >> OBJFLAGS_OBJCODESHIFT;
#endif
            
            UINT8 maxSubindex = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
            UINT8 i;

            for (i = 0; i <= maxSubindex; i++)
            {
                /* get the corresponding entry description */
                OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntry = OBJ_GetEntryDesc(pObjEntry, i);

                if (pEntry->ObjAccess & OBJACCESS_BACKUP)
                {
                    /* entry is a backup entry */
                    UINT16 wordOffset = OBJ_GetEntryOffset(i, pObjEntry) >> 4;

                    UINT16 wordSize = BIT2WORD(pEntry->BitLength);

                    /* call the microcontroller specific function to load the data from the non-volatile memory */
                    EE_ReadWordsFromNonVolatileMemory(&((UINT16 *) pObjEntry->pVarPtr)[wordOffset], pObjEntry->NonVolatileOffset+wordOffset, wordSize);
                }
            }
        }
#if !STATIC_OBJECT_DIC
        pObjEntry = (TOBJECT OBJMEM *) pObjEntry->pNext;
#else
        pObjEntry++;
#endif
    }
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function stores all backup entries in the non-volatile memory
*////////////////////////////////////////////////////////////////////////////////////////

void StoreBackupEntries(void)
{
    if(ObjDicList != NULL)
    {
    OBJCONST TOBJECT OBJMEM * pObjEntry = (OBJCONST TOBJECT OBJMEM *) ObjDicList;
    /* we make a loop over all objects */
#if !STATIC_OBJECT_DIC
    while (pObjEntry!= NULL)
#else
    while (pObjEntry->Index != 0xFFFF)
#endif
    {
        if (pObjEntry->NonVolatileOffset != 0)
        {
            /* object contains backup entries */
            UINT8 maxSubindex = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
            UINT8 i;

            for (i = 0; i <= maxSubindex; i++)
            {
                /* get the corresponding entry description */
                OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntry = OBJ_GetEntryDesc(pObjEntry, i);

                if (pEntry->ObjAccess & OBJACCESS_BACKUP)
                {
                    /* entry is a backup entry */
                    UINT16 wordOffset = OBJ_GetEntryOffset(i, pObjEntry) >> 4;

                    UINT16 wordSize = BIT2WORD(pEntry->BitLength);

                    /* call the microcontroller specific function to store the data in the non-volatile memory 
                       and store the checksum in backup parameter checksum object */
                    UINT32 u32Backupparameterchecksum = EE_WriteWordsToNonVolatileMemory(pObjEntry->NonVolatileOffset+wordOffset, &((UINT16 *) pObjEntry->pVarPtr)[wordOffset], wordSize);
                }
            }
        }
#if !STATIC_OBJECT_DIC
        pObjEntry = (TOBJECT OBJMEM *) pObjEntry->pNext;
#else
        pObjEntry++;
#endif
    }
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function load the defaults of all backup parameters
*////////////////////////////////////////////////////////////////////////////////////////

void LoadDefaultEntries(void)
{
    /* call the microcontroller specific function to store the defaults of the backup parameters */
    EE_LoadDefaultData();
    /* load the backup parameters in RAM from the non-volatile memory */
    LoadBackupEntries();
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     subindex                subindex of the requested object.
 \param     pObjEntry            handle to the dictionary object returned by 
                                     OBJ_GetObjectHandle which was called before    

 \brief    This function is called when a backup entry is written that the values
            can be stored in a non-volatile memory
*////////////////////////////////////////////////////////////////////////////////////////

void COE_WriteBackupEntry(UINT8 subindex, OBJCONST TOBJECT OBJMEM * pObjEntry)
{
    /* get the offset of the entry in the object's variable */
    UINT16 wordOffset = OBJ_GetEntryOffset(subindex, pObjEntry) >> 4;

    OBJCONST TSDOINFOENTRYDESC OBJMEM *pEntry =   OBJ_GetEntryDesc(pObjEntry, subindex);
    UINT16 wordSize = BIT2WORD(pEntry->BitLength);

      /* call the microcontroller specific function to store the data in the non-volatile memory 
       and store the checksum in backup parameter checksum object */
    UINT32 u32Backupparameterchecksum = EE_WriteWordsToNonVolatileMemory(pObjEntry->NonVolatileOffset+wordOffset, &((UINT16 MBXMEM *) pObjEntry->pVarPtr)[wordOffset], wordSize);
}
#endif // BACKUP_PARAMETER_SUPPORTED

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function initializes the several objects
*////////////////////////////////////////////////////////////////////////////////////////

void COE_ObjInit(void)
{

    /* reset the outputs */
    PDO_ResetOutputs();

    /* initialize the Sync Manager Output parameter object 0x1C32 */


    sSyncManOutPar.subindex0         = 32;
    /*
    subindex 1 contains the actual synchronization mode, it could be written
      from the master to switch between ECAT FreeRun and ECAT Synchron Mode
        if the slave supports both modes,
        in DC mode (selected by the DC registers) this value will be overwritten 
        with SYNCTYPE_DCSYNC0 or SYNCTYPE_DCSYNC1 */
     /*default mode is ECAT Synchron Mode */
    sSyncManOutPar.u16SyncType     = SYNCTYPE_SYNCHRON;
    /* subindex 2 contains the cycle time of the application, 
       in ECAT FreeRun mode it could be used for a timer interrupt to run the application,
        in ECAT Synchron mode it could be written from the master with its local cycle time
        that the slave can check if this cycle time is supported,
        in DC Mode this value will be overwritten with the DC cycle time register */
    sSyncManOutPar.u32CycleTime     = 0;
    /* only for DC Mode important: the subindex 3 contains the time shift between the
       SYNC0 (SYNC1) signal and when the outputs are put to the hardware to allow the
        master a very exactly calculation of delay times 
        (in this example we will make an online measurement in the ESC Interrupt Routine) */
    sSyncManOutPar.u32ShiftTime     = 0;
    /* the subindex 4 conatins the supported synchronization types */
    sSyncManOutPar.u16SyncTypesSupported    = SYNCTYPE_TIMESVARIABLE        /* the execution times depend on the connected modules */
/*ECATCHANGE_START(V4.40) CiA402 2*/
                                                         | SYNCTYPE_FREERUNSUPP          /* ECAT FreeRun Mode is supported */
/*ECATCHANGE_END(V4.40) CiA402 2*/
                                                        | SYNCTYPE_SYNCHRONSUPP            /* ECAT Synchron Mode is supported */
#if DC_SUPPORTED
                                                        | SYNCTYPE_DCSYNC0SUPP            /* DC Sync0 Mode is supported */
#endif
    ;
    /* subindex 5 contains the minimum cycle time the slave is able to support,
       will be calculated dynamically because it depends on the connected modules
        (in this example we will make an online measurement in the ESC Interrupt Routine).
        For the sample application this value is set to MIN_PD_CYCLE_TIME */
    sSyncManOutPar.u32MinCycleTime = MIN_PD_CYCLE_TIME;
    /* only for DC Mode important: subindex 6 contains the minimum delay time the slave 
       needs after receiving the SM2-event before the SYNC0(SYNC1) can be received without delays 
       will be calculated dynamically because it depends on the connected modules 
        (in this example we will make an online measurement in the ESC Interrupt Routine) */
/* ECATCHANGE_START(V4.40) COE5*/
    sSyncManOutPar.u32CalcAndCopyTime = (PD_OUTPUT_CALC_AND_COPY_TIME);

/*ECATCHANGE_START(V4.40) SYNC1*/
    /*subindex 8: trigger cycle time measurement*/
    sSyncManOutPar.u16GetCycleTime = 0;
/*ECATCHANGE_END(V4.40) SYNC1*/

    /*subindex 9: time from start driving outputs until outputs are valid*/
    sSyncManOutPar.u32DelayTime = (PD_OUTPUT_DELAY_TIME);
/* ECATCHANGE_END(V4.40) COE5*/

    /*subindex 32: indicates if a synchronisation error has occured*/
    sSyncManOutPar.u16SyncError = 0;

    /* initialize the Sync Manager Input parameter object 0x1C33 */
    sSyncManInPar.subindex0         = 32;
    /* default mode is ECAT Synchron Mode, if output size > 0 the inputs are updated with the SM2-event */
    sSyncManInPar.u16SyncType         = SYNCTYPE_SM2INT;
    /* subindex 2: same as 0x1C32:02 */
    sSyncManInPar.u32CycleTime     = sSyncManOutPar.u32CycleTime;
    /* only for DC Mode important: subindex 3 conatins the time shift between the 
       SYNC0 (SYNC1) signal and when the inputs are got to the hardware to allow the
        master a very exactly calculation of delay times, 
       will be calculated dynamically because it depends on the connected modules 
        (in this example we will make an online measurement in the ESC Interrupt Routine) */
    sSyncManInPar.u32ShiftTime     = 0;
    /* subindex 4: same as 0x1C32:04 */
    sSyncManInPar.u16SyncTypesSupported    = sSyncManOutPar.u16SyncTypesSupported;
    /* subindex 5: same as 0x1C32:05 */
    sSyncManInPar.u32MinCycleTime = sSyncManOutPar.u32MinCycleTime;
    /* subindex 6: delay read inputs, calculation and copy to SM buffer*/
/* ECATCHANGE_START(V4.40) COE5*/
    sSyncManInPar.u32CalcAndCopyTime = (PD_INPUT_CALC_AND_COPY_TIME);
/*ECATCHANGE_START(V4.40) SYNC1*/
    /*subindex 8: trigger cycle time measurement*/
    sSyncManInPar.u16GetCycleTime = 0;
/*ECATCHANGE_END(V4.40) SYNC1*/
    /*subindx 9: delay to prepare input latch*/
    sSyncManInPar.u32DelayTime = (PD_INPUT_DELAY_TIME);
/* ECATCHANGE_END(V4.40) COE5*/

    /*subindex 32: incremenetd if a synchronisation error has occured*/
    sSyncManInPar.u16SyncError = 0;

}

#if !STATIC_OBJECT_DIC
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    0               object successful added to object dictionary
            ALSTATUSCODE_XX add object failed 

 \brief    This function adds an object to the object dictionary
 *////////////////////////////////////////////////////////////////////////////////////////
/*ECATCHANGE_START(V4.40) COE 6*/
UINT16 COE_AddObjectToDic(TOBJECT OBJMEM * pNewObjEntry)
/*ECATCHANGE_END(V4.40) COE 6*/
{
    if(pNewObjEntry != NULL)
    {
        if(ObjDicList == NULL)    
        {
            /* Object dictionary is empty */
            ObjDicList = pNewObjEntry;
            ObjDicList->pNext = NULL;
            ObjDicList->pPrev = NULL;
            return 0;
        }
/*ECATCHANGE_START(V4.40) OBJ3*/
        else if(ObjDicList->Index > pNewObjEntry->Index)
        {
            /*insert new object dictinary head*/
            pNewObjEntry->pPrev = NULL;
            pNewObjEntry->pNext = ObjDicList;
            ObjDicList->pPrev = pNewObjEntry;
            ObjDicList = pNewObjEntry;
            return 0;
        }
        else
        {
            TOBJECT    OBJMEM * pDicEntry = ObjDicList;
            while(pDicEntry != NULL)
            {
                if(pDicEntry->Index == pNewObjEntry->Index)
                {
                    /*object already exists in object dictionary*/
                    return ALSTATUSCODE_UNSPECIFIEDERROR;
                }
                else if(pDicEntry->Index > pNewObjEntry->Index)
                {
                    pNewObjEntry->pPrev = pDicEntry->pPrev;
                    pNewObjEntry->pNext = pDicEntry;

                    if(pDicEntry->pPrev != NULL)
                        pDicEntry->pPrev->pNext = pNewObjEntry;

                    pDicEntry->pPrev = pNewObjEntry;
                    
                    return 0;
                }
                else if(pDicEntry->pNext == NULL)
                {
                    /*Last entry reached => add object to list tail*/
                    pDicEntry->pNext = pNewObjEntry;
                    pNewObjEntry->pPrev = pDicEntry;
                    pNewObjEntry->pNext = NULL;
                    return 0;
                }
                pDicEntry = pDicEntry->pNext;
            }
        }
/*ECATCHANGE_START(V4.40) OBJ3*/
    }
    return ALSTATUSCODE_UNSPECIFIEDERROR;
}
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function adds an object to the object dictionary        
*////////////////////////////////////////////////////////////////////////////////////////
void COE_RemoveDicEntry(UINT16 index)
{
    TOBJECT    OBJMEM * pDicEntry = ObjDicList;

    while(pDicEntry != NULL)
    {
        if(pDicEntry->Index == index)
        {
            TOBJECT OBJMEM *pPrevEntry = pDicEntry->pPrev;
            TOBJECT OBJMEM *pNextEntry = pDicEntry->pNext;

/*ECATCHANGE_START(V4.40) COE4*/
            if(pPrevEntry != NULL)
                pPrevEntry->pNext = pNextEntry;
            
            if(pNextEntry != NULL)
                pNextEntry->pPrev = pPrevEntry;
/*ECATCHANGE_END(V4.40) COE4*/

            pDicEntry->pPrev = NULL;
            pDicEntry->pNext = NULL;
/*ECATCHANGE_START(V4.40) COE 6*/
            /*Update Object dictionary pointer if list head was removed*/        
            if(pDicEntry->Index == ObjDicList->Index)
            {
                ObjDicList = pNextEntry;
            }
/*ECATCHANGE_END(V4.40) COE 6*/
            return;
        }

        pDicEntry = pDicEntry->pNext;
    }
}
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function clear the object dictionary            
*////////////////////////////////////////////////////////////////////////////////////////
void COE_ClearObjDictionary(void)    
{
    TOBJECT OBJMEM * pObjEntry = (TOBJECT OBJMEM *) ObjDicList;
/*ECATCHANGE_START(V4.40) COE 6*/
    UINT16 Index = 0;

    while(pObjEntry != NULL)
    {
        Index = pObjEntry->Index;
        pObjEntry = pObjEntry->pNext;

        COE_RemoveDicEntry(Index);
    }
/*ECATCHANGE_END(V4.40) COE 6*/
    ObjDicList = NULL;
}
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    0               object dictionary created successful
            ALSTATUSCODE_XX create object dictionary failed

 \brief    This function initializes the object dictionary            
*////////////////////////////////////////////////////////////////////////////////////////
/*ECATCHANGE_START(V4.40) COE 6*/
UINT16 COE_ObjDictionaryInit(void)
/*ECATCHANGE_END(V4.40) COE 6*/
{
    UINT16 result = 0;
    TOBJECT OBJMEM * pObjEntry = (TOBJECT OBJMEM *) gpSDOObjectDictionary;

    ObjDicList = NULL;

    while(pObjEntry->Index != 0xFFFF)
    {
/*ECATCHANGE_START(V4.40) COE 6*/
        result = COE_AddObjectToDic(pObjEntry);
        
        if(result != 0)
            return result;
/*ECATCHANGE_END(V4.40) COE 6*/

        pObjEntry++;
    }

#if 1   //新增0x1000等属性OBJ

	pObjEntry = (TOBJECT OBJMEM *) GenObjDic;
    while(pObjEntry->Index != 0xFFFF)
    {
/*ECATCHANGE_START(V4.40) COE 6*/
        result = COE_AddObjectToDic(pObjEntry);
        
        if(result != 0)
            return result;
/*ECATCHANGE_END(V4.40) COE 6*/

        pObjEntry++;
    }

#endif

#if CiA402_DEVICE
/*Standard CiA402 Device Object dictionary*/
    {
    pObjEntry = (TOBJECT OBJMEM *) DefaultCiA402Dic;

    while(pObjEntry->Index != 0xFFFF)
    {
/*ECATCHANGE_START(V4.40) COE 6*/
        result = COE_AddObjectToDic(pObjEntry);
        
        if(result != 0)
            return result;
/*ECATCHANGE_END(V4.40) COE 6*/

        pObjEntry++;
    }

    }
#elif EL9800_APPLICATION
/*Standard EL9800 Object dictionary*/
    {
    pObjEntry = (TOBJECT OBJMEM *) EL9800ObjDic;

    while(pObjEntry->Index != 0xFFFF)
    {
/*ECATCHANGE_START(V4.40) COE 6*/
        result = COE_AddObjectToDic(pObjEntry);
        
        if(result != 0)
            return result;
/*ECATCHANGE_END(V4.40) COE 6*/

        pObjEntry++;
    }

    }
#elif SAMPLE_APPLICATION
/*ECATCHANGE_START(V4.40) ECAT3*/
/*Sample application objects*/
    {
        pObjEntry = (TOBJECT OBJMEM *) gpPDOObjectDictionary;

        while(pObjEntry->Index != 0xFFFF)
        {
/*ECATCHANGE_START(V4.40) COE 6*/
        result = COE_AddObjectToDic(pObjEntry);
        
        if(result != 0)
            return result;
/*ECATCHANGE_END(V4.40) COE 6*/

            pObjEntry++;
        }

    }
/*ECATCHANGE_END(V4.40) ECAT3*/
#endif

    return 0;
}
#endif //#if !STATIC_OBJECT_DIC


/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    is called for background calculations which should not influence the 
             ECAT_Application in synchronous modes
*////////////////////////////////////////////////////////////////////////////////////////

void COE_Main(void)
{
#if SDO_RES_INTERFACE && EL9800_APPLICATION
    /* In this example it is shown how a SDO response shall be called for objects 
       which cannot be accessed directly in OBJ_Read or OBJ_Write.
        In that case OBJ_Read or OBJ_Write shall return the value ABORTIDX_WORKING
        and the fucntion SDOS_SdoRes shall be called later on 
        whioch is shown for object 0x8020 here */
    if ( bWriteSettings )
    {
        UINT8 abort = 0;

        bWriteSettings = FALSE;
        if ( bStoreCompleteAccess )
        {
            /* only subindex 0 or 1 are allowed for complete access, 
                this was checked in SDOS_SdoInd */
            if ( u8StoreSubindex == 0 )
            {
                /* subindex 0 will be ignored */
                u32StoreDataSize -= 2;
                pStoreData++;
            }
            if ( u32StoreDataSize != (SIZEOF(sAISettings)-2) )
                /* sizes does not match */
                abort = ABORTIDX_PARAM_LENGTH_ERROR;
            else
                MBXMEMCPY( &((UINT16 *) &sAISettings)[1], pStoreData, u32StoreDataSize);
        }
        else
        {
            switch (u8StoreSubindex)
            {
            case 1:
            case 2:
            case 7:
            case 8:
                if ( u32StoreDataSize != 1 )
                {
                    /* sizes does not match */
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                }
                else
                {
                    switch (u8StoreSubindex)
                    {
                    case 1:
                        sAISettings.bEnableuserscale = pStoreData[0];
                        break;
                    case 2:
                        sAISettings.b3Presentation = pStoreData[0];
                        break;
                    case 7:
                        sAISettings.bEnablelimit1 = pStoreData[0];
                        break;
                    case 8:
                        sAISettings.bEnablelimit2 = pStoreData[0];
                        break;
                    }
                }
                break;
            case 17:
            case 19:
            case 20:
                if ( u32StoreDataSize != 2 )
                    /* sizes does not match */
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                else
                {
                    switch (u8StoreSubindex)
                    {
                    case 17:
                        sAISettings.i16Offset = pStoreData[0];
                        break;
                    case 19:
                        sAISettings.i16Limit1 = pStoreData[0];
                        break;
                    case 20:
                        sAISettings.i16Limit2 = pStoreData[0];
                        break;
                    }
                }
                break;
            case 18:
                if ( u32StoreDataSize != 4 )
                    /* sizes does not match */
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                else
                    sAISettings.i32Gain = ((INT32 MBXMEM *) pStoreData)[0];
                break;
            default:
                abort = ABORTIDX_SUBINDEX_NOT_EXISTING;
                break;
            }
        }
        /* SDO Download Resonse senden */
        SDOS_SdoRes(abort, 0, NULL);
    }
    if ( bReadSettings )
    {
        UINT8 abort = 0;
        UINT16 *pData = (UINT16 *) &sAISettings;
        UINT16 data = 0;

        bReadSettings = FALSE;
        if ( bStoreCompleteAccess )
        {
            /* only subindex 0 or 1 are allowed for complete access, 
                this was checked in SDOS_SdoInd */
            if ( u8StoreSubindex == 1 )
            {
                if ( u32StoreDataSize != (SIZEOF(sAISettings)-2) )
                    /* sizes does not match */
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                pData++;
            }
            else if ( u32StoreDataSize != SIZEOF(sAISettings) )
                /* sizes does not match */
                abort = ABORTIDX_PARAM_LENGTH_ERROR;
        }
        else
        {
            switch (u8StoreSubindex)
            {
            case 0:
            case 1:
            case 2:
            case 7:
            case 8:
                if ( u32StoreDataSize != 1 )
                {
                    /* sizes does not match */
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                }
                else
                {
                    pData = &data;
                    switch (u8StoreSubindex)
                    {
                    case 0:
                        data = sAISettings.u16SubIndex0;
                        break;
                    case 1:
                        data = sAISettings.bEnableuserscale;
                        break;
                    case 2:
                        data = sAISettings.b3Presentation;
                        break;
                    case 7:
                        data = sAISettings.bEnablelimit1;
                        break;
                    case 8:
                        data = sAISettings.bEnablelimit2;
                        break;
                    }
                }
                break;
            case 17:
            case 19:
            case 20:
                if ( u32StoreDataSize != 2 )
                    /* sizes does not match */
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                else
                {
                    switch (u8StoreSubindex)
                    {
                    case 17:
                        pData = (UINT16 *) &sAISettings.i16Offset;
                        break;
                    case 19:
                        pData = (UINT16 *) &sAISettings.i16Limit1;
                        break;
                    case 20:
                        pData = (UINT16 *) &sAISettings.i16Limit2;
                        break;
                    }
                }
                break;
            case 18:
                if ( u32StoreDataSize != 4 )
                    /* sizes does not match */
                    abort = ABORTIDX_PARAM_LENGTH_ERROR;
                else
                    pData = (UINT16 *) &sAISettings.i32Gain;
                break;
            default:
                abort = ABORTIDX_SUBINDEX_NOT_EXISTING;
                break;
            }
        }
        /* SDO Download Resonse senden */
        SDOS_SdoRes(abort, u32StoreDataSize, pData);
    }
#endif // SDO_RES_INTERFACE
}

 #if SDO_RES_INTERFACE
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

 \brief    This function writes the object 0x8020
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 OBJ_WriteSettings( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess )
{
    /* the SDO Download parameter shall be stored, 
       the SDO Download will be processed in COE_Main */
    u8StoreSubindex        = subindex;
    u32StoreDataSize        = dataSize;
    pStoreData                = pData;
    bStoreCompleteAccess    = bCompleteAccess;

    /* set flag that the SDO will be processed in COE_Main */
    bWriteSettings = 1;
    /* SDO resonse will be sent in COE_Main */
   return ABORTIDX_WORKING;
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

 \brief    This function reads the object 0x8020
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 OBJ_ReadSettings( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess )
{
    /* the SDO Upload parameter shall be stored, 
       the SDO Upload will be processed in COE_Main */
    u8StoreSubindex        = subindex;
    u32StoreDataSize        = dataSize;
    bStoreCompleteAccess    = bCompleteAccess;

    /* set flag that the SDO will be processed in COE_Main */
    bReadSettings = 1;
    /* SDO resonse will be sent in COE_Main */
   return ABORTIDX_WORKING;
}
#endif
/** @} */
