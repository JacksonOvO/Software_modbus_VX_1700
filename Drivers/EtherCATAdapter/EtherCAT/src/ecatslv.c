/** 
\defgroup ecatslv ecatslv.c: EtherCAT Slave State Machine
\brief Changes to version V4.40:\n
\brief V4.42 ESM1: Reset local error flag if master set the acknowledge bit (0x120.4)
\brief Changes to version V4.30:\n
\brief V4.40 ESM5: Enable ouput SyncManager if local error acknowledged
\brief V4.40 HW0: Use common hardware access functions
\brief V4.40 PDO3: Add support if only input process data is used
\brief V4.40 ECAT4: Add read SM activation register to acknowledge SM Change event
\brief V4.40 PDO2: Check if max process data size was exceed
\brief V4.40 DIAG1: add diagnosis message support
\brief V4.40 ESM4: Change Check WD setup; add define OP_PD_REQUIRED (defines if process data required in statechange to OP)
\brief V4.40 WD1: change WD behavior depending if process data required in OP state
\brief V4.40 MBX4: Change processing order of mailbox SyncManager flags
\brief V4.40 ECAT1: Merge content of HW_Main (spihw.c /mcihw.c) to ECAT_Main
\brief V4.40 ECAT2: Added CheckIfLocalError() to check local flags and set ALStatus /Al Status code if required. This function is called cyclic from MainLoop.
\brief V4.40 ESM2: Add AL_ControlRes() to complete pending state requests. Change SafeOP to OP state response
\brief V4.40 ESM1: Prevent double call of StopOutputHandler()
\brief V4.40 BOOT1: Enable Mailbox SyncManger on state change to BOOT state (to enable FoE)
\brief V4.40 ESM3: Change State machine bahviour according to ETG.1000 V1.0.2 (statechange #26)
\brief V4.40 LED1: Set error blink code
\brief V4.40 TIMER1: Added DC_CheckWatchdog() triggered from ECAT_CheckTimer(). Change local Sync0 watchdog variables. Change bus cylce calculation
\brief V4.40 WD1: Change check process data watchdog settings
\brief Changes to version V4.20:\n
\brief V4.30 OBJ 3: initialize the object dictionary in statechange INIT->PREOP; clear object dictionary in state change PREOP->INIT
\brief V4.30 SYNC: add 0x1C32:10; 0x1C33:10 (Sync0 cycle), change synchronisation control functionality
\brief V4.30 CiA402: add CiA402_Init() call in state change from PREOP to SAFEOP if DC synchronisation is enabled,
\brief                    else the Init function is called when bus cycle time is calculated [CalcSMCycleTime() ].
\brief                    trigger error handling if the EtherCAT satemachine gets a transition from OP to an "lower" state    
\brief V4.20 ECAT 1: add LEGACY_MODE behaviour in ECAT_CheckWatchdog()
\brief V4.20 DC 1: Add DC pending Statemachine handling and Dc watchdog functionality
\brief V4.20 ESM 2: Add State transition from BOOT to INIT
\brief V4.20 ESM 1: Non LEGACY_MODE State change handling
\brief V4.11 Renamed the functionparameter "code" of Function "SendSmFailedEmergency() to avoid 
\brief problems with some compilers"\n 
\brief V4.11 ECAT 1: Fixed a possible problem with statechange Init -> SafeOP. The output syncmanager 
\brief was enabled by the statechange-flag and not by the actual state\n
\brief V4.11 LED 1: Clear the error LED during erroracknowledgement\n 
\brief V4.11 ESC 1: fixed size of MBXHEADER in the TFOEMBX struct \n 
\brief Changes to version V4.08:\n
\brief V4.10 ECAT 1: clear bEcatOutputsReceived in startMailboxhandler()\n 
\brief V4.10 ECAT 2: clear bEcatOutputsReceived in stopMailboxhandler()\n
\brief V4.10 ECAT 3: when switching from INIT to BOOT the SM settings shall be checked\n
\brief V4.10 ECAT 4: APPL_StartInputHandler shall always be called and bEcatInputUpdateRunning shall always be set
\brief               in StartInputHandler independent of the input size\n 
\brief V4.10 ECAT 5: AL_ControlInd: the error acknowledge behaviour was changed 
\brief               according to the protocol enhancements and the conformance test\n
\brief V4.10 ECAT 6: AL_ControlInd: if a state transitions failed the corresponding stop function is 
\brief               called to get a consistent set of variables\n
\brief V4.10 ECAT 7: the local application requested to leave the state OP so we have to disable the SM2
\brief                    and make the state change from OP to SAFEOP by calling StopOutputHandler\n
\brief V4.10 ECAT 8: the AL Status Code has to be reset if the error was acknowledged by the master\n
\brief V4.10 ECAT 9: ECAT_StateChange: when waiting for a State Change response from the application the
\brief               AL Status shall only be written if the final state was reached\n
\brief Changes to version V4.07:\n
\brief V4.08 ECAT 1: The watchdog value was not rounded up\n
\brief V4.08 ECAT 2: The value of u16WdValue was not set 0 if the register 0x420 is 0\n
\brief V4.08 ECAT 3: The AlStatusCode is changed as parameter of the function AL_ControlInd\n
\brief V4.08 ECAT 4: In a state transition OP2PREOP, SAFEOP2INIT or OP2INIT is requested, 
\brief               this was not working correctly if one of the application fucntions
\brief               APPL_StopInputHandler or APPL_StopOutputHandler were returning NOERROR_INWORK
\brief               (because only the first state transition was made in that case)\n
\brief V4.08 AOE 1:    AoE was added\n
\brief Changes to version V4.06:\n
\brief V4.07 ECAT 1: The sources for SPI and MCI were merged (in ecat_def.h 
\brief                    set the switch MCI_HW to 1 when using the MCI,
\brief                    set the switch SPI_HW to 1 when using the SPI\n
\brief Changes to version V4.00:\n
\brief V4.01 ECAT 1: The Output sync Manager was not disabled when the state OP was left
\brief               by a local request (watchdog or io error)\n
\brief V4.01 ECAT 2: APPL_StopOutputHandler returns an UINT16\n
\brief V4.01 ECAT 3: TwinCAT compatibility mode: The state transition to OP is allowed when the
\brief                     WD-Trigger-Bit of the SM2-Control-Byte (0x814.6) is FALSE, in that case the
\brief                     watchdog will not be started before the outputs were received the first time\n
\brief V4.01 ECAT 4: "else" was too much\n
\brief Changes to version V3.20:\n
\brief V4.00 ECAT 1: The handling of the Sync Manager Parameter was included according to
\brief               the EtherCAT Guidelines and Protocol Enhancements Specification\n
\brief V4.00 ECAT 2: The output sync manager is initialized during the state transition
\brief               from PREOP to SAFEOP that the master can check if the slave could update
\brief               inputs and outputs before switching the slave to OP\n
\brief               behaviour according to the EtherCAT Guidelines and Protocol Enhancements Specification\n
\brief V4.00 ECAT 3: The watchdog will be enabled in SAFE-OP that it can be checked if the last SM event
\brief               was received during the watchdog time before switching to OP\n
\brief V4.00 ECAT 4: The function CheckSmChannelParameters is included in the function 
\brief               CheckSmSettings to get a better overview\n
\brief V4.00 ECAT 5: In synchronous mode the slave should support 1- and 3-buffer mode, 3-buffer mode
\brief               should be the standard setting, because the controlling if the process data was updated
\brief               should be done with the TxPDO Toggle, but the 1-buffer mode should be settable too,
\brief               that the master could easily check if all slaves are synchronous by checking the 
\brief               the working counter (if the outputs were not read or the inputs were not written
\brief               the ESC of the slave would not increment the working counter with expected value
\brief               if the 1-buffer mode is running)\n
\brief V4.00 ECAT 6: The function ECAT_StateChange was added, which the application should call if a local error
\brief                    is detected (with the parameters alStatus = STATE_SAFEOP, alStatusCode = error code (> 0x1000))
\brief                    or gone (with the parameters alStatus = STATE_OP, alStatusCode = 0)
\brief                    or if one of the functions APPL_StartMailboxHandler, APPL_StopMailboxHandler, APPL_StartInputHandler,
\brief                    APPL_StopInputHandler, APPL_StartOutputHandler, APPL_StopOutputHandler has returned NOERROR_INWORK
\brief                    to acknowledge the last state transition (with the parameters alStatus = new AL-Status, alStatusCode =
\brief                    new AL-Status-Code)\n
\brief V4.00 ECAT 7: The return values for the AL-StatusCode were changed to UINT16\n

    
\version 4.42
\date    26.01.2011
*/

//---------------------------------------------------------------------------------------
/**
\ingroup ecatslv    
\file ecatslv.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#define    _ECATSLV_    1
#include "ecatslv.h"
#undef    _ECATSLV_
#define    _ECATSLV_    0

#include "mailbox.h"
#if COE_SUPPORTED
#include "ecatcoe.h"
#endif
#if BOOTSTRAPMODE_SUPPORTED
#include    "bootmode.h"
#endif // BOOTSTRAPMODE_SUPPORTED
#if EMERGENCY_SUPPORTED
#include    "emcy.h"
#endif
#include "ecatappl.h"
#if AOE_SUPPORTED
#include "ecataoe.h"
#endif
#include "objdef.h"

#include "coeappl.h"

#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
#include "diag.h"
/*ECATCHANGE_END(V4.40) DIAG1*/
#endif
#if CiA402_DEVICE
#include "cia402appl.h"
#endif
#include "ET1100Driver.h"
#include "GwOptions.h"
/*--------------------------------------------------------------------------------------
------    
------    local Types and Defines
------    
--------------------------------------------------------------------------------------*/
extern ModuleName_t gtaSlaveModuleName[MAX_SLAVE_STATION_COUNT];
extern GWLedStatus_e GWLedState;


/*-----------------------------------------------------------------------------------------
------  
------    local variables and constants
------    
-----------------------------------------------------------------------------------------*/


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
\addtogroup ecatslv
@{
*/

#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param  channel        Sync Manager channel
 \param  faultyCode        ESM Sync Manager faultyCode
 \param  pSyncMan        Invalid Sync Manager
 
 \brief    This function sends an emregency when SM channel check failed

*////////////////////////////////////////////////////////////////////////////////////////
void Diag_DumpInvalidSMSetting(UINT8 channel, UINT8 faultyCode,TSYNCMAN ESCMEM *pSyncMan)
{
    UINT8 NumParam = 2;
    TDIAGMSGPARAMINFO aParam[2];
    UINT16 TextID = 0x10; //base false SM setup TextID
    UINT16 FalseValue = 0;
    
    if(faultyCode > 0)
    {
        switch(faultyCode)
        {
            case SYNCMANCHODDADDRESS :
            case SYNCMANCHADDRESS :
                FalseValue = pSyncMan->PhysicalStartAddress;
                TextID +=1;
                break;
            case SYNCMANCHSIZE    :
                FalseValue = pSyncMan->Length;
                TextID +=2;
                break;
            case SYNCMANCHSETTINGS: 
                FalseValue = pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL];
                TextID +=3;
                break;
        }

        aParam[0].ParamFlags = (DIAG_MSG_PARAM_TYPE_DATA << DIAG_MSG_PARAM_TYPE_OFFSET) | (UINT16)DEFTYPE_UNSIGNED8;
        aParam[0].Address = (MEM_ADDR)&channel;

        aParam[1].ParamFlags = (DIAG_MSG_PARAM_TYPE_DATA << DIAG_MSG_PARAM_TYPE_OFFSET) | (UINT16)DEFTYPE_UNSIGNED16;
        aParam[1].Address = (MEM_ADDR)&FalseValue;

        Diag_CreateNewMessage(DIAG_CODE_EMCY(EMCY_SM_ERRORCODE),DIAG_MSG_TYPE_ERROR,TextID,NumParam,aParam);
    }
}
/*ECATCHANGE_END(V4.40) DIAG1*/
#endif //#if DIAGNOSIS_SUPPORTED

#if COE_SUPPORTED && EMERGENCY_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param  channel        SM channel
 \param  faultyCode        faulty SM channel word
 
 \brief    This function sends an emregency when SM channel check failed

*////////////////////////////////////////////////////////////////////////////////////////

void    SendSmFailedEmergency(UINT8 channel, UINT8 faultyCode)
{
    TEMCYMESSAGE EMCYMEM *    pEmcy    = EMCY_GetEmcyBuffer();

    if ( pEmcy )
    {
        /* Emergency buffer is available, the faultyCode gives the information about the error reason
           and has to be decremented to match the following definitions:
             8: Sync Manager 2 does not support an odd address
             9: Address of Sync Manager 2 is not supported
            10: Size of Sync Manager 2 is not supported
            11: Settings of Sync Manager 2 are not supported
            12: Sync Manager 3 does not support an odd address
            13: Address of Sync Manager 3 is not supported
            14: Size of Sync Manager 3 is not supported
            15: Settings of Sync Manager 3 are not supported
            16: Sync Manager 4 does not support an odd address
            17: Address of Sync Manager 4 is not supported
            18: Size of Sync Manager 4 is not supported
            19: Settings of Sync Manager 4 are not supported
            20: Sync Manager 5 does not support an odd address
            21: Address of Sync Manager 5 is not supported
            22: Size of Sync Manager 5 is not supported
            23: Settings of Sync Manager 5 are not supported
            24: Sync Manager 6 does not support an odd address
            25: Address of Sync Manager 6 is not supported
            26: Size of Sync Manager 6 is not supported
            27: Settings of Sync Manager 6 are not supported
            28: Sync Manager 7 does not support an odd address
            29: Address of Sync Manager 7 is not supported
            30: Size of Sync Manager 7 is not supported
            31: Settings of Sync Manager 7 are not supported
        */
        faultyCode--;                 
        /* the faultyCode is stored in byte 3 of the Emergency */
#if BYTE_NOT_SUPPORTED
        pEmcy->Emcy.Byte[EMCY_OFFS_DIAGCODE] &= ~EMCY_MASK_DIAGCODE;
        pEmcy->Emcy.Byte[EMCY_OFFS_DIAGCODE] |= ERROR_SYNCMANCH(faultyCode, channel) << EMCY_SHIFT_DIAGCODE;
#else
        pEmcy->Emcy.Byte[EMCY_OFFS_DIAGCODE] = ERROR_SYNCMANCH(faultyCode, channel);
#endif
        /* the correct settings are stored in byte 4-7 of the Emergency */
        switch (channel)
        {
        case PROCESS_DATA_OUT:
            switch (faultyCode)
            {
            case SYNCMANCHODDADDRESS:
            case SYNCMANCHADDRESS:
                /* store the minimum output address in byte 4,5 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA] = SWAPWORD(MIN_PD_WRITE_ADDRESS);
                /* store the maximum output address in byte 6,7 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = SWAPWORD(MAX_PD_WRITE_ADDRESS);
                break;
            case SYNCMANCHSIZE:        
                /* store the minimum output size in byte 4,5 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA] = SWAPWORD(nPdOutputSize);
                /* store the maximum output size in byte 6,7 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = SWAPWORD(nPdOutputSize);
                break;
            case SYNCMANCHSETTINGS:
                /* store the correct settings for the output sync manager in byte 4-7 */
                if (nPdOutputSize)
                {
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA] = SWAPWORD(0xA); //Diagdata according to ETG.1000 (0x02 + channel *4)
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = SWAPWORD(SM_ECATENABLE);
                }
                else
                {
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA] = 0;
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = 0;
                }
                break;
            }
            break;
        case PROCESS_DATA_IN:
            switch (faultyCode)
            {
            case SYNCMANCHODDADDRESS:
            case SYNCMANCHADDRESS:
                /* store the minimum input address in byte 4,5 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA]   = SWAPWORD(MIN_PD_READ_ADDRESS);
                /* store the maximum input address in byte 6,7 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = SWAPWORD(MAX_PD_READ_ADDRESS);
                break;
            case SYNCMANCHSIZE:        
                /* store the minimum input size in byte 4,5 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA]   = SWAPWORD(nPdInputSize);
                /* store the maximum input size in byte 6,7 */
                pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = SWAPWORD(nPdInputSize);
                break;
            case SYNCMANCHSETTINGS:
                /* store the correct settings for the input sync manager in byte 4-7 */
                if (nPdInputSize)
                {
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA]   = SWAPWORD(0xE); //Diagdata according to ETG.1000 (0x02 + channel *4)
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = SWAPWORD(SM_ECATENABLE);
                }
                else
                {
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA]   = 0;
                    pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = 0;
                }
                break;
            }
            break;
        default:
            pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA]   = 0;
            pEmcy->Emcy.Word[EMCY_OFFS_DIAGDATA+1] = 0;
        }

        /* set the byte 0,1 of the Emergency to the state transition fault */
        pEmcy->Emcy.Word[EMCY_OFFS_ERRORCODE] = SWAPWORD(EMCY_SM_ERRORCODE);
        /* set the byte 2 of the Emergency to the actual state */
#if BYTE_NOT_SUPPORTED
        pEmcy->Emcy.Byte[EMCY_OFFS_ERRORREGISTER] &= ~EMCY_MASK_ERRORREGISTER;
        pEmcy->Emcy.Byte[EMCY_OFFS_ERRORREGISTER] |= nAlStatus << EMCY_SHIFT_DIAGCODE;
#else
        pEmcy->Emcy.Byte[EMCY_OFFS_ERRORREGISTER] = nAlStatus;
#endif
        EMCY_SendEmergency(pEmcy);
    }
}

#endif // #if COE_SUPPORTED && EMERGENCY_SUPPORTED

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param  maxChannel    last SM channel which should be checked

 \return                 0: okay else AL Status Code

 \brief    This function checks all SM channels

*////////////////////////////////////////////////////////////////////////////////////////

UINT8    CheckSmSettings(UINT8 maxChannel)
{
    UINT8 i;
    UINT8 result = 0;
    TSYNCMAN ESCMEM *pSyncMan;

    /* check the Sync Manager Parameter for the Receive Mailbox (Sync Manager Channel 0) */
    pSyncMan = HW_GetSyncMan(MAILBOX_WRITE);
    if ( (pSyncMan->Settings.Byte[ESC_OFFS_ECATENABLE] & SM_ECATENABLE) != SM_ECATENABLE )    
        /* receive mailbox is not enabled */
        result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
    else if ( (pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & SM_INITMASK) != (ONE_BUFFER | SM_WRITESETTINGS) )
        /* receive mailbox is not writable by the master or not in one buffer mode */
        result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
    else if ( pSyncMan->Length < MIN_MBX_SIZE )
        /* receive mailbox size is too small */
        result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
    else if ( pSyncMan->Length > MAX_MBX_SIZE )
        /* receive mailbox size is too great */
        result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
     else if ( pSyncMan->PhysicalStartAddress < MIN_MBX_WRITE_ADDRESS )
        /* receive mailbox address is too small */
        result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
    else if ( pSyncMan->PhysicalStartAddress > MAX_MBX_WRITE_ADDRESS )
        /* receive mailbox address is too great */
        result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;

    if ( result == 0 )
    {
        /* check the Sync Manager Parameter for the Send Mailbox (Sync Manager Channel 1) */
        pSyncMan = HW_GetSyncMan(MAILBOX_READ);
        if ( (pSyncMan->Settings.Byte[ESC_OFFS_ECATENABLE] & SM_ECATENABLE) != SM_ECATENABLE )    
            /* send mailbox is not enabled */
            result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
        else if ( (pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & SM_INITMASK) != (ONE_BUFFER | SM_READSETTINGS) )
            /* send mailbox is not writable by the master or not in one buffer mode */
            result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
        else if ( pSyncMan->Length < MIN_MBX_SIZE )
            /* send mailbox size is too small */
            result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
        else if ( pSyncMan->Length > MAX_MBX_SIZE )
            /* send mailbox size is too great */
            result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
         else if ( pSyncMan->PhysicalStartAddress < MIN_MBX_READ_ADDRESS )
            /* send mailbox address is too small */
            result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;
        else if ( pSyncMan->PhysicalStartAddress > MAX_MBX_READ_ADDRESS )
            /* send mailbox address is too great */
            result = ALSTATUSCODE_INVALIDMBXCFGINPREOP;

    }

    if ( result == 0 && maxChannel > PROCESS_DATA_IN )
    {
        /* b3BufferMode is only set, if inputs and outputs are running in 3-Buffer-Mode when leaving this function */
        b3BufferMode = TRUE;
        /* check the Sync Manager Parameter for the Inputs (Sync Manager Channel 3) */
        pSyncMan = HW_GetSyncMan(PROCESS_DATA_IN);

        if ( (pSyncMan->Settings.Byte[ESC_OFFS_ECATENABLE] & SM_ECATENABLE) != 0 && pSyncMan->Length == 0 )
            /* the SM3 size is 0 and the SM3 is not active */
            result = SYNCMANCHSETTINGS+1;
        else if ( (pSyncMan->Settings.Byte[ESC_OFFS_ECATENABLE] & SM_ECATENABLE) == SM_ECATENABLE )
        {
            /* Sync Manager Channel 3 is active, input size has to greater 0 */
/*ECATCHANGE_START(V4.40) PDO2*/
            if ( pSyncMan->Length != nPdInputSize || nPdInputSize == 0 || pSyncMan->Length > MAX_PD_INPUT_SIZE)
/*ECATCHANGE_END(V4.40) PDO2*/
                /* sizes don't match */
                result = SYNCMANCHSIZE+1;
            else
                /* sizes matches */
            if ( (pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & SM_PDINITMASK) == SM_READSETTINGS )
            {
                /* settings match */
                if ( ( ( nAlStatus == STATE_PREOP )&&( pSyncMan->PhysicalStartAddress >= MIN_PD_READ_ADDRESS )&&( pSyncMan->PhysicalStartAddress <= MAX_PD_READ_ADDRESS ) )
                   ||( ( nAlStatus != STATE_PREOP )&&( pSyncMan->PhysicalStartAddress == nEscAddrInputData ) )
                    ) 
                {
                    /* addresses match */
                    if ( (pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & SM_INITMASK) == (ONE_BUFFER | SM_READSETTINGS) )
                        /* inputs are running in 1-Buffer-Mode, reset flag b3BufferMode */
                        b3BufferMode = FALSE;
                }
                else
                    /* input address is out of the allowed area or has changed in SAFEOP or OP */
                    result = SYNCMANCHADDRESS+1;
            }
            else
                /* input settings do not match */
                result = SYNCMANCHSETTINGS+1;
        }
        else if ( pSyncMan->Length != 0 || nPdInputSize != 0 )
            /* input size is not zero although the SM3 channel is not enabled */
            result = SYNCMANCHSIZE+1;

        if ( result != 0 )
        {
#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
            Diag_DumpInvalidSMSetting(PROCESS_DATA_IN,(result-1),pSyncMan);
/*ECATCHANGE_END(V4.40) DIAG1*/
#elif EMERGENCY_SUPPORTED && (COE_SUPPORTED || SOE_SUPPORTED)
            /* state transition refused, send an Emergency with the error and the correct settings */
            SendSmFailedEmergency(PROCESS_DATA_IN, result);
#endif
            result = ALSTATUSCODE_INVALIDSMINCFG;
        }
    }
//    else 
        
    if ( result == 0 && maxChannel > PROCESS_DATA_OUT )
    {
        /* check the Sync Manager Parameter for the Outputs (Sync Manager Channel 2) */
        pSyncMan = HW_GetSyncMan(PROCESS_DATA_OUT);

        if ( (pSyncMan->Settings.Byte[ESC_OFFS_ECATENABLE] & SM_ECATENABLE) != 0 && pSyncMan->Length == 0 )
            /* the SM2 size is 0 and the SM2 is not active */
            result = SYNCMANCHSETTINGS+1;
        else if ( (pSyncMan->Settings.Byte[ESC_OFFS_ECATENABLE] & SM_ECATENABLE) == SM_ECATENABLE )
        {
            /* Sync Manager Channel 2 is active, output size has to greater 0 */
/*ECATCHANGE_START(V4.40) PDO2*/
            if ( pSyncMan->Length == nPdOutputSize && nPdOutputSize != 0 && pSyncMan->Length <= ((UINT16)MAX_PD_OUTPUT_SIZE))
/*ECATCHANGE_END(V4.40) PDO2*/
            
            {
                /* sizes match */
                if ( (pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & SM_PDINITMASK) == SM_WRITESETTINGS )
                {
                    /* settings match */
                    if ( ( ( nAlStatus == STATE_PREOP )&&( pSyncMan->PhysicalStartAddress >= MIN_PD_WRITE_ADDRESS )&&( pSyncMan->PhysicalStartAddress <= MAX_PD_WRITE_ADDRESS ) )
                       ||( ( nAlStatus != STATE_PREOP )&&( pSyncMan->PhysicalStartAddress == nEscAddrOutputData ) )
                        ) 
                    {
                        /* addresses match */
                        {
                            /* check, if watchdog trigger is enabled */
                            if (pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & WATCHDOG_TRIGGER)
                            {
                                bWdTrigger = TRUE;
                            }
                            else
                            {
                                bWdTrigger = FALSE;
                            }

                            if ( (pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & SM_INITMASK) == (ONE_BUFFER | SM_WRITESETTINGS) )
                                /* outputs are running in 1-Buffer-Mode, reset flag b3BufferMode */
                                b3BufferMode = FALSE;
                        }
                    }
                    else
                        /* output address is out of the allowed area or has changed in SAFEOP or OP */
                        result = SYNCMANCHADDRESS+1;
                }
                else
                    /* output settings do not match */
                    result = SYNCMANCHSETTINGS+1;
            }
            else
                /* output sizes don't match */
                result = SYNCMANCHSIZE+1;
        }
        else if ( pSyncMan->Length != 0 || nPdOutputSize != 0 )
            /* output size is not zero although the SM2 channel is not enabled */
            result = SYNCMANCHSIZE+1;

        if ( result != 0 )
        {
#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
            Diag_DumpInvalidSMSetting(PROCESS_DATA_OUT,(result-1),pSyncMan);
/*ECATCHANGE_END(V4.40) DIAG1*/
#elif EMERGENCY_SUPPORTED && (COE_SUPPORTED || SOE_SUPPORTED)
            /* state transition refused, send an Emergency with the error and the correct settings */
            SendSmFailedEmergency(PROCESS_DATA_OUT, result);
#endif
            result = ALSTATUSCODE_INVALIDSMOUTCFG;
        }
    }

    if ( result == 0 )
    {
        /* the Enable-Byte of the rest of the SM channels has to be read to acknowledge the SM-Change-Interrupt */
        for (i = maxChannel; i < nMaxSyncMan; i++)
        {
            pSyncMan = HW_GetSyncMan(i);
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    This function is called in case of the state transition from PREOP to SAFEOP.
 |brief  the areas of the Sync Managers will be checked for overlapping,
 \brief  the synchronization mode (Free Run, Synchron, Distributed Clocks) is selected,
 \brief  the requested cycle time will be checked, the watchdog is started 
 \brief  and the AL Event Mask register will be set

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 StartInputHandler(void)
{
    UINT16 result;
    TSYNCMAN ESCMEM * pSyncMan;
#if AL_EVENT_ENABLED
    UINT32     cycleTime;
#if DC_SUPPORTED
    UINT8        dcControl;
    UINT32     cycleTimeSync0 = 0;
    UINT32     cycleTimeSync1 = 0;
#endif // DC_SUPPORTED
#endif // AL_EVENT_ENABLED
    UINT16     wdiv;
    UINT16     wd;
    UINT16    nPdInputBuffer = 3;
    UINT16    nPdOutputBuffer = 3;
    UINT16     intMask = 0;

    bEcatFirstOutputsReceived = FALSE;

    /* get a pointer to the Sync Manager Channel 2 (Outputs) */
    pSyncMan = HW_GetSyncMan(PROCESS_DATA_OUT);
    /* store the address of the Sync Manager Channel 2 (Outputs) */
    nEscAddrOutputData = pSyncMan->PhysicalStartAddress;
    /* get the number of output buffer used for calculating the address areas */
    if ( pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & ONE_BUFFER )
        nPdOutputBuffer = 1;
    /* get a pointer to the Sync Manager Channel 3 (Inputs) */
    pSyncMan = HW_GetSyncMan(PROCESS_DATA_IN);
    /* store the address of the Sync Manager Channel 3 (Inputs) */
    nEscAddrInputData = pSyncMan->PhysicalStartAddress;
    /* get the number of input buffer used for calculating the address areas */
    if ( pSyncMan->Settings.Byte[ESC_OFFS_SMCTRL] & ONE_BUFFER )
        nPdInputBuffer = 1;

    /* it has be checked if the Sync Manager memory areas for Inputs and Outputs will not overlap 
       the Sync Manager memory areas for the Mailbox */
    if ( ((nEscAddrInputData + nPdInputSize * nPdInputBuffer) > u16EscAddrSendMbx && (nEscAddrInputData < (u16EscAddrSendMbx + u16SendMbxSize)))
        ||((nEscAddrInputData + nPdInputSize * nPdInputBuffer) > u16EscAddrReceiveMbx && (nEscAddrInputData < (u16EscAddrReceiveMbx + u16ReceiveMbxSize)))
        )
    {
#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
        Diag_DumpInvalidSMSetting(PROCESS_DATA_OUT,SYNCMANCHADDRESS,pSyncMan);
/*ECATCHANGE_END(V4.40) DIAG1*/
#elif EMERGENCY_SUPPORTED && (COE_SUPPORTED || SOE_SUPPORTED)
        /* Sync Manager Channel 3 memory area (Inputs) overlaps the Sync Manager memory areas for the Mailbox */
        SendSmFailedEmergency(PROCESS_DATA_IN, SYNCMANCHADDRESS+1);
#endif
        return ALSTATUSCODE_INVALIDSMINCFG;
    }

    if ( ((nEscAddrOutputData + nPdOutputSize * nPdOutputBuffer) > u16EscAddrSendMbx && (nEscAddrOutputData < (u16EscAddrSendMbx + u16SendMbxSize)))
        ||((nEscAddrOutputData + nPdOutputSize * nPdOutputBuffer) > u16EscAddrReceiveMbx && (nEscAddrOutputData < (u16EscAddrReceiveMbx + u16ReceiveMbxSize)))
        ||((nEscAddrOutputData + nPdOutputSize * nPdOutputBuffer) > nEscAddrInputData && (nEscAddrOutputData < (nEscAddrInputData + nPdInputSize)))
        )
    {
        /* Sync Manager Channel 2 memory area (Outputs) overlaps the Sync Manager memory areas for the Mailbox 
           or the Sync Manager Channel 3 memory area (Inputs) */
#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
        pSyncMan = HW_GetSyncMan(PROCESS_DATA_OUT);
        Diag_DumpInvalidSMSetting(PROCESS_DATA_OUT,SYNCMANCHADDRESS,pSyncMan);
/*ECATCHANGE_END(V4.40) DIAG1*/
#elif EMERGENCY_SUPPORTED && (COE_SUPPORTED || SOE_SUPPORTED)
        SendSmFailedEmergency(PROCESS_DATA_OUT, SYNCMANCHADDRESS+1);
#endif
        return ALSTATUSCODE_INVALIDSMOUTCFG;
    }

#if AL_EVENT_ENABLED
#if DC_SUPPORTED
/*ECATCHANGE_START(V4.40) HW0*/
    /* check the DC-Registers */
    HW_EscReadByte(dcControl, (ESC_ADDR_SYNCCONTROL+1));
/*ECATCHANGE_END(V4.40) HW0*/

    /* check if Distruibuted Clocks are enabled */
    if ( dcControl & (DC_SYNC0_ACTIVE | DC_SYNC1_ACTIVE) )
    {
        /* DC Mode is requested */
        /* Distributed Clocks are enabled, check the correct SYNC0/SYNC1-setting,
           DC_SYNC_ACTIVE is set per default to SYNC0 (in ecatslv.h)
           but this can be overwritten in ecat_def.h */
        if ( dcControl != (UINT8)(DC_CYCLIC_ACTIVE | DC_SYNC_ACTIVE) )
        {
            return ALSTATUSCODE_DCINVALIDSYNCCFG;
        }
        else
        {
            /* DC mask for the AL-Event-Mask-Register (0x204)
                DC_EVENT_MASK is set by default to PROCESS_OUTPUT_EVENT
               (optimized DC Cycle in the Synchronization document)
               but this can be overwritten in ecat_def.h */
            intMask = DC_EVENT_MASK;
        }

        /* slave is running in DC-mode */
        bDcSyncActive = TRUE;
        // Cycletime for Sync0
        HW_EscRead((UINT8 *) &cycleTimeSync0, ESC_ADDR_SYNC0_CYCLETIME, 4);

        // Cycletime for Sync1
        HW_EscRead((UINT8 *) &cycleTimeSync1, ESC_ADDR_SYNC1_CYCLETIME, 4);
    }
    else 
#endif    /* DC_SUPPORTED */
    {
#if DC_SUPPORTED
        bDcSyncActive = FALSE;
#endif
#if COE_SUPPORTED
        /* check entry 0x1C32:01, if free run or synchron synchronization mode is requested */
        if ( sSyncManOutPar.u16SyncType != SYNCTYPE_FREERUN )
        {
            /* ECAT Synchron Mode, the ESC interrupt is enabled */
            bEscIntEnabled = TRUE;
        }
        else
        {
            /* ECAT FreeRun Mode, sync manager has to run in 3-Buffer Mode */
            if ( !b3BufferMode )
                /* 1-Buffer-Mode, refuse the state transition */
                return ALSTATUSCODE_FREERUNNEEDS3BUFFERMODE;
        }
        /*the cycle time will be calculated in */
        cycleTime = 0;
#endif // COE_SUPPORTED
    }

    /* if ECAT Synchron Mode is active and the output size is zero, 
       the ESC interrupt will be generated by the PROCESS_INPUT_EVENT */
    if ( bEscIntEnabled && nPdOutputSize == 0 )
    {
        /* Sync Manager Channel 3 event has to activated in the AL-Event mask register */
        intMask |= PROCESS_INPUT_EVENT; 
    }

#else // AL_EVENT_ENABLED
    /* ECAT FreeRun Mode, sync manager has to run in 3-Buffer Mode */
    if ( !b3BufferMode )
        /* 1-Buffer-Mode, refuse the state transition */
        return ALSTATUSCODE_FREERUNNEEDS3BUFFERMODE;
#endif // AL_EVENT_ENABLED
#if COE_SUPPORTED && AL_EVENT_ENABLED
    /* check if the requested cycle time exceeds the minimum and maximum values of the cycle time 
       (MIN_PDCYCLE_TIME and MAX_PD_CYCLE_TIME are defined in ecat_def.h) */
#if DC_SUPPORTED
    if(bDcSyncActive)
    {
        /*bus is synchronised to Sync1 => check if Sync1 cacle time is valid*/
        if(cycleTimeSync1 != 0)
        {
            if (cycleTimeSync1 < MIN_PD_CYCLE_TIME || cycleTimeSync1 > MAX_PD_CYCLE_TIME) 
                return ALSTATUSCODE_DCSYNC1CYCLETIME;
            
            cycleTime = cycleTimeSync1;        //application is synchronised to Sycn1
        }
        else
        {
            if ( cycleTimeSync0 != 0 && (cycleTimeSync0 < MIN_PD_CYCLE_TIME || cycleTimeSync0 > MAX_PD_CYCLE_TIME) )
                return ALSTATUSCODE_DCSYNC0CYCLETIME;

            cycleTime = cycleTimeSync0;
        }
    }
#endif

    /* reset the error counter indicating synchronization problems */
    sCycleDiag.syncFailedCounter = 0;
#endif // AL_EVENT_ENABLED && COE_SUPPORTED
/*ECATCHANGE_START(V4.40) HW0*/
    /* initialize the watchdog, get watchdog divider (register 0x400) first */
    wdiv =30000;
           HW_EscWriteWord(wdiv,ESC_WATCHDOG_DIVIDER);

    HW_EscReadWord(wdiv, ESC_WATCHDOG_DIVIDER);
/*ECATCHANGE_END(V4.40) HW0*/
/*ECATCHANGE_START(V4.40) PDO3*/
    if (nPdOutputSize > 0 &&  wdiv != 0 )
/*ECATCHANGE_END(V4.40) PDO3*/
    {
/*ECATCHANGE_START(V4.40) HW0*/
        /* watchdog is activated, get watchdog value */
        HW_EscReadWord(wd, ESC_SM_WATCHDOG);
/*ECATCHANGE_END(V4.40) HW0*/
        if ( wd != 0 )
        {
            /* the ESC substracts 2 in register 0x400 so it has to be added here */
            UINT32 d = wdiv+2;

            d *= wd;
            /* store watchdog in ms in variable u16WdValue */
            /* watchdog value has to be rounded up */
            d += 24999;
            d /= 25000;
            EcatWdValue = (UINT16) d;
        }
        else
        {
            /* wd value has to be set to zero, if the wd is 0 */
            EcatWdValue = 0;
        }

        /* reset watchdog counter */
        EcatWdCounter = 0;
    }
    else
    {
        /* the watchdog is deactivated or slave has no output process data*/
        wd = 0;
        EcatWdValue = 0;
    }
    if(nPdInputSize>0||nPdOutputSize>0)      EcatWdValue=1000;

/*ECATCHANGE_START(V4.40) ESM4*/    
    if((EcatWdValue == 0 && bWdTrigger) || (EcatWdValue != 0 && !bWdTrigger))
/*ECATCHANGE_END(V4.40) ESM4*/
    {
        /* if the WD-Trigger in the Sync Manager Channel 2 Control-Byte is set (Bit 6 of Register 0x814)
            an error has to be returned */
 //       return ALSTATUSCODE_INVALIDWDCFG;
    }
    

#if AL_EVENT_ENABLED
    if ( bEscIntEnabled && nPdOutputSize != 0 )
    {
        /* ECAT synchron Mode is active, the Sync Manager Channel 2 event 
           has to activated in the AL-Event mask register */
        intMask |= PROCESS_OUTPUT_EVENT; 
    }
#endif // AL_EVENT_ENABLED
    /* update the input data once before switching to SAFEOP */
    if ( nPdInputSize > 0 )
        HW_EnableSyncManChannel(PROCESS_DATA_IN);
    result = APPL_StartInputHandler(&intMask);
    if ( result != 0 )
        return result;

    bEcatInputUpdateRunning = TRUE;
    if ( nPdOutputSize > 0 )
    {
        if ( !bLocalErrorFlag )
        /* if we don't have a local error,
            the SM2-channel has to be enabled (was disabled in StopInputHandler), because
           in the state SAFE-OP and OP the slave shall respond to the reading and writing
           of process data that the master don't get a working counter mismatch */
        HW_EnableSyncManChannel(PROCESS_DATA_OUT);
    }
#if AL_EVENT_ENABLED

    /* initialize the AL Event Mask register (0x204) */
    HW_SetALEventMask( intMask );

#if DC_SUPPORTED
/*ECATCHANGE_START(V4.40) TIMER1*/
    Sync0WdValue = 0;
    Sync0WdCounter = 0;
/*ECATCHANGE_END(V4.40) TIMER1*/

/*ECATCHANGE_START(V4.40) SYNC1*/
    sSyncManInPar.u16SyncError = 0;
    sSyncManOutPar.u16SyncError = 0;
/*ECATCHANGE_END(V4.40) SYNC1*/

    /* update the entries 0x1C32:01 and 0x1C33:01 */
    if ( bDcSyncActive )
    {
/*ECATCHANGE_START(V4.40) TIMER1*/
        /*calculate the Sync0 Watchdog counter value the minimum value is 1 ms 
            if the sync0 cycle is greater 500us the Sync0 Wd value is 2*Sycn0 cylce */
        if(cycleTimeSync0 == 0)
        {
            Sync0WdValue = 0;
        }
        else
        {
            UINT32 Sync0Cycle = cycleTimeSync0/100000;
            if(Sync0Cycle < 5)
            {
                /*Sync0 cycle less than 500us*/
                Sync0WdValue = 1;
            }
            else
            {
                Sync0WdValue = (Sync0Cycle*2)/10;
            }
        }
/*ECATCHANGE_END(V4.40) TIMER1*/

        if(cycleTimeSync1 != 0)
        {
            /*the aplicationis synchronised to Sync1*/
            sSyncManOutPar.u32Sync0CycleTime = cycleTimeSync0;
            sSyncManInPar.u32Sync0CycleTime = cycleTimeSync0;

            sSyncManOutPar.u32CycleTime = cycleTimeSync1;
            sSyncManInPar.u32CycleTime = cycleTimeSync1;
            
            sSyncManOutPar.u16SyncType = SYNCTYPE_DCSYNC1;
            sSyncManInPar.u16SyncType = SYNCTYPE_DCSYNC1;

        }
        else
        {
            sSyncManOutPar.u32CycleTime = cycleTimeSync0;
            sSyncManInPar.u32CycleTime = cycleTimeSync0;

            /*the bus is synchronised with Sync0*/
            sSyncManOutPar.u16SyncType = SYNCTYPE_DCSYNC0;
            sSyncManInPar.u16SyncType = SYNCTYPE_DCSYNC0;
        }
    }
    else
#endif // DC_SUPPORTED
    if ( bEscIntEnabled )
    {
        /* ECAT Synchron Mode */
        sSyncManOutPar.u16SyncType = SYNCTYPE_SYNCHRON;
        sSyncManInPar.u16SyncType = SYNCTYPE_SM2INT;
/*ECATCHANGE_START(V4.40) TIMER1*/
        /*Trigger bus cycle calculation*/
        sSyncManOutPar.u16GetCycleTime = 1;
/*ECATCHANGE_END(V4.40) TIMER1*/
    }
    else
    {
        /* ECAT FreeRun Mode */
        sSyncManOutPar.u16SyncType = SYNCTYPE_FREERUN;
        sSyncManInPar.u16SyncType = SYNCTYPE_FREERUN;
        /* enable interrupt from the timer */
        APPL_StartFreeRunTimer();
    }
#endif // AL_EVENT_ENABLED

#if CiA402_DEVICE
    /*Init CiA402 structure if the device is in SM Sync mode 
    the CiA402 structure will be Initialized after calculation of the Cycle time*/
    if(bDcSyncActive == TRUE)
    {
        UINT16 i;

        for(i = 0; i< LocalAxes.u16NumAxes;i++)
        {
            CiA402_SetCycleTime(&LocalAxes.Axes[i],(cycleTimeSync0 / 1000));
        }
    }
#if DIAGNOSIS_SUPPORTED
/*ECATCHANGE_START(V4.40) DIAG1*/
    else
    {
        /*CiA402 Motion Controller requires DC Synchronisation, Dump diag message is DC is not active*/
        Diag_CreateNewMessage(DIAG_CODE_APPL_SYNC,DIAG_MSG_TYPE_WARNING,0x20,0,NULL);
    }
/*ECATCHANGE_END(V4.40) DIAG1*/
#endif
#endif

    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    AL Status Code (see ecatslv.h ALSTATUSCODE_....)

 \brief    This function is called in case of the state transition from SAFEOP to OP.
 \brief  It will be checked if outputs had to be received before switching to OP
 \brief  and the state transition would be refused if outputs are missing

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 StartOutputHandler(void)
{
    UINT16 result = 0;

    if (nPdOutputSize > 0)
    {
        /* all standard checkings were done, an application specific reaction to the state transition
           from SAFEOP to OP can be done in APPL_StartOutputHandler */
        result = APPL_StartOutputHandler();
        if ( bLocalErrorFlag && (result == 0 || result == NOERROR_INWORK) )
        {
            /* we enable the SM2, because the local error is gone */
            HW_EnableSyncManChannel(PROCESS_DATA_OUT);
            bLocalErrorFlag = FALSE;
        }
        if (result != 0)
        {
            if ( result != NOERROR_INWORK )
                bLocalErrorFlag = TRUE;

            return result;
        }
    }

    /* Slave is OPERATIONAL */
    bEcatOutputUpdateRunning = TRUE;
    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    This function is called in case of the state transition from OP to SAFEOP
 \brief  the outputs can be set to an application specific safe state,
 \brief  the state transition can be delayed by returning NOERROR_INWORK

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 StopOutputHandler(void)
{
    UINT16 result = 0;

    /* reset the flags that outputs were received and that the slave is in OP */
    bEcatFirstOutputsReceived = FALSE;
     bEcatOutputUpdateRunning = FALSE;

    /* the outputs can be set to an application specific safe state at this place */
    if ( nPdOutputSize > 0 )
        result = APPL_StopOutputHandler();

    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return     0, NOERROR_INWORK

 \brief    This function is called in case of the state transition from SAFEOP to PREOP

*////////////////////////////////////////////////////////////////////////////////////////

UINT16 StopInputHandler(void)
{
    /* changed from UINT8 to UINT16 */
    UINT16 result = 0;
/*ECATCHANGE_START(V4.40) PDO3*/
    if(nPdOutputSize > 0)
    {
        /* disable the Sync Manager Channel 2 (outputs) */
        HW_DisableSyncManChannel(PROCESS_DATA_OUT);
    }
    else
    {
        /*disbale Sync Manager 3 (inputs) if no outputs available*/
        HW_DisableSyncManChannel(PROCESS_DATA_IN);
    }
/*ECATCHANGE_END(V4.40) PDO3*/

    /* reset the events in the AL Event mask register (0x204) */
#if AL_EVENT_ENABLED
    HW_ResetALEventMask( ~(SYNC0_EVENT | SYNC1_EVENT | PROCESS_INPUT_EVENT | PROCESS_OUTPUT_EVENT) );
#endif // AL_EVENT_ENABLED
    /* reset the flags */
    bEcatFirstOutputsReceived = FALSE;
#if AL_EVENT_ENABLED
    bEscIntEnabled = FALSE;
#endif // AL_EVENT_ENABLED
#if DC_SUPPORTED
    bDcSyncActive = FALSE;
#endif
    bWdTrigger = FALSE;
     bEcatInputUpdateRunning = FALSE;
    /* disable the Sync Manager Channel 3 (inputs) */
    HW_DisableSyncManChannel(PROCESS_DATA_IN);
    /* the application can react to the state transition in the function APPL_StopInputHandler */
    result = APPL_StopInputHandler();

    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param alStatus        New AL Status (written to register 0x130)
 \param alStatusCode    New AL Status Code (written to register 0x134)

  \brief  The function changes the state of the EtherCAT ASIC to the requested.
*////////////////////////////////////////////////////////////////////////////////////////
void SetALStatus(UINT8 alStatus, UINT16 alStatusCode)
{
    UINT16 state = 0x0;
    if (alStatusCode != 0xFFFF)
    {
        state = alStatusCode;
        state = SWAPWORD(state);

        HW_EscWriteWord(state,ESC_ADDR_ALSTATUSCODE);
    }

    state = alStatus;
    state = SWAPWORD(state);
    HW_EscWriteWord(state,ESC_ADDR_ALSTATUS);

#if LEDS_SUPPORTED
/*ECATCHANGE_START(V4.40) LED1*/    
    /*The Run LED state is set in Set LED Indication, only the Error LED blink code is set here*/

    /*set Error blink code*/
    if(alStatusCode == 0x00)
    {
        u8EcatErrorLed = LED_OFF;
    }
    else if((alStatusCode == ALSTATUSCODE_NOSYNCERROR) ||
        (alStatusCode == ALSTATUSCODE_DCPLLSYNCERROR))
    {
        u8EcatErrorLed = LED_SINGLEFLASH;
    }
    else if((alStatusCode == ALSTATUSCODE_SMWATCHDOG))
    {
        u8EcatErrorLed = LED_SINGLEFLASH;
    }
    else
    {
        u8EcatErrorLed = LED_BLINKING;
    }
/*ECATCHANGE_END(V4.40) LED1*/    
#endif
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    alControl        requested new state
 \param alStatusCode    requested status code

 \brief    This function handles the EtherCAT State Machine. It is called 
             - in case of an AL Control event (Bit 0 of AL-Event (Reg 0x220), 
               when the Master has written the AL Control Register (from ECAT_Main),
              alControl contains the content of the AL Control (Reg 0x120)
            - in case of a SM-Change event (Bit 4 of AL-Event (Reg 0x220)), 
              when an Activate SYNCM y register is written by the master (from ECAT_Main),
              alControl contains the actual state (Bit 0-3 of AL Status (Reg 0x130))
            - in case of a locally expired watchdog (from ECAT_Main),
              alControl contains the requested new state (SAFE_OP)
            - in case of an application specific event to change the EtherCAT state (from application),
              alControl contains the requested new state (INIT, PRE_OP or SAFE_OP)

*////////////////////////////////////////////////////////////////////////////////////////

void AL_ControlInd(UINT8 alControl, UINT16 alStatusCode)
{
    UINT16        result = 0;
    UINT8            bErrAck = 0;
    UINT8         stateTrans;
    ET1100DriverError_e eStatus = E_ETHERCAT_ERROR_BUTT;

    /* reset the Error Flag in case of acknowledge by the Master */
    if ( alControl & STATE_CHANGE )
    {
        bErrAck = 1;
        nAlStatus &= ~STATE_CHANGE;
/* ECATCHANGE_START(V4.42) ESM1*/
        bLocalErrorFlag = FALSE; 
/* ECATCHANGE_END(V4.42) ESM1*/

/* ECATCHANGE_START(V4.40) ESM5*/
        /*enable SM2 is moved to state transition block. First check SM Settings.*/
/* ECATCHANGE_END(V4.40) ESM5*/
    }
    else if ( (nAlStatus & STATE_CHANGE)
    // HBu 17.04.08: the error has to be acknowledged before when sending the same (or a higher) state
    //               (the error was acknowledged with the same state before independent of the acknowledge flag)
           && alControl != STATE_INIT )
        /* the error flag (Bit 4) is set in the AL-Status and the ErrAck bit (Bit 4)
           is not set in the AL-Control, so the state cannot be set to a higher state
           and the new state request will be ignored */
        return;
    else
    {
        nAlStatus &= STATE_MASK;
    }

    /* generate a variable for the state transition 
      (Bit 0-3: new state (AL Control), Bit 4-7: old state (AL Status) */
    alControl &= STATE_MASK;
    stateTrans = nAlStatus;
    stateTrans <<= 4;
    stateTrans += alControl;
	if (alControl == 0x04)
	{
		uint8_t aa = 0;
		aa++;
	
	}


    /* check the SYNCM settings depending on the state transition */
    switch ( stateTrans )
    {
    case INIT_2_PREOP:
        
        memset(gtaSlaveModuleName, 0, sizeof(ModuleName_t)*MAX_SLAVE_STATION_COUNT);
    case OP_2_PREOP:
    case SAFEOP_2_PREOP:
    case PREOP_2_PREOP:
        /* in PREOP only the SYNCM settings for SYNCM0 and SYNCM1 (mailbox) 
           are checked, if result is unequal 0, the slave will stay in or
           switch to INIT and set the ErrorInd Bit (bit 4) of the AL-Status */
        result = CheckSmSettings(MAILBOX_READ+1);
        break;
    case PREOP_2_SAFEOP:
        /* before checking the SYNCM settings for SYNCM2 and SYNCM3 (process data)
           the expected length of input data (nPdInputSize) and output data (nPdOutputSize)
            could be adapted (changed by PDO-Assign and/or PDO-Mapping) 
            if result is unequal 0, the slave will stay in PREOP and set
            the ErrorInd Bit (bit 4) of the AL-Status */
        result = APPL_GenerateMapping();
        
        if (GWLedState == E_GW_LED_STATUS_BOTTOM_BUS_ERR)
        {
            result =1;
            SetALStatus(STATE_PREOP, 0x00);
            return;
        }

        eStatus = CheckConfigurationModuleIdent();
        if (E_ETHERCAT_ERROR_NONE != eStatus)
        {
            result = 1;
            
            GWLedState = E_GW_LED_STATUS_COMPARE_SLAVER_ERR;
        }
        else
        {
        if (E_GW_LED_STATUS_COMPARE_SLAVER_ERR == GWLedState)
            {
            GWLedState = E_GW_LED_STATUS_OK;
            }
        }
        
#if ETHERCAT_CHECK_OFF
        result = 0;
#endif
        if (result != 0)
            break;
    case SAFEOP_2_OP:
        if (GWLedState == E_GW_LED_STATUS_BOTTOM_BUS_ERR)
        {
            result =1;
            SetALStatus(STATE_SAFEOP, 0x03);
            return;
        }
    case OP_2_SAFEOP:
    case SAFEOP_2_SAFEOP:
    case OP_2_OP:
        /* in SAFEOP or OP the SYNCM settings for all SYNCM are checked 
           if result is unequal 0, the slave will stay in or
           switch to PREOP and set the ErrorInd Bit (bit 4) of the AL-Status */
        result = CheckSmSettings(nMaxSyncMan);
#if ETHERCAT_CHECK_OFF
        result = 0;
#endif
#if CiA402_DEVICE
/* ECATCHANGE_START(V4.40) COE 6*/
        if(result != 0 && (stateTrans == PREOP_2_SAFEOP))
        {
            /* remove axis objects for obejct dictionary*/
            UINT8 Axiscnt = 0;
            for(Axiscnt =0; Axiscnt < LocalAxes.u16NumAxes; Axiscnt ++)
            {
                CiA402_DeallocateAxis(Axiscnt);
            }
        }
/* ECATCHANGE_END(V4.40) COE 6*/
#endif
        break;
    }
    
    if ( result == 0 )
    {    
        /* execute the corresponding local management service(s) depending on the state transition */
        nEcatStateTrans = 0;
        switch ( stateTrans )
        {
        case INIT_2_BOOT    :
#if BOOTSTRAPMODE_SUPPORTED
            /* if the application has to execute code when going to BOOT this shall be done at this place */
            bBootMode = TRUE;
            if ( CheckSmSettings(MAILBOX_READ+1) != 0 )
            {
                bBootMode = FALSE;
                result = ALSTATUSCODE_INVALIDMBXCFGINBOOT;
                break;
            }
#if AL_EVENT_ENABLED
            /* disable all evnts in BOOT state */
            HW_ResetALEventMask(0);
#endif
/* ECATCHANGE_START(V4.40) BOOT1*/
            /* MBX_StartMailboxHandler (in mailbox.c) checks if the areas of the mailbox
               sync managers SYNCM0 and SYNCM1 overlap each other
              if result is unequal 0, the slave will stay in INIT 
              and sets the ErrorInd Bit (bit 4) of the AL-Status */
            result = MBX_StartMailboxHandler(); 
            if (result == 0)
            {
                /* additionally there could be an application specific check (in ecatappl.c)
                   if the state transition from INIT to PREOP should be done 
                 if result is unequal 0, the slave will stay in INIT 
                 and sets the ErrorInd Bit (bit 4) of the AL-Status */
                result = APPL_StartMailboxHandler();
                if ( result != 0 )
                    MBX_StopMailboxHandler();
            }
/* ECATCHANGE_END(V4.40) BOOT1*/

            //BL_Start( STATE_BOOT );
#else
            result = ALSTATUSCODE_BOOTNOTSUPP;
#endif
            break;

        case BOOT_2_INIT    :
#if BOOTSTRAPMODE_SUPPORTED
            if(bBootMode)
            {
                bBootMode = FALSE;
                CheckSmSettings(MAILBOX_READ+1);
#if AL_EVENT_ENABLED            
                /* disable all evnts in BOOT state */
                HW_ResetALEventMask(0);
#endif
                /* ECATCHANGE_START(V4.40)  BOOT1*/
                MBX_StopMailboxHandler();
                result = APPL_StopMailboxHandler();
                /* ECATCHANGE_END(V4.40) BOOT1*/
            }
#else
            result = ALSTATUSCODE_BOOTNOTSUPP;
#endif
            break;
        case INIT_2_PREOP :

#if !STATIC_OBJECT_DIC
/* ECATCHANGE_START(V4.40) COE 6*/
            result = COE_ObjDictionaryInit();
            if(result != 0)
            {
                /*clear already linked objects*/
                COE_ClearObjDictionary();
            }
            else
/* ECATCHANGE_START(V4.40) COE 6*/
#endif
            {
            /* MBX_StartMailboxHandler (in mailbox.c) checks if the areas of the mailbox
               sync managers SYNCM0 and SYNCM1 overlap each other
              if result is unequal 0, the slave will stay in INIT 
              and sets the ErrorInd Bit (bit 4) of the AL-Status */
            result = MBX_StartMailboxHandler(); 
            if (result == 0)
            {
                /* additionally there could be an application specific check (in ecatappl.c)
                   if the state transition from INIT to PREOP should be done 
                 if result is unequal 0, the slave will stay in INIT 
                 and sets the ErrorInd Bit (bit 4) of the AL-Status */
                result = APPL_StartMailboxHandler();
                if ( result != 0 )
                    MBX_StopMailboxHandler();
            }
            }
            break;

        case PREOP_2_SAFEOP:
            /* start the input handler (function is defined above) */
            result = StartInputHandler();
#if ETHERCAT_CHECK_OFF
            result = 0;
#endif
            if ( result != 0 )
                StopInputHandler();
            break;    
    
        case SAFEOP_2_OP:
            /* start the output handler (function is defined above) */
            result = StartOutputHandler();
            if ( result != 0 )
                StopOutputHandler();

            break;

        case OP_2_SAFEOP:
            /* stop the output handler (function is defined above) */
            result = StopOutputHandler();
            break;

        case OP_2_PREOP:
            /* stop the output handler (function is defined above) */
            result = StopOutputHandler();
            if (result != 0)
                break;
            stateTrans = SAFEOP_2_PREOP;

        case SAFEOP_2_PREOP:
            /* stop the input handler (function is defined above) */
            result = StopInputHandler();
            break;

        case OP_2_INIT:
            /* stop the output handler (function is defined above) */
            result = StopOutputHandler();
            if (result != 0)
                break;
            stateTrans = SAFEOP_2_INIT;

        case SAFEOP_2_INIT:
            /* stop the input handler (function is defined above) */
            result = StopInputHandler();
            if (result != 0)
                break;
            stateTrans = PREOP_2_INIT;

        case PREOP_2_INIT:
            MBX_StopMailboxHandler();
            result = APPL_StopMailboxHandler();

#if !STATIC_OBJECT_DIC
            COE_ClearObjDictionary();
#endif

            break;

        case INIT_2_INIT:
        case PREOP_2_PREOP:
        case SAFEOP_2_SAFEOP:
        case OP_2_OP:
            if ( bErrAck )
            {
/* ECATCHANGE_START(V4.40) ESM5*/
                if ( nAlStatus & (STATE_SAFEOP | STATE_OP))
                {
                    bLocalErrorFlag  = FALSE;
                    /* we have to enable the SM2 again, because error was acknowledged by master*/
                    HW_EnableSyncManChannel(PROCESS_DATA_OUT);
                }
/* ECATCHANGE_END(V4.40) ESM5*/
                APPL_AckErrorInd(stateTrans);
            }
            result = NOERROR_NOSTATECHANGE;
            break;

        case INIT_2_SAFEOP:
        case INIT_2_OP:
        case PREOP_2_OP:
        case PREOP_2_BOOT:
        case SAFEOP_2_BOOT:
        case OP_2_BOOT:
            result = ALSTATUSCODE_INVALIDALCONTROL;
            break;

        default:
            result = ALSTATUSCODE_UNKNOWNALCONTROL; 
            break;    
        }
    }
    else
    {
        /* the checking of the sync manager settings was not successful
            switch back the state to PREOP or INIT */
        switch (nAlStatus)
        {
        case STATE_OP:
            /* stop the output handler (function is defined above) */
            StopOutputHandler();
        case STATE_SAFEOP:
            /* stop the input handler (function is defined above) */
            StopInputHandler();

        case STATE_PREOP:
           if ( result == ALSTATUSCODE_INVALIDMBXCFGINPREOP )
            {
                /* the mailbox sync manager settings were wrong, switch back to INIT */
                MBX_StopMailboxHandler();
                APPL_StopMailboxHandler();
                nAlStatus = STATE_INIT;
            }
            else        
                nAlStatus = STATE_PREOP;
        }
    }
        if( result != 0)
        {
          result = result+1;
          result = result-1;
        }
    if ( result == NOERROR_INWORK )
    {
        /* state transition is still in work 
            ECAT_StateChange must be called from the application */
        bEcatWaitForAlControlRes = TRUE;
        /* state transition has to be stored */
        nEcatStateTrans = stateTrans;
    }
    else
    /* The AL Status Code register shall not be modified if the function is called
       in case of SM change event or an AL-Control event with the same state */
    if ( alControl != (nAlStatus & STATE_MASK) )
    {
        if ( (result != 0 || alStatusCode != 0) && ((alControl | nAlStatus) & STATE_OP) ) 
        {
            /* the local application requested to leave the state OP so we have to disable the SM2
               and make the state change from OP to SAFEOP by calling StopOutputHandler */

/* ECATCHANGE_START(V4.40) ESM1*/
            //only execute StopOutputHandler() if Output update is still running
            if(bEcatOutputUpdateRunning)
            {
/* ECATCHANGE_END(V4.40) ESM1*/
                StopOutputHandler(); 
            }

/*ECATCHANGE_START(V4.40) PDO3*/
            if(nPdOutputSize > 0)
            {
                /* disable the Sync Manager Channel 2 (outputs) */
                HW_DisableSyncManChannel(PROCESS_DATA_OUT);
            }
            else
            {
                /*disbale Sync Manager 3 (inputs) if no outputs available*/
                HW_DisableSyncManChannel(PROCESS_DATA_IN);
            }
/*ECATCHANGE_END(V4.40) PDO3*/

        }
        if ( result != 0 )
        {
            if ( nAlStatus == STATE_OP )
                nAlStatus = STATE_SAFEOP;
            /* save the failed status to be able to decide, if the AL Status Code shall be
               reset in case of a coming successful state transition */
            nAlStatus |= STATE_CHANGE;
        }
        else
        {
            /* state transition was succesful */
            if ( alStatusCode != 0 )
            {
                /* state change request from the user */
                result = alStatusCode;
                alControl |= STATE_CHANGE;
            }
            /* acknowledge the new state */
            nAlStatus = alControl;
        }
        
        /* write the AL Status register */
        SetALStatus(nAlStatus, result);
    }
    else
    {
        /* AL-Status has to be updated and AL-Status-Code has to be reset 
           if the the error bit was acknowledged */
        SetALStatus(nAlStatus, 0);
    }
#if CiA402_DEVICE
    if((stateTrans & 0x80) && !(stateTrans & STATE_OP))    //statetransition from OP to "not OP"
    {
        UINT16 i;
        for(i = 0; i< LocalAxes.u16NumAxes;i++)
        {
            CiA402_LocalError(&LocalAxes.Axes[i],ERROR_COMMUNICATION);
        }

    }
#endif

}

/*ECATCHANGE_START(V4.40) ESM2*/    
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function finish a pending state transiton according to the local state (error) flags.
    
 
*////////////////////////////////////////////////////////////////////////////////////////
void AL_ControlRes(void)
{
    if(nEcatStateTrans == SAFEOP_2_OP)
    {
#if DC_SUPPORTED
        if(bDcSyncActive)
        {
            if(i16WaitForPllRunningTimeout > 0 && i16WaitForPllRunningTimeout < i16WaitForPllRunningCnt)
            {
                /*Pll sequence valid for 200ms (set in APPL_StartOutputHandler() )
                acknowledge state transition to OP */

                i16WaitForPllRunningTimeout = 0;
                i16WaitForPllRunningCnt = 0;
                ECAT_StateChange(STATE_OP,0);    

            }
            else if (u16SafeOpToOpCounter > SAFEOP2OPTIMEOUT)
            {
                /*SafeOP to OP timeout expired check which AL status code need to be written*/
                
                if(!bDcRunning)
                {
                    /*no Sync0 signal received*/
                    ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_NOSYNCERROR);
                }
                else if(!bEcatFirstOutputsReceived)
                {
                    /*no process data received*/
                    ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_SMWATCHDOG);
                }
                else
                {
                    /*Pll is not valid*/
                    ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_DCPLLSYNCERROR);
                }

                u8EcatErrorLed = LED_SINGLEFLASH;
            }
        }
        else
#endif
        {
#if !OP_PD_REQUIRED
/*ECATCHANGE_START(V4.40) ESM4*/    
            ECAT_StateChange(STATE_OP,0);        
/*ECATCHANGE_END(V4.40) ESM4*/    
#else
/*ECATCHANGE_START(V4.40) PDO3*/            
            if(nPdOutputSize == 0 || bEcatFirstOutputsReceived)
/*ECATCHANGE_END(V4.40) PDO3*/
            {
                 ECAT_StateChange(STATE_OP,0);            
            }
            else if(u16SafeOpToOpCounter > SAFEOP2OPTIMEOUT)
            {
                ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_SMWATCHDOG);
            }
#endif
        }
    }//    if(nEcatStateTrans == SAFEOP_2_OP)
}
/*ECATCHANGE_END(V4.40) ESM2*/    

#if !ESC_SM_WD_SUPPORTED    
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function checks the watchdog and shall be called every 1ms
 \brief  The checking is changed from the checking of register 0x440 to a timer controlled 
 \brief  checking because the ESC will reset the Watchdog even if only parts of the
 \brief  Sync Manager area are written.
 \brief  If the watchdog expires in SAFEOP only the flag indicating will be reset.
 \brief  If the watchdog expires in OP the reaction depends on the watchdog mode:
 \brief    if the WD-Trigger of the SM2/3 is 1 (bit 6 of Control-Byte), the state will 
 \brief  always be changed to SAFEOP
 \brief  if the WD-Trigger of the SM2/3 is 0 (bit 6 of Control-Byte), the state will
 \brief  only be changed if new outputs were received (SM2-event)    or inputs
 \brief  were read (SM3-event, if the output size is 0) once after switching to OP
 \brief If Destributed clocks are activated check the SM event - SYNC0 sequence from SAFEOP to OP
 
*////////////////////////////////////////////////////////////////////////////////////////

void ECAT_CheckWatchdog(void)
{
    if ( EcatWdValue != 0 )
    {
        // Watchdog is active
        EcatWdCounter++;
        if ( EcatWdCounter >= EcatWdValue ) //EcatWdValue
        {
            // Watchdog is expired
            EcatWdCounter = 0;
            if (bEcatOutputUpdateRunning 
#if !OP_PD_REQUIRED    
/*ECATCHANGE_START(V4.40) WD1*/                
                && bEcatFirstOutputsReceived
/*ECATCHANGE_END(V4.40) WD1*/                
#endif
                )
            {
                /* watchdog expired in OP */
                ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_SMWATCHDOG);
            }
            else
            {
                /* watchdog expired in SAFE-OP */
                bEcatFirstOutputsReceived = FALSE;
            }
        }
    }
}
#endif

#if DC_SUPPORTED
/*ECATCHANGE_START(V4.40) TIMER1*/
/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function checks the current Sync state and set the local flags
 The analyse of the local flags is handled in "CheckIfLocalError"
 
*////////////////////////////////////////////////////////////////////////////////////////
void DC_CheckWatchdog(void)
{
    if(bDcSyncActive)
    {
        /*Check the Sync0 cycle if Sync0 Wd is enabled*/
        if(Sync0WdValue > 0)
        {
            Sync0WdCounter ++;
            if(Sync0WdCounter > Sync0WdValue)
            {
                /*Sync0 watchdog expired*/
                bDcRunning = FALSE;
            }
        }

        if(bDcRunning)
        {
            if(sSyncManOutPar.u32SmEventMissedCounter < sErrorSettings.u32SyncErrorCounterLimit)
            {
                bPllRunning = TRUE;
            
                /*Wait for PLL is active increment the Pll valid counter*/
                if(i16WaitForPllRunningTimeout > 0)
                {
                    i16WaitForPllRunningCnt++;
                }
            }
            else
            {
                bPllRunning = FALSE;
                sSyncManOutPar.u16SyncError = 1;

                /*Wait for PLL is active reset the Pll valid counter*/
                if(i16WaitForPllRunningTimeout > 0)
                {
                    i16WaitForPllRunningCnt = 0;
                }
            }
        }
        else
        {
            bPllRunning = FALSE;
        }
    }
}
/*ECATCHANGE_END(V4.40) TIMER1*/
#endif //#if DC_SUPPORTED

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    Check local state variables if an error has occured and set the required AL status / AL status code

*////////////////////////////////////////////////////////////////////////////////////////
/*ECATCHANGE_START(V4.40) ECAT2*/
void CheckIfLocalError(void)
{
#if DC_SUPPORTED
if(bDcSyncActive)
{
    if(bEcatOutputUpdateRunning == TRUE)
    {
        if(!bPllRunning)
        {
            ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_DCPLLSYNCERROR);
        }
        else if(!bDcRunning)
        {
            ECAT_StateChange(STATE_SAFEOP, ALSTATUSCODE_FATALSYNCERROR);
        }
    }
}
#endif

}
/*ECATCHANGE_END(V4.40) ECAT2*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    alStatus: requested state
 \param    alStatusCode: value for the AL-Status register

 \brief    This function changes the state of the EtherCAT slave if the requested state
             is lower than the actual state, otherwise the error condition will be reset.
*////////////////////////////////////////////////////////////////////////////////////////

void ECAT_StateChange(UINT8 alStatus, UINT16 alStatusCode)
{
    if ( bEcatWaitForAlControlRes )
    {
        /* we are waiting for AL Control Response because one of the functions
           APPL_StartMailboxHandler, APPL_StopMailboxHandler, 
            APPL_StartInputHandler, APPL_StopInputHandler,
            APPL_StartOutputHandler, APPL_StopOutputHandler
            returned NOERROR_INWORK */
        alStatus &= STATE_MASK;
        if ( alStatus != STATE_OP && alStatusCode != 0 )
        {
            /* the state change was refused */
            alStatus |= STATE_CHANGE;
            bLocalErrorFlag = TRUE;
            if ( (nAlStatus & STATE_MASK) == STATE_SAFEOP && !bLocalErrorFlag )
            {

/*ECATCHANGE_START(V4.40) PDO3*/
                if(nPdOutputSize > 0)
                {
                    /* we have to disable the SM2, if we are in SAFE-OP */
                    HW_DisableSyncManChannel(PROCESS_DATA_OUT);
                }
                else
                {
                    /*disbale Sync Manager 3 (inputs) if no outputs available*/
                    HW_DisableSyncManChannel(PROCESS_DATA_IN);
                }
/*ECATCHANGE_END(V4.40) PDO3*/
            }
        }

        /* reset the local flag */
        bEcatWaitForAlControlRes = FALSE;
        
        /* check if state transition is finished */
        if ( nEcatStateTrans == SAFEOP_2_INIT || nEcatStateTrans == OP_2_INIT || nEcatStateTrans == OP_2_PREOP )
        {
            /* state transitions are still missed */
            AL_ControlInd((UINT8) (nEcatStateTrans & STATE_MASK), 0);
        }
        else
        {
            /* Update the AL-Status and AL-StatusCode register */
            SetALStatus(alStatus, alStatusCode);

/*ECATCHANGE_START(V4.40) ESM2*/    
            /*safe the new state*/
            nAlStatus = alStatus;

            /*state transition to OP is finished set local flag*/
            if(alStatus == STATE_OP)
            {
                /* Slave is OPERATIONAL */
                bEcatOutputUpdateRunning = TRUE;
            }
/*ECATCHANGE_END(V4.40) ESM2*/    
        }
    }
    else if ( alStatusCode != 0 )
    {
        /* Local error has happened, we change the state if necessary */
        bLocalErrorFlag = TRUE;
           if ( (alStatus & STATE_MASK) < (nAlStatus & STATE_MASK) ) 
        {
            AL_ControlInd(alStatus, alStatusCode);
        }
    }
    else if ( bLocalErrorFlag )
    {
        /* a local error is gone */
        if ( (nAlStatus & STATE_MASK) == (STATE_SAFEOP | STATE_OP) )
        {
            /* we have to enable the SM2, because it was disabled when switching back to SAFE-OP */
            HW_EnableSyncManChannel(PROCESS_DATA_OUT);
        }
        bLocalErrorFlag = FALSE;
    }

}

/////////////////////////////////////////////////////////////////////////////////////////
/**

 \brief    This function intializes the EtherCAT Slave Interface.
*////////////////////////////////////////////////////////////////////////////////////////

void ECAT_Init(void)
{
/*ECATCHANGE_START(V4.40) HW0*/
    /*Get Maximum Number of SyncManagers*/
    HW_EscReadByte(nMaxSyncMan, ESC_ADDR_SYNCMANCHANNELS);
/*ECATCHANGE_END(V4.40) HW0*/

    /* initialize the mailbox handler */
    MBX_Init();    

    /* initialize variables */
/*ECATCHANGE_START(V4.40)*/
    bEcatWaitForAlControlRes = FALSE;
/*ECATCHANGE_END(V4.40)*/
    bEcatFirstOutputsReceived = FALSE;
     bEcatOutputUpdateRunning = FALSE;
     bEcatInputUpdateRunning = FALSE;
    bWdTrigger = FALSE;
    EcatWdValue = 0;        
    EcatWdCounter = 0;

    /* initialize the AL Status register */
    nAlStatus    = STATE_INIT;
    SetALStatus(nAlStatus, 0);
    nEcatStateTrans = 0;
    u8EcatErrorLed = LED_OFF;

#if AL_EVENT_ENABLED
    bEscIntEnabled = FALSE;
#endif // AL_EVENT_ENABLED

#if COE_SUPPORTED
    /* initialize the COE part */
    COE_Init();
#endif

}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief        This function has to be called cyclically.
*////////////////////////////////////////////////////////////////////////////////////////

void ECAT_Main()
{
    UINT16 ALEventReg;
    UALCONTROL    EscAlControl;
#if BYTE_NOT_SUPPORTED
        UINT16 TempSMReg = 0;
#endif
    /*ECATCHANGE_START(V4.40) MBX4*/
    UINT8 sm1Activate = 0;
/*ECATCHANGE_END(V4.40) MBX4*/

    /* check if services are stored in the mailbox */
    MBX_Main();

/*ECATCHANGE_START(V4.40) ECAT1*/

/*ECATCHANGE_START(V4.40) MBX4*/
    if ( bMbxRunning )
    {
        /* Slave is at least in PREOP, Mailbox is running */


        /* get the Activate-Byte of SM 1 (Register 0x80E) to check if a mailbox repeat request was received */
#if BYTE_NOT_SUPPORTED
        HW_EscReadWord(TempSMReg,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_ECATENABLE));
        sm1Activate = (UINT8)((SWAPWORD(TempSMReg)) & 0xFF);
#else
        HW_EscReadByte(sm1Activate,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_ECATENABLE));
#endif
    }
/*ECATCHANGE_END(V4.40) MBX4*/

    EscAlControl.Word[0] = 0x0000;

    /* Read AL Event-Register from ESC */
    ALEventReg = HW_GetALEventRegister();
    ALEventReg = SWAPWORD(ALEventReg);
    
    HW_EscReadByte( EscAlControl.Byte[0], ESC_ADDR_ALCONTROL);
    if ( (ALEventReg & AL_CONTROL_EVENT)||(EscAlControl.Byte[0]!= nAlStatus))//?D???¡Â??¨º?¡¤?D¡ä¨¢?AL??????¡ä??¡Â
    {
        /* AL Control event is set, get the AL Control register sent by the Master to acknowledge the event 
          (that the corresponding bit in the AL Event register will be reset) */
/*ECATCHANGE_START(V4.40) HW0*/
        HW_EscReadByte( EscAlControl.Byte[0], ESC_ADDR_ALCONTROL);
/*ECATCHANGE_END(V4.40) HW0*/
        /* reset AL Control event and the SM Change event (because the Sync Manager settings will be checked 
           in AL_ControlInd, too) in the global variable EscALEvent */
        ALEventReg &= ~((AL_CONTROL_EVENT) | (SM_CHANGE_EVENT));
        AL_ControlInd(EscAlControl.Byte[0], 0); /* in AL_ControlInd the state transition will be checked and done */
        /* SM-Change-Event was handled too */

    }

    if ( (ALEventReg & SM_CHANGE_EVENT) && !bEcatWaitForAlControlRes && (nAlStatus & STATE_CHANGE) == 0 && (nAlStatus & ~STATE_CHANGE) != STATE_INIT )
    {
        /* the SM Change event is set (Bit 4 of Register 0x220), when the Byte 6 (Enable, Lo-Byte of Register 0x806, 0x80E, 0x816,...) 
           of a Sync Manager channel was written */
        /* HBu 12.12.06: the SM Change event in the global variable EscALEvent has to be reset before calling AL_ControlInd
           because EscALEvent will be updated in the ESC interrupt routine (which could be called in this example 
           depending on the synchronization mode when the SYNC0/SYNC1-, SM2- or SM3-event is set) that it could happen
           that the SM Change event will be set again while the last one is still processed in AL_ControlInd */
        ALEventReg &= ~(SM_CHANGE_EVENT);
   
        /* AL_ControlInd is called with the actual state, so that the correct SM settings will be checked */
        AL_ControlInd(nAlStatus & STATE_MASK, 0);
    }

/*ECATCHANGE_START(V4.40) ESM2*/    
    if(bEcatWaitForAlControlRes)
    {
        AL_ControlRes();
    }
/*ECATCHANGE_END(V4.40) ESM2*/
    /*The order of mailbox event processing was changed to prevent racecondition errors.
        The SM1 activate Byte (Register 0x80E) was read before reading AL Event register.
        1. Handle Mailbox Read event
        2. Handle repeat toggle request
        3. Handle Mailbox write event
    */
    if ( bMbxRunning )
    {
        /*SnycManger change event (0x220:4) could be acknwoledged by reading the SM1 control register without notification to the local application
        => check if the SyncManger 1 is still enabled*/
        if(!(sm1Activate & SM_ECATENABLE))
            AL_ControlInd(nAlStatus & STATE_MASK, 0);

/*ECATCHANGE_START(V4.40) MBX4*/
        if ( ALEventReg & (MAILBOX_READ_EVENT) )
        {
            /* SM 1 (Mailbox Read) event is set, when the mailbox was read from the master,
               to acknowledge the event the first byte of the mailbox has to be written,
               by writing the first byte the mailbox is locked, too */
#if BYTE_NOT_SUPPORTED
            UINT16 dummy = 0;
            HW_EscWriteWord(dummy,u16EscAddrSendMbx);
#else
            UINT8 dummy = 0;
            HW_EscWriteByte(dummy,u16EscAddrSendMbx);
#endif

            /* the Mailbox Read event in the global variable EscALEvent shall be reset before calling
               MBX_MailboxReadInd, where a new mailbox datagram (if available) could be stored in the send mailbox */
            ALEventReg &= ~(MAILBOX_READ_EVENT);
            MBX_MailboxReadInd();
        }
/*ECATCHANGE_END(V4.40) MBX4*/

        DISABLE_MBX_INT;
        /* bMbxRepeatToggle holds the last state of the Repeat Bit (Bit 1) */
        if ( ( (sm1Activate & SM_TOGGLEMASTER) && !bMbxRepeatToggle ) 
            ||( !(sm1Activate & SM_TOGGLEMASTER) && bMbxRepeatToggle )
            )
        {
            /* Repeat Bit (Bit 1) has toggled, there is a repeat request, in MBX_MailboxRepeatReq the correct
               response will put in the send mailbox again */
            MBX_MailboxRepeatReq();
            /* acknowledge the repeat request after the send mailbox was updated by writing the Repeat Bit
               in the Repeat Ack Bit (Bit 1) of the PDI Ctrl-Byte of SM 1 (Register 0x80F) */
#if BYTE_NOT_SUPPORTED
            TempSMReg = SWAPWORD(TempSMReg & 0x02FF);
            HW_EscWriteWord(TempSMReg,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
#else
            sm1Activate &= 0x02;
            HW_EscWriteByte(sm1Activate,(ESC_ADDR_SM_MBXREAD+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE));
#endif
        }
        ENABLE_MBX_INT;

        /* Reload the AlEvent because it may be changed due to a SM disable, enable in case of an repeat request */
        ALEventReg = HW_GetALEventRegister();
        ALEventReg = SWAPWORD(ALEventReg);

        if ( ALEventReg & (MAILBOX_WRITE_EVENT) )
        {            
            /* SM 0 (Mailbox Write) event is set, when the mailbox was written from the master,
               to acknowledge the event the first byte of the mailbox has to be read,
               which will be done in MBX_CheckAndCopyMailbox */
            /* the Mailbox Write event in the global variable EscALEvent shall be reset before calling
               MBX_CheckAndCopyMailbox, where the received mailbox datagram will be processed */
            ALEventReg &= ~(MAILBOX_WRITE_EVENT);
            MBX_CheckAndCopyMailbox();
        }
    }
/*ECATCHANGE_END(V4.40) ECAT1*/
}


/** @} */
