/**************************************************************************************
Exclusion of Liability for this demo software:
  The following software is intended for and must only be used for reference and in an
  evaluation laboratory environment. It is provided without charge and is subject to
  alterations. There is no warranty for the software, to the extent permitted by
  applicable law. Except when otherwise stated in writing the copyright holders and/or
  other parties provide the software "as is" without warranty of any kind, either
  expressed or implied.
  Please refer to the Agreement in README_DISCLAIMER.txt, provided together with this file!
  By installing or otherwise using the software, you accept the terms of this Agreement.
  If you do not agree to the terms of this Agreement, then do not install or use the
  Software!
**************************************************************************************/

/**************************************************************************************

Copyright (c) Hilscher Gesellschaft fuer Systemautomation mbH. All Rights Reserved.

***************************************************************************************/

#ifndef COMPONENTS_CIFXAPPLICATIONDEMOOMB_INCLUDES_APPOMB_DEMOAPPLICATION_H_
#define COMPONENTS_CIFXAPPLICATIONDEMOOMB_INCLUDES_APPOMB_DEMOAPPLICATION_H_

#include "App_DemoApplication.h"
#include "OmbIf_API.h"

/*************************************************************************************/
/*************************************************************************************/
typedef struct APP_OMB_DATA_Ttag
{
  OMB_IF_CONNECTION_IND_DATA_T atConnInfo[OMB_IF_SOCKETS_MAX];
  uint8_t bSwitchValue;
} APP_OMB_DATA_T;

/***************************************************************************************/

#define OMB_DEMO_CHANNEL_INDEX  0

/*************************************************************************************/
/*************************************************************************************/
bool     AppOMB_PacketHandler_callback(CIFX_PACKET* ptPacket, void* pvUserData);

uint32_t AppOMB_GlobalPacket_SendReceive(APP_DATA_T* ptAppData);
uint32_t AppOMB_GlobalPacket_Send(APP_DATA_T* ptAppData);
void*    AppOMB_GlobalPacket_Get(APP_DATA_T* ptAppData);
void*    AppOMB_GlobalPacket_Init(APP_DATA_T* ptAppData);

void     AppOMB_Receive_Indication(APP_DATA_T* ptAppData);

uint32_t AppOMB_ConfigureStack(APP_DATA_T* ptAppData);
void     AppOMB_SetIpConfigBySwitchValue(APP_DATA_T* ptAppData, OMB_IF_SET_CONFIGURATION_REQ_T* ptSetConfigReq);

uint32_t AppOMB_DDP_SetMacAddress(APP_DATA_T* ptAppData);
uint32_t AppOMB_DDP_Activate(APP_DATA_T* ptAppData);

void     AppOMB_StoreRemanent_Indication(APP_DATA_T* ptAppData);
uint32_t AppOMB_SetRemanentData(APP_DATA_T* ptAppData);

uint32_t AppOMB_RegisterAdditionalWindows(APP_DATA_T* ptAppData);

void    AppOMB_Connection_Indication(APP_DATA_T* ptAppData);

#endif /* COMPONENTS_CIFXAPPLICATIONDEMOOMB_INCLUDES_APPOMB_DEMOAPPLICATION_H_ */
