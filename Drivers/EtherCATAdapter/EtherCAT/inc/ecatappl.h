/*-----------------------------------------------------------------------------------------
------
------    Description
------    
------    ecatappl.h
------
------    EtherCAT Slave Application
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifndef _ECATAPPL_H_
#define _ECATAPPL_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "ecat_def.h"

/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------
------    
------    type definitions
------    
-----------------------------------------------------------------------------------------*/


#endif //_ECATAPPL_H_

/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#if _ECATAPPL_
    #define PROTO
#else 
    #define PROTO extern
#endif


PROTO BOOL bEcatWaitForInputUpdate;
PROTO BOOL bEtherCATRunLed;
PROTO BOOL bEtherCATErrorLed;
PROTO BOOL bRunApplication;

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------    
-----------------------------------------------------------------------------------------*/

PROTO    UINT16     APPL_StartMailboxHandler(void);
PROTO    UINT16     APPL_StopMailboxHandler(void);
PROTO    UINT16     APPL_GenerateMapping(void);
PROTO    UINT16     APPL_StartInputHandler(UINT16 *pIntMask);
PROTO    UINT16     APPL_StopInputHandler(void);
PROTO    UINT16     APPL_StartOutputHandler(void);
PROTO    UINT16     APPL_StopOutputHandler(void);
PROTO    void    APPL_AckErrorInd(UINT16 stateTrans);
PROTO    void     APPL_StartFreeRunTimer(void);
PROTO    void     ECAT_CheckTimer(void);
/*ECATCHANGE_START(V4.40) HW0*/
PROTO    void    PDI_Isr(void);
PROTO    void    Sync0_Isr(void);
/*ECATCHANGE_END(V4.40) HW0*/

PROTO    void ECAT_Application(void);
PROTO    UINT16 PDO_GenerateMapping(void);
PROTO    void PDO_ResetOutputs(void);
PROTO    void PDO_ReadInputs(void);
#if LEDS_SUPPORTED
PROTO    void     ECAT_SetLedIndication(void);
#endif
#if DC_SUPPORTED
PROTO    void CalcSMCycleTime(void);
#endif
#if ESC_EEPROM_ACCESS_SUPPORT
/*ECATCHANGE_START(V4.40) ESC1*/
PROTO    UINT16 ESC_EepromAccess(UINT32 address, UINT16 size, UINT16 MBXMEM *pData, UINT8 access);
PROTO   UINT16 ESC_EepromWriteCRC(void);
/*ECATCHANGE_END(V4.40) ESC1*/
#endif

#undef PROTO

