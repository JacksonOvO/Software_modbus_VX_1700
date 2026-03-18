/** 
\defgroup mcihw mcihw.c: EtherCAT Slave Controller interface (MCI)
\brief This file contains the interface to the ESC via SPI\n
\brief Changes to version V4.20:\n
\brief V4.30 ESM: if mailbox Syncmanger is disabled and bMbxRunning is true the SyncManger settings need to be revalidate  
\brief V4.30 SYNC: change synchronisation control function. Add usage of 0x1C32:12 [SM missed counter]. 
\brief Calculate bus cycle time (0x1C32:02 ; 0x1C33:02) CalcSMCycleTime()
\brief V4.30 PDO: rename PDO specific functions (COE_xxMapping -> PDO_xxMapping and COE_Application -> ECAT_Application)
\brief V4.20 PCI 1: PC_APPLICATION removed
\brief V4.10 PCI 1: Support for PCI EtherCAT Slave\n
\brief V4.10 MCI 1: Support for PCI EtherCAT Slave\n
\brief Changes to version V4.07:\n
\brief V4.08 ECAT 3: The AlStatusCode is changed as parameter of the function AL_ControlInd\n
\brief Changes to version V4.06:\n
\brief V4.07 ECAT 1: The sources for SPI and MCI were merged (in ecat_def.h 
\brief                    set the switch MCI_HW to 1 when using the MCI,
\brief                    set the switch SPI_HW to 1 when using the SPI\n
\brief V4.07 COEAPPL 2: The example is working for the NIOS with the evaluation board DBC2C20 V1.2
\brief                        which is available by Altera\n
\brief Changes to version V3.20:\n
\brief V4.00 MCI 1: When the MAILBOX_QUEUE-switch was set, the mailbox access
\brief              in boot mode was not working correctly\n
\brief V4.00 MCI 2: The mailbox data link layer was not working correctly\n
\brief V4.00 MCI 3: if no outputs are supported, the watchdog has to betriggered by the SM3-Event\n
\brief V4.00 ECAT 1: The handling of the Sync Manager Parameter was included according to
\brief               the EtherCAT Guidelines and Protocol Enhancements Specification\n
\brief V4.00 APPL 1: The watchdog checking should be done by a microcontroller
\brief                  timer because the watchdog trigger of the ESC will be reset too
\brief                  if only a part of the sync manager data is written\n
\brief V4.00 APPL 4: The EEPROM access through the ESC is added\n 


\version 4.30
\date    13.11.2009
*/

//---------------------------------------------------------------------------------------
/**
\ingroup mcihw    
\file mcihw.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------
/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/
#include "ecat_def.h"
#if MCI_HW

#define    _MCIHW_ 1
#include "mcihw.h"
#undef _MCIHW_
#define    _MCIHW_ 0

#include "ecatslv.h"
#if BOOTSTRAPMODE_SUPPORTED
#include    "bootmode.h"
#include "ecatfoe.h"
#endif
#include "mailbox.h"
#if ECAT_TIMER_INT
#include "ecatappl.h"
#endif

/*--------------------------------------------------------------------------------------
------    
------    local Types and Defines
------    
--------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------
------  
------    local variables and constants
------    
-----------------------------------------------------------------------------------------*/
#if MOTOROLA_FORMAT
TSYNCMAN        TmpSyncMan;
#endif

UINT16    nAlEventMask;

/*-----------------------------------------------------------------------------------------
------  
------    local functions
------    
-----------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------
------  
------    functions
------    
-----------------------------------------------------------------------------------------*/

/**
\addtogroup mcihw
@{
*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
\return     0 if initialization was successful 

 \brief    This function intializes the EtherCAT Slave Interface.
*////////////////////////////////////////////////////////////////////////////////////////

UINT8 HW_Init(void)
{
    return 0;
}

/*ECATCHANGE_START (V4.40) HW0*/
void HW_Release(void)
{
#if FC1100_HW
    FreeFc1100Handle();

    FreeTimerResources();
#endif
}
/*ECATCHANGE_END (V4.40) HW0*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    intMask        interrupt mask (disabled interrupt shall be zero)

 \brief    This function disables interrupts in the AL Event Mask Register
*////////////////////////////////////////////////////////////////////////////////////////

void HW_ResetALEventMask(UINT16 intMask)
{
    nAlEventMask &= intMask;
    pEsc->Regs.AlEventMask.Word[0] &= SWAPWORD(intMask);
    pEsc->Regs.AlEventMask.Word[1] = 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    intMask        interrupt mask (enabled interrupt shall be one)

 \brief    This function enables interrupts in the AL Event Mask Register
*////////////////////////////////////////////////////////////////////////////////////////

void HW_SetALEventMask(UINT16 intMask)
{
    nAlEventMask |= intMask;
    pEsc->Regs.AlEventMask.Word[0] |= SWAPWORD(intMask);
}

#if BOOTSTRAPMODE_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function resets the hardware
*////////////////////////////////////////////////////////////////////////////////////////

void     HW_RestartTarget(void)
{
#warning "Implement target reset"
}
#endif /* BOOTSTRAPMODE_SUPPORTED */


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     channel        Sync Manager channel

 \return     pPdSyncMan        Pointer to the settings of requested SYNC Manager channel  

 \brief    This function is called to read the SYNC Manager channel descriptions of the 
             process data SYNC Managers.
*////////////////////////////////////////////////////////////////////////////////////////

TSYNCMAN ESCMEM * HW_GetSyncMan( UINT8 channel )
{
#if MOTOROLA_FORMAT
    ESCMEMCPY(&TmpSyncMan, &pEsc->Regs.SyncMan[channel], SIZEOF(TSYNCMAN));
    TmpSyncMan.PhysicalStartAddress = SWAPWORD(TmpSyncMan.PhysicalStartAddress);
    TmpSyncMan.Length = SWAPWORD(TmpSyncMan.Length);
    return &TmpSyncMan;
#else
    return &pEsc->Regs.SyncMan[channel];
#endif
}


#if AL_EVENT_ENABLED
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    Interrupt service routine for the interrupts from the EtherCAT Slave Controller
*////////////////////////////////////////////////////////////////////////////////////////
 
#ifndef _WIN32
interrupt
#endif
void HW_EcatIsr(void)
{
    /* get the AL event register */
    UINT16 alEvent;
    do
    {
/*ECATCHANGE_START (V4.40) HW0*/
        PDI_Isr();
/*ECATCHANGE_END (V4.40) HW0*/        

        /* stay in ISR while events are active */
        alEvent = SWAPWORD(pEsc->Regs.AlEvent.Word[0]);
    }
    while ( (alEvent & nAlEventMask) != 0 );
}

#endif 
#if ECAT_TIMER_INT
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    Timer interrupt service routine which will shall be called every ms
*////////////////////////////////////////////////////////////////////////////////////////

/* header of the ISR shall be defined in mcihw.h */
TIMER_INT_HEADER
void APPL_1MsTimerIsr(void)
{
    ECAT_CheckTimer();
}

#endif

#if LEDS_SUPPORTED
void HW_SetLed(UINT8 RunLed,UINT8 ErrLed)
{

}
#endif //#if LEDS_SUPPORTED

/** @} */
#endif //MCI_HW
