/** 
\defgroup cia402appl cia402appl.c: CiA402 profile sample implementation
\brief This file contains all ciA402 specific functions.\n
\brief Changes to version V4.30:\n
\brief V4.40 CoE 6: add AL Status code to Init functions
\brief V4.40 CIA402 2: set motion control trigger depending on "Synchronisation", "mode of operation" and "cycle time"
\brief V4.40 CIA402 1: change behaviour and name of bit12 of the status word (0x6041) (WG CIA402 24.02.2010)
\brief V4.30 : create file (statemachine; handling statetransition options; input feedback)


\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup cia402appl
\file cia402appl.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/
#include "ecat_def.h"

#if CiA402_DEVICE

#include "objdef.h"
#include "ecatslv.h"
#define _CiA402_
#include "cia402appl.h"
#undef _CiA402_

#include "coeappl.h"

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param pCiA402Axis     CiA402 axis instance
 \param u32CylceTime     CiA402 cycle time

 \brief    CiA402_SetCycleTime
 \brief set motion controller cycle time
*////////////////////////////////////////////////////////////////////////////////////////

void CiA402_SetCycleTime(TCiA402Axis *pCiA402Axis, UINT32 u32CycleTime)
{
    pCiA402Axis->u32CycleTime = u32CycleTime;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param u8NumAxes     number of desired axes
 \return    0               Init CiA402 device successful
            ALSTATUSCODE_XX Init CiA402 device failed

 \brief    CiA402_Init
 \brief setup Axis structure with default values
*////////////////////////////////////////////////////////////////////////////////////////
/*ECATCHANGE_START(V4.40) COE 6*/
UINT16 CiA402_Init(UINT8 u8NumAxes)
/*ECATCHANGE_END(V4.40) COE 6*/
{
    UINT16 result = 0;
    UINT16 AxisCnt = 0;
    UINT16 j = 0;
    UINT32 ObjectOffset = 0x800;
    UINT8 PDOOffset = 0x10;

    if(MAX_AXES < u8NumAxes)
        return ALSTATUSCODE_UNSPECIFIEDERROR;
    
    LocalAxes.u16NumAxes = u8NumAxes;

    for(AxisCnt = 0; AxisCnt< LocalAxes.u16NumAxes;AxisCnt++)
    {
        HMEMSET(&LocalAxes.Axes[AxisCnt],0,SIZEOF(TCiA402Axis));

        LocalAxes.Axes[AxisCnt].bBrakeApplied = TRUE;
        LocalAxes.Axes[AxisCnt].bLowLevelPowerApplied = TRUE;
        LocalAxes.Axes[AxisCnt].bHighLevelPowerApplied = FALSE;
        LocalAxes.Axes[AxisCnt].bAxisFunctionEnabled = FALSE;
        LocalAxes.Axes[AxisCnt].bConfigurationAllowed = TRUE;

        LocalAxes.Axes[AxisCnt].i16State = STATE_NOT_READY_TO_SWITCH_ON;
        LocalAxes.Axes[AxisCnt].u16PendingOptionCode = 0x00;
                          
        LocalAxes.Axes[AxisCnt].fCurPosition = 0;
        LocalAxes.Axes[AxisCnt].u32CycleTime = 0;


        /***********************************
            init objects
        *************************************/

        /*set defualt values*/
        HMEMCPY(&LocalAxes.Axes[AxisCnt].Objects,&DefCiA402ObjectValues,SIZEOF(LocalAxes.Axes[AxisCnt].Objects));

        /***set Object offset to PDO entries***/

        /*csv/csp RxPDO*/
        for(j =0; j < LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap0.u16SubIndex0;j++)
            LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap0.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /*csp RxPDO*/
        for(j =0; j < LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap1.u16SubIndex0;j++)
            LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap1.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /*csv RxPDO*/
        for(j =0; j < LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap2.u16SubIndex0;j++)
            LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap2.aEntries[j] += AxisCnt* (ObjectOffset<<16);


        /*csv/csp TxPDO*/
        for(j =0; j < LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap0.u16SubIndex0;j++)
            LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap0.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /*csp TxPDO*/
        for(j =0; j < LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap1.u16SubIndex0;j++)
            LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap1.aEntries[j] += AxisCnt* (ObjectOffset<<16);

        /*csv TxPDO*/
        for(j =0; j < LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap2.u16SubIndex0;j++)
            LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap2.aEntries[j] += AxisCnt* (ObjectOffset<<16);


        
        /***********************************
            init objects dictionary entries
        *************************************/
        LocalAxes.Axes[AxisCnt].ObjDic = (TOBJECT *) ALLOCMEM(SIZEOF(DefCiA402AxisObjDic));
        HMEMCPY(LocalAxes.Axes[AxisCnt].ObjDic,&DefCiA402AxisObjDic,SIZEOF(DefCiA402AxisObjDic));
        {
        TOBJECT OBJMEM *pDiCEntry = LocalAxes.Axes[AxisCnt].ObjDic;

        /*adapt Object index and assign Var pointer*/
        while(pDiCEntry->Index != 0xFFFF)
        {
            BOOL bObjectFound = TRUE;

            switch(pDiCEntry->Index)
            {
            case 0x1600:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap0;
                break;
            case 0x1601:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap1;
                break;
            case 0x1602:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.sRxPDOMap2;
                break;
            case 0x1A00:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap0;
                break;
            case 0x1A01:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap1;
                break;
            case 0x1A02:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.sTxPDOMap2;
                break;        
            case 0x603F:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objErrorCode;
                break;
            case 0x6040:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objControlWord;
                break;
            case 0x6041:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objStatusWord;
                break;
            case 0x605A:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objQuickStopOptionCode;
                break;
            case 0x605B:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objShutdownOptionCode;
                break;
            case 0x605C:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objDisableOperationOptionCode;
                break;
            case 0x605E:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objFaultReactionCode;
                break;
            case 0x6060:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objModesOfOperation;
                break;
            case 0x6061:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objModesOfOperationDisplay;
                break;
            case 0x6064:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objPositionActualValue;
                break;
            case 0x606C:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objVelocityActualValue;
                break;
            case 0x6077:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objTorqueActualValue;
                break;
            case 0x607A:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objTargetPosition;
                break;
            case 0x607D:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objSoftwarePositionLimit;
                break;
            case 0x6085:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objQuickStopDeclaration;
                break;
            case 0x60C2:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objInterpolationTimePeriod;
                break;
            case 0x60FF:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objTargetVelocity;
                break;
            case 0x6502:
                pDiCEntry->pVarPtr = &LocalAxes.Axes[AxisCnt].Objects.objSupportedDriveModes;
                break;
            default :
                bObjectFound = FALSE;
            break;
            }//switch(pDiCEntry->Index)

            /*increment object index*/
            if(pDiCEntry->Index >= 0x1400 && pDiCEntry->Index <= 0x1BFF)    //PDO region
                pDiCEntry->Index += AxisCnt* PDOOffset;    
            else
                pDiCEntry->Index += AxisCnt* (UINT16)ObjectOffset;

/*ECATCHANGE_START(V4.40) COE 6*/        
            if(bObjectFound)
                result = COE_AddObjectToDic(pDiCEntry);

            if(result != 0)
                return result;
/*ECATCHANGE_END(V4.40) COE 6*/

            pDiCEntry++;    //get next entry

        }//while(pDiCEntry->Index != 0xFFFF)

        }
    }// for "all active axes"

    return result;
}
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param u8RemoveAxisNumber     Axis number(start with 0) to remove

 \brief    CiA402_DeallocateAxis
 \brief remove all alloced axis specific rescources
*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_DeallocateAxis(UINT8 u8RemoveAxisNumber)
{
    if(MAX_AXES < u8RemoveAxisNumber || u8RemoveAxisNumber >= LocalAxes.u16NumAxes)
        return;

    /*Remove Obejct dictionary entries*/
    if(LocalAxes.Axes[u8RemoveAxisNumber].ObjDic != NULL)
    {
        TOBJECT OBJMEM *pEntry = LocalAxes.Axes[u8RemoveAxisNumber].ObjDic;

        while(pEntry->Index != 0xFFFF)
        {
            COE_RemoveDicEntry(pEntry->Index);
    
            pEntry++;
        }

        FREEMEM(LocalAxes.Axes[u8RemoveAxisNumber].ObjDic);
    }

    if(LocalAxes.Axes[u8RemoveAxisNumber].pPdOutputs != NULL)
    {
        FREEMEM(LocalAxes.Axes[u8RemoveAxisNumber].pPdOutputs);
        LocalAxes.Axes[u8RemoveAxisNumber].pPdOutputs = NULL;
    }
    LocalAxes.Axes[u8RemoveAxisNumber].u16PdOutputSize = 0;
    nPdOutputSize = 0;


    if(LocalAxes.Axes[u8RemoveAxisNumber].pPdInputs != NULL)
    {
        FREEMEM(LocalAxes.Axes[u8RemoveAxisNumber].pPdInputs);
        LocalAxes.Axes[u8RemoveAxisNumber].pPdInputs = NULL;
    }
    LocalAxes.Axes[u8RemoveAxisNumber].u16PdInputSize = 0;
    nPdInputSize = 0;

        

}
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    CiA402-Statemachine
        This function handles the state maschine for devices using the CiA402 profile.
        called cyclic from ECAT_Application()
        All described transition numbers are referring to the dokument 
        "ETG Implementation Guideline for the CiA402 Axis Profile" located on the EtherCAT.org download section

*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_StateMachine(TCiA402Axis *pCiA402Axis)
{
    //TCiA402Axis *pCiA402Axis = &sCiA402Axis0;
    UINT16 StatusWord = pCiA402Axis->Objects.objStatusWord;
    UINT16 ControlWord6040 = pCiA402Axis->Objects.objControlWord;

    /*clear statusword state and controlword processed complete bits*/
    StatusWord &= ~(STATUSWORD_STATE_MASK | STATUSWORD_REMOTE);

    /*skip state statetransition if the previous transition is pending*/
    if(pCiA402Axis->u16PendingOptionCode!= 0x0)
    {
        return;
    }
    /*skip transition 1 and 2*/
    if(pCiA402Axis->i16State < STATE_READY_TO_SWITCH_ON && nAlStatus == STATE_OP)
        pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON;

    switch(pCiA402Axis->i16State)
    {
        case STATE_NOT_READY_TO_SWITCH_ON:
            StatusWord |= (STATUSWORD_STATE_NOTREADYTOSWITCHON);
            if(nAlStatus == STATE_OP)
            {
                // Automatic transition -> Communication shall be activated
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 1
            }
            else
            {
                /*
                    CiA402 statemachine shall stay in "STATE_NOT_READY_TO_SWITCH_ON" if EtherCAT state is not OP.
                */
                pCiA402Axis->i16State = STATE_NOT_READY_TO_SWITCH_ON; // stay in current state 
            }

        break;
        case STATE_SWITCH_ON_DISABLED:
            StatusWord |= (STATUSWORD_STATE_SWITCHEDONDISABLED);
            if ((ControlWord6040 & CONTROLWORD_COMMAND_SHUTDOWN_MASK) == CONTROLWORD_COMMAND_SHUTDOWN)
            {
                pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON; // Transition 2
            }
        break;
        case STATE_READY_TO_SWITCH_ON:
            StatusWord |= (STATUSWORD_STATE_READYTOSWITCHON);
            if (((ControlWord6040 & CONTROLWORD_COMMAND_QUICKSTOP_MASK) == CONTROLWORD_COMMAND_QUICKSTOP)
                || ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE))
            {
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 7
            } else
            if (((ControlWord6040 & CONTROLWORD_COMMAND_SWITCHON_MASK) == CONTROLWORD_COMMAND_SWITCHON) ||
                ((ControlWord6040 & CONTROLWORD_COMMAND_SWITCHON_ENABLEOPERATION_MASK) == CONTROLWORD_COMMAND_SWITCHON_ENABLEOPERATION))
            {
                pCiA402Axis->i16State = STATE_SWITCHED_ON;           // Transition 3
            }
        break;
        case STATE_SWITCHED_ON:
            StatusWord |= (STATUSWORD_STATE_SWITCHEDON);

            if ((ControlWord6040 & CONTROLWORD_COMMAND_SHUTDOWN_MASK) == CONTROLWORD_COMMAND_SHUTDOWN)
            {
                pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON; // Transition 6    

            } else
            if (((ControlWord6040 & CONTROLWORD_COMMAND_QUICKSTOP_MASK) == CONTROLWORD_COMMAND_QUICKSTOP
                || (ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE))
            {
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 10

            } else
            if ((ControlWord6040 & CONTROLWORD_COMMAND_ENABLEOPERATION_MASK) == CONTROLWORD_COMMAND_ENABLEOPERATION)
            {
                pCiA402Axis->i16State = STATE_OPERATION_ENABLED;  // Transition 4
                //The Axis function shall be enabled and all internal set-points cleared.
            }
        break;
        case STATE_OPERATION_ENABLED:
            StatusWord |= (STATUSWORD_STATE_OPERATIONENABLED);

            if ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEOPERATION_MASK) == CONTROLWORD_COMMAND_DISABLEOPERATION)
            {
                if(pCiA402Axis->Objects.objDisableOperationOptionCode!= DISABLE_DRIVE)
                {
                    /*disable operation pending*/
                    pCiA402Axis->u16PendingOptionCode = 0x605C; //STATE_TRANSITION (STATE_OPERATION_ENABLED,STATE_SWITCHED_ON);
                    return;
                }
                pCiA402Axis->i16State = STATE_SWITCHED_ON;           // Transition 5    
            } else
            if ((ControlWord6040 & CONTROLWORD_COMMAND_QUICKSTOP_MASK) == CONTROLWORD_COMMAND_QUICKSTOP)
            {    
                pCiA402Axis->i16State = STATE_QUICK_STOP_ACTIVE;  // Transition 11
            } else
            if ((ControlWord6040 & CONTROLWORD_COMMAND_SHUTDOWN_MASK) == CONTROLWORD_COMMAND_SHUTDOWN)
            {    
                if(pCiA402Axis->Objects.objShutdownOptionCode != DISABLE_DRIVE)
                {
                    /*shutdown operation required*/
                    pCiA402Axis->u16PendingOptionCode = 0x605B; //STATE_TRANSITION (STATE_OPERATION_ENABLED,STATE_READY_TO_SWITCH_ON);
                    return;
                }

                pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON; // Transition 8    

            } else
            if ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE)
            {    
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 9    
            }
        break;    
        case STATE_QUICK_STOP_ACTIVE:
            StatusWord |= STATUSWORD_STATE_QUICKSTOPACTIVE;
            
            if((pCiA402Axis->Objects.objQuickStopOptionCode != DISABLE_DRIVE) &&
                ((pCiA402Axis->Objects.objStatusWord & STATUSWORD_STATE_MASK)!= STATUSWORD_STATE_QUICKSTOPACTIVE))
            {
                /*Only execute quick stop action in state transition 11*/
                pCiA402Axis->u16PendingOptionCode = 0x605A;//STATE_TRANSITION (STATE_OPERATION_ENABLED,STATE_QUICK_STOP_ACTIVE);
                return;
            }
                
            if ((ControlWord6040 & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE)
            {    
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED; // Transition 12    
            }

            /*NOTE: it is not recommend to support transition 16 */
        break;
        case STATE_FAULT_REACTION_ACTIVE:
            StatusWord |= (STATUSWORD_STATE_FAULTREACTIONACTIVE);
            if(pCiA402Axis->Objects.objFaultReactionCode!= DISABLE_DRIVE)
            {
                /*fault reaction pending*/
                pCiA402Axis->u16PendingOptionCode = 0x605E;                    
                return;
            }
            
            // Automatic transition
            pCiA402Axis->i16State = STATE_FAULT;// Transition 14    
        break;
        case STATE_FAULT:    
            StatusWord |= (STATUSWORD_STATE_FAULT);

            if ((ControlWord6040 & CONTROLWORD_COMMAND_FAULTRESET_MASK) == CONTROLWORD_COMMAND_FAULTRESET)
            {    
                pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED;// Transition 15        
            }
        break;

        default:    //the sate variable is set to in invalid value => rest Axis
            StatusWord = (STATUSWORD_STATE_NOTREADYTOSWITCHON);
            pCiA402Axis->i16State = STATE_NOT_READY_TO_SWITCH_ON;
        break;

    }// switch(current state)



    /*Update operational functions (the low level power supply is always TRUE*/
    switch(pCiA402Axis->i16State)
    {
    case STATE_NOT_READY_TO_SWITCH_ON:
    case STATE_SWITCH_ON_DISABLED:
    case STATE_READY_TO_SWITCH_ON:
        pCiA402Axis->bBrakeApplied = TRUE;
        pCiA402Axis->bHighLevelPowerApplied =  FALSE;
        pCiA402Axis->bAxisFunctionEnabled = FALSE;
        pCiA402Axis->bConfigurationAllowed = TRUE;
        break;
    case STATE_SWITCHED_ON:
        pCiA402Axis->bBrakeApplied = TRUE;
        pCiA402Axis->bHighLevelPowerApplied =  TRUE;
        pCiA402Axis->bAxisFunctionEnabled = FALSE;
        pCiA402Axis->bConfigurationAllowed = TRUE;
        break;
    case STATE_OPERATION_ENABLED:
    case STATE_QUICK_STOP_ACTIVE:
    case STATE_FAULT_REACTION_ACTIVE:
        pCiA402Axis->bBrakeApplied = FALSE;
        pCiA402Axis->bHighLevelPowerApplied =  TRUE;
        pCiA402Axis->bAxisFunctionEnabled = TRUE;
        pCiA402Axis->bConfigurationAllowed = FALSE;
        break;
    case STATE_FAULT:
        pCiA402Axis->bBrakeApplied = TRUE;
        pCiA402Axis->bHighLevelPowerApplied =  FALSE;
        pCiA402Axis->bAxisFunctionEnabled = FALSE;
        pCiA402Axis->bConfigurationAllowed = TRUE;
        break;
    default: 
        pCiA402Axis->bBrakeApplied = TRUE;
        pCiA402Axis->bHighLevelPowerApplied =  FALSE;
        pCiA402Axis->bAxisFunctionEnabled = FALSE;
        pCiA402Axis->bConfigurationAllowed = TRUE;
        break;
    }

    if(    pCiA402Axis->bHighLevelPowerApplied == TRUE)
        StatusWord |= STATUSWORD_VOLTAGE_ENABLED;
    else
        StatusWord &= ~STATUSWORD_VOLTAGE_ENABLED;

    /*state transition finished set controlword complete bit and update status object 0x6041*/
    pCiA402Axis->Objects.objStatusWord = (StatusWord | STATUSWORD_REMOTE);

}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param ErrorCode    

 \brief    CiA402_LocalError
 \brief this funciton is called if an error was detected
*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_LocalError(TCiA402Axis *pCiA402Axis, UINT16 ErrorCode)
{
    pCiA402Axis->i16State = STATE_FAULT_REACTION_ACTIVE;
    pCiA402Axis->Objects.objErrorCode = ErrorCode;
}
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    CiA402_DummyMotionControl
 \brief this functions provies an simple feeback functionality 
*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_DummyMotionControl(TCiA402Axis *pCiA402Axis)
{
    float IncFactor    = 0.0010922 * pCiA402Axis->u32CycleTime;

    INT32 i32TargetVelocity = 0;

/* ECATCHANGE_START(V4.40) CIA402 2*/
    /*Motion Controller shall only be triggered if application is trigger by DC Sync Signals, 
    and a valid mode of aoperation is set*/
/* ECATCHANGE_END(V4.40) CIA402 2*/

    /*calculate actual position */
    pCiA402Axis->fCurPosition += ((double)pCiA402Axis->Objects.objVelocityActualValue) * IncFactor; 
    pCiA402Axis->Objects.objPositionActualValue = (INT32)(pCiA402Axis->fCurPosition);


    if(pCiA402Axis->bAxisFunctionEnabled &&
    pCiA402Axis->bLowLevelPowerApplied &&
    pCiA402Axis->bHighLevelPowerApplied && 
    !pCiA402Axis->bBrakeApplied)
    {
        if((pCiA402Axis->Objects.objSoftwarePositionLimit.i32MaxLimit> pCiA402Axis->Objects.objPositionActualValue
            || pCiA402Axis->Objects.objPositionActualValue > pCiA402Axis->Objects.objTargetPosition) &&
            (pCiA402Axis->Objects.objSoftwarePositionLimit.i32MinLimit < pCiA402Axis->Objects.objPositionActualValue
            || pCiA402Axis->Objects.objPositionActualValue < pCiA402Axis->Objects.objTargetPosition))
        {
            pCiA402Axis->Objects.objStatusWord &= ~STATUSWORD_INTERNAL_LIMIT;

            switch(pCiA402Axis->Objects.objModesOfOperationDisplay)
            {
            case CYCLIC_SYNC_POSITION_MODE:
                if(IncFactor != 0)
                    i32TargetVelocity = (pCiA402Axis->Objects.objTargetPosition - pCiA402Axis->Objects.objPositionActualValue) / (IncFactor);
                else
                    i32TargetVelocity = 0;
            case CYCLIC_SYNC_VELOCITY_MODE:
                if(pCiA402Axis->i16State == STATE_OPERATION_ENABLED)
                    i32TargetVelocity = pCiA402Axis->Objects.objTargetVelocity;
                else
                        i32TargetVelocity = 0;
                break;
            default:
                break;
            }
        }
        else
        {
            pCiA402Axis->Objects.objStatusWord |= STATUSWORD_INTERNAL_LIMIT;
        }
    }
    pCiA402Axis->Objects.objVelocityActualValue= i32TargetVelocity;

    /*Accept new mode of operation*/
    pCiA402Axis->Objects.objModesOfOperationDisplay = pCiA402Axis->Objects.objModesOfOperation;

}
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return TRUE if moving on predefined ramp is finsished
        
 \brief    CiA402-TransitionAction
 \brief this function shall calculate the desired Axis input values to move on a predefined ramp
 \brief if the ramp is finished return TRUE
*////////////////////////////////////////////////////////////////////////////////////////
BOOL CiA402_TransitionAction(INT16 Characteristic,TCiA402Axis *pCiA402Axis)
{
    switch(Characteristic)
    {
    case SLOW_DOWN_RAMP:
#warning "implement slowdown ramp"
        return TRUE;
        break;
    case QUICKSTOP_RAMP:
#warning "implement quick stop ramp ramp"
        return TRUE;
        break;
    case STOP_ON_CURRENT_LIMIT:
#warning "implement slowdown on current limit ramp"
        return TRUE;
        break;
    case STOP_ON_VOLTAGE_LIMIT:
#warning "implement slowdown on voltage limit ramp"
        return TRUE;
        break;
    default:
        break;
    
    }
    return FALSE;
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    CiA402-Application
 \brief check if a statetransition is pending and pass desired rampcode to CiA402TransitionAction()
 \brief if this functions returns true the statetransition is finished.
*////////////////////////////////////////////////////////////////////////////////////////
void CiA402_Application(TCiA402Axis *pCiA402Axis)
{
    /* ECATCHANGE_START(V4.40)  CIA402 1*/
    /*clear "Drive follows the command value" flag if the target values from the master overwritten by the local application*/
    if(pCiA402Axis->u16PendingOptionCode != 0 && 
        (pCiA402Axis->Objects.objModesOfOperationDisplay == CYCLIC_SYNC_POSITION_MODE || 
        pCiA402Axis->Objects.objModesOfOperationDisplay == CYCLIC_SYNC_VELOCITY_MODE))
    {
        pCiA402Axis->Objects.objStatusWord &= ~ STATUSWORD_DRIVE_FOLLOWS_COMMAND;
    }
    else
        pCiA402Axis->Objects.objStatusWord |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
    /* ECATCHANGE_END(V4.40)  CIA402 1*/    


    switch(pCiA402Axis->u16PendingOptionCode)
    {
    case 0x605A:
        /*state transition 11 is pending analyse shutdown option code (0x605A)*/
        {
            UINT16 ramp = pCiA402Axis->Objects.objQuickStopOptionCode;
            /*masked and execute specified quick stop ramp characteristic */
            if(pCiA402Axis->Objects.objQuickStopOptionCode > 4 && pCiA402Axis->Objects.objQuickStopOptionCode <9)
            {
                if(pCiA402Axis->Objects.objQuickStopOptionCode == 5)
                    ramp = 1;
                if(pCiA402Axis->Objects.objQuickStopOptionCode == 6)
                    ramp = 2;
                if(pCiA402Axis->Objects.objQuickStopOptionCode == 7)
                    ramp = 3;
                if(pCiA402Axis->Objects.objQuickStopOptionCode == 8)
                    ramp = 4;
            }

            if(CiA402_TransitionAction(ramp,pCiA402Axis))
            {
                /*quick stop ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                if(pCiA402Axis->Objects.objQuickStopOptionCode > 0 && pCiA402Axis->Objects.objQuickStopOptionCode < 5)
                {
                    pCiA402Axis->i16State = STATE_SWITCH_ON_DISABLED;    //continue state transition 12
                }
                else if(pCiA402Axis->Objects.objQuickStopOptionCode > 4 && pCiA402Axis->Objects.objQuickStopOptionCode < 9)
                    pCiA402Axis->Objects.objStatusWord |= STATUSWORD_TARGET_REACHED;
            }
        }
        break;
    case 0x605B:
        /*state transition 8 is pending analyse shutdown option code (0x605B)*/
        {
            if(CiA402_TransitionAction(pCiA402Axis->Objects.objShutdownOptionCode,pCiA402Axis))
            {
                /*shutdown ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                pCiA402Axis->i16State = STATE_READY_TO_SWITCH_ON;    //continue state transition 8
            }
        }
        break;
    case 0x605C:
        /*state transition 5 is pending analyse Disable operation option code (0x605C)*/
        {
            if(CiA402_TransitionAction(pCiA402Axis->Objects.objDisableOperationOptionCode,pCiA402Axis))
            {
                /*disable operation ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                pCiA402Axis->i16State = STATE_SWITCHED_ON;    //continue state transition 5
            }
        }        
        break;

    case 0x605E:
        /*state transition 14 is pending analyse Fault reaction option code (0x605E)*/
        {
            if(CiA402_TransitionAction(pCiA402Axis->Objects.objFaultReactionCode,pCiA402Axis))
            {
                /*fault reaction ramp is finished complete state transition*/
                pCiA402Axis->u16PendingOptionCode = 0x0;
                pCiA402Axis->i16State = STATE_FAULT;    //continue state transition 14
            }
        }        
        break;
    default:
        /* ECATCHANGE_START(V4.40) CIA402 1*/
        //pending transition code is invalid => values from the master are used
        pCiA402Axis->Objects.objStatusWord |= STATUSWORD_DRIVE_FOLLOWS_COMMAND;
        /* ECATCHANGE_END(V4.40) CIA402 1*/
        break;
    }

/* ECATCHANGE_START(V4.40) CIA402 2*/
    if(bDcSyncActive 
        && (pCiA402Axis->u32CycleTime != 0)
        && ((pCiA402Axis->Objects.objModesOfOperation &  pCiA402Axis->Objects.objSupportedDriveModes) != 0))
    {
        CiA402_DummyMotionControl(pCiA402Axis);
    }
/* ECATCHANGE_END(V4.40) CIA402 2*/



}

#endif //#if CiA402_DEVICE

/** @} */
