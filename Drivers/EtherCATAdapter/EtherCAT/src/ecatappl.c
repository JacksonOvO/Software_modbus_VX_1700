/** 
\defgroup ecatappl ecatappl.c: EtherCAT Slave - application interface
\brief This file contains the EtherCAT State Machine and Process Data interface.\n
\brief Changes to version V4.30:\n
\brief V4.40 DIAG1: add diagnosis message support
\brief V4.40 PDO1: merge content of HW_InputMapping (spihw.c/mcihw.c) to PDO_InputMapping. merge content of HW_OutputMapping (spihw.c/mcihw.c) to PDO_OutputMapping.
\brief V4.40 PDO2: Generic processdata length calculation
\brief V4.40 ECAT2: call cyclic CheckIfLocalError() to check the local flags
\brief V4.40 HW0: Generic hardware access functions. Add Function (PDI_Isr()), content merged from spihw.c and mcihw.c. 
\brief V4.40 WD1: define (ESC_SM_WD_SUPPORTED) to choose ESC SyncManager watchdog or local watchdog
\brief V4.40 ESM2: Change state transition behaviour from SafeOP to OP
\brief V4.40 TIMER1: Change bus cycle time calculation and trigger of ECAT_CheckTimer() if ECAT_TIMER_INT is reset
\brief V4.40 HW1: Add support for fc1100 hardware
\brief Changes to version V4.20:\n
\brief V4.30 EL9800: EL9800_x cyclic application is moved to el9800.c    
\brief V4.30 OBJ 3:    add object dictionary initialization
\brief V4.30 SYNC: add CalcSMCycleTime() (calculation of bus cycle time); change synchronisation control functions
\brief V4.30 PDO: include PDO specific functions (moved from coeappl.c).
\brief                xxx_InputMapping(); xxx_OutputMapping(); xxx_ReadInputs(); xxx_ResetOutputs(); xxx_Application()
\brief V4.30 CiA402: Add CiA402_StateMachine() and CiA402_Application() call 
\brief V4.20 DC 1: Add DC pending Statemachine handling
\brief V4.20 PIC24: Add EL9800_4 (PIC24) required source code
\brief V4.20 LED 1: Modified LED Handling 
\brief V4.11 APPL 1: The checkWatchdog() function should not called in checkTimer() if this function is triggered by an Interrupt\n
\brief Changes to version V4.08:\n
\brief V4.10 LED 1: The handling of the EtherCAT-Error-LED was added\n
\brief V4.10 AOE 3: The AoE fragment size has to be initialized during the state transition
\brief                  from INIT to PREOP\n
\brief Changes to version V4.07:\n
\brief V4.08 LED 1: The handling of the EtherCAT-LED can be (de-)selected by the switch LEDS_SUPPORTED
\brief                  because the ET1100 and ET1200 have an output port which could be connected directly.\n
\brief Changes to version V4.01:\n
\brief V4.02 ECAT 1: The watchdog timer variables shall be initialized.\n
\brief Changes to version V4.00:\n
\brief V4.01 APPL 1: If the application is running in synchron mode and no SM event
\brief               is received, the application should be called from the main loop\n
\brief V4.01 APPL 2: In FreeRun mode the output should only be copied if the slave is in OP\n
\brief Changes to version V3.20:\n
\brief V4.00 APPL 1: The watchdog checking should be done by a microcontroller
\brief                  timer because the watchdog trigger of the ESC will be reset too
\brief                  if only a part of the sync manager data is written\n
\brief V4.00 APPL 2: The setting of EtherCAT state LEDs were included\n
\brief V4.00 APPL 3: The outputs should be reset to a safe state, 
\brief                    when the state OP is left\n
\brief V4.00 APPL 4: An example for the EEPROM access through the ESC is shown in 
\brief                    the function APPL_StartMailboxHandler\n
\brief V4.00 APPL 5: The inputs should be read once when the state transition 
\brief                    from PREOP to SAFEOP is made\n
\brief V4.00 APPL 6: The main function was split in MainInit and MainLoop\n 


\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup ecatappl
\file ecatappl.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#define    _ECATAPPL_ 1
#include "ecatappl.h"
#undef _ECATAPPL_
#define    _ECATAPPL_ 0

#if COE_SUPPORTED
#include "objdef.h"
#include "coeappl.h"
#endif
#include "ecatslv.h"
#if AOE_SUPPORTED
#include "ecataoe.h"
#endif
#if CiA402_DEVICE
#include "cia402appl.h"
#elif EL9800_APPLICATION
#include "el9800appl.h"
#endif

#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
#include "diag.h"
/*ECATCHANGE_END(V4.40) DIAG1*/
#endif
#include "ET1100Driver.h" 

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
/* ECATCHANGE_START(V4.40) TIMER1*/
UINT16 u16BusCycleCntMs;        //used to calculate the bus cycle time in Ms
UINT32 StartTimerCnt;    //variable to store the timer register value when get cycle time was triggered 
BOOL bCycleTimeMeasurementStarted; // indicates if the bus cycle measuremnt ist started
/* ECATCHANGE_END(V4.40) TIMER1*/

#if MAX_PD_OUTPUT_SIZE > 0
UINT16             aPdOutputData[(MAX_PD_OUTPUT_SIZE>>2)];
#endif
#if MAX_PD_INPUT_SIZE > 0
UINT16           aPdInputData[(MAX_PD_INPUT_SIZE>>2)];
#endif
UINT16             LastaPdOutputData[(MAX_PD_OUTPUT_SIZE>>2)];



uint8_t ucBusErrFlag = BOTTOM_BUS_ERR_NONE;

/*-----------------------------------------------------------------------------------------
------  
------    local functions
------    
-----------------------------------------------------------------------------------------*/
void PDO_OutputMapping(void);
void PDO_InputMapping(void);

/*-----------------------------------------------------------------------------------------
------  
------    Functions
------    
-----------------------------------------------------------------------------------------*/

/**
\addtogroup ecatappl
@{
*/


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    The function is called when an error state was acknowledged by the master

*////////////////////////////////////////////////////////////////////////////////////////

void    APPL_AckErrorInd(UINT16 stateTrans)
{
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from INIT to PREOP when
             all general settings were checked to start the mailbox handler. This function
             informs the application about the state transition, the application can refuse 
             the state transition when returning an AL Status error code.
            The return code NOERROR_INWORK can be used, if the application cannot confirm
            the state transition immediately, in that case this function will be called cyclically
            until a value unequal NOERROR_INWORK is returned

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartMailboxHandler(void)
{
  
  return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from PREEOP to INIT
             to stop the mailbox handler. This functions informs the application 
             about the state transition, the application cannot refuse 
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopMailboxHandler(void)
{
    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in case of a state transition from PREOP to SAFEOP before
             the general settings were checked and shall generate the input and output mapping:
             the variable nPdInputData and nPdOutputdata shall be adapted to the PDO mapping and Sync Manager PDO assign, 
             this variable will be compared with the configured Sync Manager channel 2 and 3 size

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_GenerateMapping(void)
{
    return PDO_GenerateMapping();
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    pIntMask    pointer to the AL Event Mask which will be written to the AL event Mask
                        register (0x204) when this function is succeeded. The event mask can be adapted
                        in this function
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from PREOP to SAFEOP when
             all general settings were checked to start the input handler. This function
             informs the application about the state transition, the application can refuse 
             the state transition when returning an AL Status error code.
             When returning ALSTATUSCODE_NOERROR, the inputs has to be updated once before return.
            The return code NOERROR_INWORK can be used, if the application cannot confirm
            the state transition immediately, in that case this function will be called cyclically
            until a value unequal NOERROR_INWORK is returned
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartInputHandler(UINT16 *pIntMask)
{
  
  
  PDO_ReadInputs();
  return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from SAFEOP to PREEOP
             to stop the input handler. This functions informs the application 
             about the state transition, the application cannot refuse 
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopInputHandler(void)
{
  
  return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    The function is called in the state transition from SAFEOP to OP when
             all general settings were checked to start the output handler. This function
             informs the application about the state transition, the application can refuse 
             the state transition when returning an AL Status error code.
            The return code NOERROR_INWORK can be used, if the application cannot confirm
            the state transition immediately, in that case this function will be called cyclically
            until a value unequal NOERROR_INWORK is returned
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StartOutputHandler(void)
{
  /*ECATCHANGE_START(V4.40) ESM2*/
  /*always return NOERROR_INWORK the state transition will be finished by calling AL_ControlRes*/
  u16SafeOpToOpCounter = 0;
  //return NOERROR_INWORK;
  return 0;//修改
  /*ECATCHANGE_END(V4.40) ESM2*/
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    The function is called in the state transition from OP to SAFEOP
             to stop the output handler. This functions informs the application 
             about the state transition, the application cannot refuse 
             the state transition.

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 APPL_StopOutputHandler(void)
{
  PDO_ResetOutputs();
  return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    This function is called in ECAT FreeRun mode when the state transition from
 \brief  PREOP to SAFEOP is done, a local timer interrupt could be started
 \brief  that the Application will be called with a higher priority than the the mailbox handling
 \brief  (this is not implemented in this example yet, in ECAT FreeRun mode the Application
 \brief  will be called from the main loop)

*////////////////////////////////////////////////////////////////////////////////////////

void    APPL_StartFreeRunTimer(void)
{

}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    This function shall be called every 1ms.
 \brief If the switch ECAT_TIMER_INT is 0, the watchdog control is implemented without using
 \brief interrupts. In this case a local timer register is checked every ECAT_Main cycle 
 \brief and the function is triggered if 1 ms is elapsed
 *////////////////////////////////////////////////////////////////////////////////////////

void ECAT_CheckTimer(void)
{
    if(sSyncManOutPar.u32CycleTime == 0)
    {
        u16BusCycleCntMs++; 
    }

/*ECATCHANGE_START(V4.40) ESM2*/
    /*increment the statetransition timeout counters*/
    if(bEcatWaitForAlControlRes)
    {
        if(nEcatStateTrans == SAFEOP_2_OP)
        {
            u16SafeOpToOpCounter++;
        }
    }
/*ECATCHANGE_END(V4.40) ESM2*/

#if !ESC_SM_WD_SUPPORTED
/*ECATCHANGE_START(V4.40) WD1*/
    /*The SyncManager watchdog is not supported, the local watchdog is used*/
    ECAT_CheckWatchdog();
/*ECATCHANGE_END(V4.40) WD1*/
#endif
#if LEDS_SUPPORTED
    ECAT_SetLedIndication();
#endif

#if DC_SUPPORTED
    DC_CheckWatchdog();
#endif
}

/* ECATCHANGE_START(V4.40) HW0*/
#if AL_EVENT_ENABLED
#if _PIC18
/* the pragma interrupt_level is used to tell the compiler that these functions will not
   be called at the same time from the main function and the interrupt routine */
#pragma interrupt_level 1
#endif
void PDI_Isr(void)
{
    /* get the AL event register */
    UINT16    ALEvent;    
#if BYTE_NOT_SUPPORTED
    VARVOLATILE UINT16    wdummy;
#else
    VARVOLATILE UINT8 dummy;
#endif

    /* get the AL event in EscALEvent */
    ALEvent = HW_GetALEventRegister();
    ALEvent = SWAPWORD(ALEvent);

    if ( ALEvent & PROCESS_OUTPUT_EVENT )
    {
#if DC_SUPPORTED
        if(bDcSyncActive && bDcRunning)
        {
                bSmSyncToggle = FALSE;
        }
        if(sSyncManOutPar.u32SmEventMissedCounter > 0)
            sSyncManOutPar.u32SmEventMissedCounter--;
#endif

/*ECATCHANGE_START(V4.40) TIMER1*/
        /*calculate the cycle time if device is in SM Sync mode and Cycle time was not calculated yet*/
        if ( !bDcSyncActive && bEscIntEnabled)
        {

            if(sSyncManOutPar.u16GetCycleTime == 1)
            {
                /*get bus cycle time triggert */
                sSyncManOutPar.u32CycleTime = 0;
                sSyncManInPar.u32CycleTime  = 0;
                u16BusCycleCntMs = 0;
                bCycleTimeMeasurementStarted = TRUE;
                sSyncManOutPar.u16GetCycleTime = 0;
                StartTimerCnt = (UINT32) HW_GetTimerRegister();
            }
/*ECATCHANGE_START(V4.40) TIMER 1*/
            else 
            {
                if(bCycleTimeMeasurementStarted == TRUE)
                {
                    UINT32 CurTimerCnt = (UINT32)HW_GetTimerRegister();

                    sSyncManOutPar.u32CycleTime = (UINT32)u16BusCycleCntMs * 1000000 + (((INT32)(CurTimerCnt-StartTimerCnt))*1000000/ECAT_TIMER_INC_P_MS);    //get elapsed cycle time in ns
                    sSyncManInPar.u32CycleTime  = sSyncManOutPar.u32CycleTime ;
                    u16BusCycleCntMs = 0;
                    StartTimerCnt = 0;
                    bCycleTimeMeasurementStarted = FALSE;

#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
                    Diag_CreateNewMessage(DIAG_CODE_APPL_SYNC,DIAG_MSG_TYPE_WARNING,0xF,0,NULL);
/*ECATCHANGE_END(V4.40) DIAG1*/
#endif

/*ECATCHANGE_START(V4.40) CiA402 2 */
                /* CiA402 Motion controller cycle time is only set if DC Synchronisation is active*/
/*ECATCHANGE_END(V4.40) CiA402 2 */
                }
/*ECATCHANGE_END(V4.40) TIMER 1*/
            }
        }
/*ECATCHANGE_END(V4.40) TIMER1*/
        /* Outputs were updated, set flag for watchdog monitoring */
        bEcatFirstOutputsReceived = TRUE;
        /* reset watchdog counter */
        EcatWdCounter = 0;
        if ( bEcatOutputUpdateRunning )
        {
            /* slave is in OP, update the outputs */
            PDO_OutputMapping();
        }
        else
        {
            /* Slave is in SAFEOP, read first and last byte to acknowledge the event */

#if BYTE_NOT_SUPPORTED
            HW_EscReadWordIsr(wdummy,nEscAddrOutputData);
            HW_EscReadWordIsr(wdummy,(nEscAddrOutputData+nPdOutputSize-2));
#else
            HW_EscReadByteIsr(dummy,nEscAddrOutputData);
            HW_EscReadByteIsr(dummy,(nEscAddrOutputData+nPdOutputSize-1));
#endif
        }
    }

    /*if DC Mode is enabled ECAT_Application is called from Sync0Isr*/

    if ( !bDcSyncActive && bEscIntEnabled )    //only set in SM Sync mode
    {
        /* ECAT synchron Mode is active */ 
        if ( ALEvent & (PROCESS_OUTPUT_EVENT | PROCESS_INPUT_EVENT) )
        {
            /* Application is synchronized to SM2-event (output size > 0) 
                or SM3-event (output size = 0, in that case PDO_InputMapping will be called 
                from ECAT_Application to acknowledge the SM3-event) */
            ECAT_Application();    
        }
    }
}
#endif //#if AL_EVENT_ENABLED

#if DC_SUPPORTED
void Sync0_Isr(void)
{
    bDcRunning = TRUE;
    Sync0WdCounter = 0;

    /*if SM Sync toggle is true no SM event received between two Sync events*/
    if(bSmSyncToggle)
    {
        sSyncManOutPar.u32SmEventMissedCounter = sSyncManOutPar.u32SmEventMissedCounter + 3;    
    }
    bSmSyncToggle = TRUE;

    if(bDcSyncActive)
    {
        /* Application is synchronized to SYNC0 event*/
        ECAT_Application();
    }
}
#endif
/* ECATCHANGE_END(V4.40) HW0*/
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function shall called within a 1ms cycle.
        Set Run and Error Led depending on the Ledstate

*////////////////////////////////////////////////////////////////////////////////////////
#if LEDS_SUPPORTED
void     ECAT_SetLedIndication(void)
{
    static UINT16 ms = 0;    
    static UINT16 RunCounter = 0;
    static UINT16 ErrorCounter = 0;

    static UINT8 u8PrevErrorLed = LED_OFF ;
    static UINT8 u8PrevRunLed = LED_OFF ;

    // this code should be called every ms in average
    if ( bEcatOutputUpdateRunning )
    {
        // in OP the EtherCAT state LED is always 1 and ErrorLED is 0
        bEtherCATRunLed = TRUE;
        bEtherCATErrorLed = FALSE;
    }
    else
    {
        ms++;
        if(ms == 50 || ms == 100 ||ms == 150 ||ms == 200)    //set flickering LED if required
        {
            /*Set run Led State*/
            switch ( nAlStatus & 0x0F )
            {
            case STATE_INIT:    
                // in INIT the EtherCAT state LED is off
                u8EcatRunLed = LED_OFF;
                break;
            case STATE_PREOP:    
                // in PREOP the EtherCAT state LED toggles every 200 ms
                u8EcatRunLed = LED_BLINKING;
                break;
            case STATE_SAFEOP:
                // in SAFEOP the EtherCAT state LED is 200 ms on and 1s off
                u8EcatRunLed = LED_SINGLEFLASH;
                break;
            default:
                u8EcatRunLed = LED_FLICKERING;
                break;
            }//switch nAlStatus

            /*Calculate current Run LED state*/
            if(u8EcatRunLed & 0x20 || ms == 200)    //if fast flag or slow cycle event
            {
                UINT8 NumFlashes = (u8EcatRunLed & 0x1F)+((u8EcatRunLed & 0x1F)-1);    //total number
                /*generate LED code*/
                if(u8EcatRunLed != u8PrevRunLed)    //state changed start with active LED
                {
                    if(u8EcatRunLed & 0x80)    //invert flag enable?
                            bEtherCATRunLed = FALSE;
                    else
                        bEtherCATRunLed = TRUE;

                    RunCounter = 1;
                }
                else    //second and following LED cycle
                {
                    if(u8EcatRunLed & 0x40)    //toggle LED bit on
                    {
                        bEtherCATRunLed = !bEtherCATRunLed;

                        if(NumFlashes)    //NumFlashes defined => limited LED toggle
                        {
                            RunCounter++;

                            if(RunCounter > NumFlashes)    //toggle led finished
                            {
                                if(u8EcatRunLed & 0x80)    //invert flag enable?
                                    bEtherCATRunLed = TRUE;
                                else
                                    bEtherCATRunLed = FALSE;
                                
                                if(RunCounter > (NumFlashes+5))        //toggle time + 5 cycles low
                                    RunCounter = 0;
                            }
                        }
                    }
                    else
                        bEtherCATRunLed = (u8EcatRunLed & 0x01);    
                }
                u8PrevRunLed = u8EcatRunLed;
            }

            /*Calculate current Error LED state*/
            if(u8EcatErrorLed & 0x20 || ms == 200)    //if fast flag or slow cycle event
            {
                UINT8 NumFlashes = (u8EcatErrorLed & 0x1F)+((u8EcatErrorLed & 0x1F)-1);    //total number
                /*generate LED code*/
                if(u8EcatErrorLed != u8PrevErrorLed)    //state changed start with active LED
                {
                    if(u8EcatErrorLed & 0x80)    //invert flag enable?
                        bEtherCATErrorLed = FALSE;
                    else
                        bEtherCATErrorLed = TRUE;

                    ErrorCounter = 1;
                }
                else    //second and following LED cycle
                {
                    if(u8EcatErrorLed & 0x40)    //toggle LED bit on
                    {
                        bEtherCATErrorLed = !bEtherCATErrorLed;
                        
                        if(NumFlashes)    //NumFlashes defined => limited LED toggle
                        {
                            ErrorCounter++;

                            if(ErrorCounter > NumFlashes)    //toggle led finished
                            {
                                if(u8EcatErrorLed & 0x80)    //invert flag enable?
                                    bEtherCATErrorLed = TRUE;
                                else
                                    bEtherCATErrorLed = FALSE;

                                if(ErrorCounter > (NumFlashes+5))        //toggle time + 5 cycles low
                                    ErrorCounter = 0;
                            }
                        }
                    }
                    else
                        bEtherCATErrorLed = (u8EcatErrorLed & 0x01);    
                }

                u8PrevErrorLed = u8EcatErrorLed;
            }
            
            if(ms == 200)
                ms = 0;
        }
    }
    /* set the EtherCAT-LED */
/* ECATCHANGE_START(V4.40) HW0*/
    HW_SetLed(((UINT8)bEtherCATRunLed),((UINT8)bEtherCATErrorLed));
/* ECATCHANGE_END(V4.40) HW0*/

}
#endif
/////////////////////////////////////////////////////////////////////////////////////////
/**
\return     0 if initialization was successful 

 \brief    This function initializes the EtherCAT Sample Code

*////////////////////////////////////////////////////////////////////////////////////////

UINT8 MainInit(void)
{
    UINT8 u8Err = 0;
    /* initializes the Hardware and the EtherCAT Slave Controller */
    u8Err = HW_Init();

    if(u8Err == 0)
    {
        /* initializes the EtherCAT Slave Interface */
        ECAT_Init();

        /* initialize the objects */
        COE_ObjInit();

        /* initialize the process data sizes */
    #if !CiA402_DEVICE
    /*the pdo mapping is generated in the state change from PREOP to SAFEOP*/
        PDO_GenerateMapping();
    #endif

/* ECATCHANGE_START(V4.40) TIMER1*/
        /*Timer inittialization*/
        u16BusCycleCntMs = 0;
        StartTimerCnt = 0;
        bCycleTimeMeasurementStarted = FALSE;
/* ECATCHANGE_END(V4.40) TIMER1*/
    }
    return u8Err;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function shall be called cyclically from main

*////////////////////////////////////////////////////////////////////////////////////////
 static uint16_t CurTimer = 0;

void MainLoop()
{
        /*检测到底部总线错误，向主站发送0x2b错误码，并切换状态至safeop*/
        if (ucBusErrFlag == BOTTOM_BUS_ERR_HAPPEN)
        {
            ucBusErrFlag = BOTTOM_BUS_ERR_HANDDLE;
            ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_NOVALIDINPUTSANDOUTPUTS);
            return;
        }
        
        /* FreeRun-Mode:  bEscIntEnabled = FALSE, bDcSyncActive = FALSE
           Synchron-Mode: bEscIntEnabled = TRUE, bDcSyncActive = FALSE
           DC-Mode:       bEscIntEnabled = FALSE, bDcSyncActive = TRUE */
        if ( (!bEscIntEnabled || !bEcatFirstOutputsReceived)     /* SM-Synchronous, but not SM-event received */
#if DC_SUPPORTED
          && !bDcSyncActive                                               /* DC-Synchronous */
#endif
            )
        {
            /* if the application is running in ECAT Synchron Mode the function COE_Application is called
               from the ESC interrupt routine (in mcihw.c or spihw.c),
               in ECAT Synchron Mode it should be additionally checked, if the SM-event is received 
               at least once (bEcatFirstOutputsReceived = 1), otherwise no interrupt is generated
               and the function COE_Application has to be called here (with interrupts disabled,
               because the SM-event could be generated while executing COE_Application) */
            if ( !bEscIntEnabled )
            {
                /* application is running in ECAT FreeRun Mode, 
                   first we have to check, if outputs were received */
                UINT16 ALEvent = HW_GetALEventRegister();
                ALEvent = SWAPWORD(ALEvent);

                if ( ALEvent & PROCESS_OUTPUT_EVENT )
                {
                    /* set the flag for the state machine behaviour */
                    bEcatFirstOutputsReceived = TRUE;
                    /* reset watchdog counter */
                    EcatWdCounter = 0;
                    if ( bEcatOutputUpdateRunning )
                    {
                        /* update the outputs */
                        PDO_OutputMapping();
                    }
                }
                else if ( nPdOutputSize == 0 )
                {
                    /* if no outputs are transmitted, the watchdog must be reset, when the inputs were read */
                    if ( ALEvent & PROCESS_INPUT_EVENT )
                    {
                        /* Outputs were updated, set flag for watchdog monitoring */
                        bEcatFirstOutputsReceived = TRUE;
                        /* reset watchdog counter */
                        EcatWdCounter = 0;
                    }
                }
            }
            
#if AL_EVENT_ENABLED
            DISABLE_ESC_INT();
#endif
            ECAT_Application();
#if AL_EVENT_ENABLED
            ENABLE_ESC_INT();
#endif
        }

#if 1 
/*ECATCHANGE_START(V4.40) TIMER1*/
        /* there is no interrupt routine for the hardware timer so check the timer register if the desired cycle elapsed*/
        {
            
            CurTimer++;
            if(CurTimer>= ECAT_TIMER_INC_P_MS)
            {
                ECAT_CheckTimer();
            
                CurTimer = 0;
            }
            
            #if 0
            UINT16 CurTimer = HW_GetTimerRegister();

            if(CurTimer>= ECAT_TIMER_INC_P_MS)
            {
                ECAT_CheckTimer();
            
                HW_ClearTimerRegister();
            }
            #endif   
        }
/*ECATCHANGE_END(V4.40) TIMER1*/
#endif

        /* call EtherCAT functions */
        ECAT_Main();

        /* call lower prior application part */
        COE_Main();
/*ECATCHANGE_START(V4.40) ECAT2*/
        CheckIfLocalError();
/*ECATCHANGE_END(V4.40) ECAT2*/

#if ESC_SM_WD_SUPPORTED
/*ECATCHANGE_START(V4.40) WD1*/
        /*if the watchdog is enabled check the the process data watchdog in the ESC
        and set the AL status code 0x1B if the watchdog expired*/
        if ( EcatWdValue != 0 )
        {
            UINT16 WdStatusOK = 0;

            HW_EscReadWord(WdStatusOK,ESC_SM_WD_STATUS);
            if(!WdStatusOK)
            {
                /*The device is in OP state*/
            if (bEcatOutputUpdateRunning 
#if !OP_PD_REQUIRED                
                && bEcatFirstOutputsReceived
#endif
                )
                {
                    ECAT_StateChange(STATE_SAFEOP,ALSTATUSCODE_SMWATCHDOG);
                }
                else
                {
                    bEcatFirstOutputsReceived = FALSE;
                }
            }
        }
/*ECATCHANGE_END(V4.40) WD1*/
#endif
#if CiA402_DEVICE
    if(bEcatInputUpdateRunning)
    {
        UINT16 i;

        for(i = 0; i< LocalAxes.u16NumAxes;i++)
        {
            CiA402_StateMachine(&LocalAxes.Axes[i]);
        }
    }
#endif
}



/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    ECAT_Application (prev. SSC versions "COE_Application") 
 this function calculates and the physical process signals and tiggers the input mapping
*////////////////////////////////////////////////////////////////////////////////////////
#if _PIC18 && AL_EVENT_ENABLED
/* the pragma interrupt_level is used to tell the compiler that these functions will not
   be called at the same time from the main function and the interrupt routine */
#pragma interrupt_level 1
#endif
void ECAT_Application(void)
{
    if ( bEcatInputUpdateRunning )
    {
        /* EtherCAT slave is at least in SAFE-OPERATIONAL, update inputs */
        PDO_InputMapping();
    }

}


/////////////////////////////////////////////////////////////////////////////////////////
/**
\return     0, NOERROR_INWORK

\brief    This function calculates the process data sizes from the actual SM-PDO-Assign
            and PDO mapping
*////////////////////////////////////////////////////////////////////////////////////////

/*ECATCHANGE_START(V4.40) PDO2*/
UINT16 PDO_GenerateMapping(void)
{
    InitPDODataIndex(PDO_ARRAY_ENTRY_UP_INDEX);

    InitPDODataIndex(PDO_ARRAY_ENTRY_DOWN_INDEX);

    return 0;

}
/*ECATCHANGE_END(V4.40) PDO2*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
\param     pOutputs         pointer to the output data received from master

\brief    This function will copies the outputs from the ESC memory to the local memory
            to the hardware
*////////////////////////////////////////////////////////////////////////////////////////
/*ECATCHANGE_START(V4.40) PDO1*/
#if _PIC18  && AL_EVENT_ENABLED
/* the pragma interrupt_level is used to tell the compiler that these functions will not
   be called at the same time from the main function and the interrupt routine */
#pragma interrupt_level 1
#endif
void PDO_OutputMapping(void)
{
    UINT16 ALEvent;


    ALEvent = HW_GetALEventRegister();
    ALEvent = SWAPWORD(ALEvent);

    if ( ALEvent & PROCESS_OUTPUT_EVENT)
    {
        /* reset watchdog */
        bEcatFirstOutputsReceived = TRUE;
        EcatWdCounter = 0;

        HW_EscRead(((UINT8 *)aPdOutputData), nEscAddrOutputData, nPdOutputSize );
		if (memcmp((const char *)aPdOutputData, (const char *)LastaPdOutputData,nPdOutputSize) == 0)
		{
			return;
		}
        SyncPDOData(PDO_ARRAY_ENTRY_DOWN_INDEX, (UINT8 *)aPdOutputData, nPdOutputSize);
		memcpy(LastaPdOutputData, aPdOutputData, nPdOutputSize);
    }
}
/*ECATCHANGE_END(V4.40) PDO1*/
/////////////////////////////////////////////////////////////////////////////////////////
/**
\param     pInputs         pointer to the output data received from master

\brief    This function will copies the inputs from the local memory to the ESC memory
            to the hardware
*////////////////////////////////////////////////////////////////////////////////////////
/*ECATCHANGE_START(V4.40) PDO1*/
#if _PIC18 && AL_EVENT_ENABLED
/* the pragma interrupt_level is used to tell the compiler that these functions will not
   be called at the same time from the main function and the interrupt routine */
#pragma interrupt_level 1
#endif
void PDO_InputMapping(void)
{
    SyncPDOData(PDO_ARRAY_ENTRY_UP_INDEX, (UINT8 *)aPdInputData, nPdInputSize);
    HW_EscWrite(((UINT8 *) aPdInputData), nEscAddrInputData, nPdInputSize );
}
/*ECATCHANGE_END(V4.40) PDO1*/

/////////////////////////////////////////////////////////////////////////////////////////
/**

\brief    This function resets the outputs
*////////////////////////////////////////////////////////////////////////////////////////

void PDO_ResetOutputs(void)
{
#if EL9800_APPLICATION
    UINT16 i;    
   for (i = 1; i < BYTE2WORD(SIZEOF(sDOOutputs)); i++)
      ((UINT16 *) &sDOOutputs)[i] = 0;
#elif SAMPLE_APPLICATION
/*ECATCHANGE_START(V4.40) ECAT3*/
    //OutputCounter = 0;
/*ECATCHANGE_END(V4.40) ECAT3*/
#endif
}

/////////////////////////////////////////////////////////////////////////////////////////
/**

\brief    This function reads the inputs the first time
*////////////////////////////////////////////////////////////////////////////////////////

void PDO_ReadInputs(void)
{
#if EL9800_APPLICATION
   UINT16 i;

   for (i = 1; i < BYTE2WORD(SIZEOF(sDIInputs)); i++)
      ((UINT16 *) &sDIInputs)[i] = 0;

   for (i = 1; i < BYTE2WORD(SIZEOF(sAIInputs)); i++)
      ((UINT16 *) &sAIInputs)[i] = 0;
#elif SAMPLE_APPLICATION
/*ECATCHANGE_START(V4.40) ECAT3*/
    //InputCounter = 0;
/*ECATCHANGE_END(V4.40) ECAT3*/
#endif
   PDO_InputMapping();
}

/*ECATCHANGE_START(V4.40) ESC1*/
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param         address        address in the EEPROM to be read
 \param         size            size in WORD of EEPROM data to be read
 \param         pData            buffer for EEPROM to be read or with EEPROM data to be written
 \param        access        read (ESC_RD) or write (ESC_WR) access    

 \return     0 - success, > 0: error code

 \brief        This function is called to read or write the EEPROM data, for Motorola
 \brief        Controller (switch MOTOROLA_FORMAT set) the data has to be swapped outside
 \brief        of this function)
*////////////////////////////////////////////////////////////////////////////////////////

UINT16 ESC_EepromAccess(UINT32 address, UINT16 size, UINT16 MBXMEM *pData, UINT8 access)
{
    UINT16 i;
    UINT16 nConfig;
    UINT16 nControl;
    UINT8 u8TimeOut;
    UINT16 u16RetErr = 0;
    
    HW_EscReadWord(nConfig,ESC_EEPROM_CONFIG);
    HW_EscReadWord(nControl, ESC_EEPROM_CONTROL);

    if ( nConfig & ESCEE_ASSIGNTOPDI )    
    {
        /* register 0x500.0 is set (should be written by the master before sending
           the state transition request fro PREOP),we have access to the EEPROM */
        UINT16 step = 1; /* we write always only 1 word with one write access */
        
        if ( access == ESC_RD )
        {
            /* read access requested, we have to check if we read 2 (register 0x502.6=0) 
               or 4 words (register 0x502.6=1) with one access */
            if ( nControl & ESCEE_READBYTES )
                step = 4; /* we get 4 words with one read access */
            else
                step = 2; /* we get 2 words with one read access */
        }

        /* first we have to lock the EEPROM access that we will not be interrupted by the master
           by setting register 0x501.0 */
        nConfig = ESCEE_LOCKEDBYPDI;

        HW_EscWriteWord(nConfig,ESC_EEPROM_CONFIG);

        for (i = 0; i < size; i += step)
        {
            /* we have to set the start address in register 0x504-0x507 */

            HW_EscWrite((UINT8 *) &address, ESC_EEPROM_ADDRESS, 4);


            if ( access == ESC_RD )
            {
                /* read access, we start the reading by setting 0x502.8 
                   (will be reset automatically when reading is finished) */
                nControl = SWAPWORD(ESCEE_READ);

                HW_EscWriteWord(nControl,ESC_EEPROM_CONTROL);
            }
            else
            {
                /* write access, we write the data in register 0x508-0x509 */
                HW_EscWriteWord(pData[i],ESC_EEPROM_DATA);

                /* we start the writing by setting 0x502.9 
                   (will be reset automatically when writing is finished) */
                
                nControl = SWAPWORD(ESCEE_WRITE);

                HW_EscWriteWord(nControl, ESC_EEPROM_CONTROL);
            }

               do
            {

                /*Wait 100 cylces before reading EEPROM status*/
                u8TimeOut = 100;
                while (u8TimeOut--);

                HW_EscReadWord(nControl, ESC_EEPROM_CONTROL);

            }
            while ( nControl & (ESCEE_BUSY));

            if ( access == ESC_RD )
            {
                /* we have to check if the access was without errors */
                if ( nControl & ESCEE_ERROR )
                {
                    u16RetErr = ALSTATUSCODE_EE_ERROR;
                    break;
                }
                else
                {
                    /* read access, get the data from register 0x508-0x50B(0x50F) */
                    if ( step == 4 )
                    {
                        /* we have to get 4 words */
                        HW_EscRead((UINT8 *) &pData[i], ESC_EEPROM_DATA, 8);
                    
                    }
                    else
                    {
                        /* we have to get 2 words */
                        HW_EscRead((UINT8 *) &pData[i], ESC_EEPROM_DATA, 4);
                    }
                }
            }
            else
            {
                HW_EscReadWord(nControl, ESC_EEPROM_CONTROL);


                if ( nControl & ESCEE_ERROR )
                {
                    u16RetErr =  ALSTATUSCODE_EE_ERROR;
                    break;
                }
            }

            /* now we increment the address */
            address += step;
        }
        /* we have to unlock the EEPROM access by resetting register 0x501.0 */
        nConfig = 0;

        HW_EscWriteWord(nConfig, ESC_EEPROM_CONFIG);

    }
    else
    {
         u16RetErr = ALSTATUSCODE_EE_NOACCESS;
    }

    /* clear EEPROM control register 0x500 */
    nConfig = 0;
    HW_EscWriteWord(nConfig, ESC_EEPROM_CONFIG);

    return u16RetErr;
}

#if ESC_EEPROM_ACCESS_SUPPORT
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     success : ALSTATUSCODE_WAITFORCOLDSTART 
            failed  : EEPROM ERRROR Code

 \brief        This function recalculates the EEPROM CRC and writes the updated value to EEPROM.
            After writing the ESC Config Area a device restart is required!
 *////////////////////////////////////////////////////////////////////////////////////////
UINT16 ESC_EepromWriteCRC(void)
{
    UINT16 u16Return = ALSTATUSCODE_UNSPECIFIEDERROR;
    UINT16 EscCfgData[8];
    UINT16 u16Crc = 0x00FF;
    UINT16 i,j;
                    
    u16Return = ESC_EepromAccess(0,7,(UINT16 *)EscCfgData,ESC_RD);
    if(u16Return == 0)
    {
        UINT8 *pData = (UINT8 *)EscCfgData;

        for(i = 0; i < 14; i++ )
        {
            u16Crc ^= pData[i];

            for(j=0; j<8; j++ )
            {
            if( u16Crc & 0x80 )
                u16Crc = (u16Crc<<1) ^ 0x07;
            else
                u16Crc <<= 1;
            }
        }

        /*only low Byte shall be written*/
        u16Crc &= 0x00FF; 

        /*write new claculated Crc to Esc Config area*/
        u16Return = ESC_EepromAccess(7,1,&u16Crc,ESC_WR);
        if(u16Return == 0)
        {
            u16Return =  ALSTATUSCODE_WAITFORCOLDSTART;       
        }
    }
   
    return u16Return;
}
/*ECATCHANGE_END(V4.40) ESC1*/
#endif //ESC_EEPROM_ACCESS_SUPPORT


/** @} */
