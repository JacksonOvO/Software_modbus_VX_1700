/**************************************************************************************
Copyright (c) Hilscher Gesellschaft fuer Systemautomation mbH. All Rights Reserved.
***************************************************************************************
$Id: OMB_Includes.h $:

Description:
This header includes all required header which contribute to the API of the ModbusTCP
Stack.

These definitions contribute to the LFW API of the ModbusTCP stack V3/V5 and are
applicable to the DPM packet interface.

**************************************************************************************/

#ifndef OMB_INCLUDES_H_
#define OMB_INCLUDES_H_

/* LFW Packet API: Compiler-specific macro definitions */
#include "Hil_Compiler.h"

/* LFW Packet API: Hilscher common packet definitions */
#include "Hil_Packet.h"

/* LFW Packet API: Hilscher common status codes */
#include "Hil_Results.h"

/* LFW Packet API: Hilscher common command codes and packets */
#include "Hil_ApplicationCmd.h"

/* LFW Packet API: Hilscher component identifiers */
#include "Hil_ComponentID.h"

/* LFW Packet API: ModbusTCP Packet definition and result codes*/
#include "OmbIf_API.h"
#include "OmbIf_Results.h"
#include "MbCore_Results.h"

/* LFW Packet API: Command Table Packet definition and result codes*/
// #include "CmdTable_API.h"
// #include "CmdTable_Results.h"


/***************************************************************************************/
#endif
