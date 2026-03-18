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


/*************************************************************************************
 Note: All features of the OpenModbus Host Example Project can enable in this central
       configuration file. Per default most of the are disabled.
*************************************************************************************/

#ifndef OMB_DEMOAPPLICATION_CONFIG_H_
#define OMB_DEMOAPPLICATION_CONFIG_H_

/*************************************************************************************
 Enable this macro is basically required for demonstration of different features which
 can be enabled below. When this macro is enable by its own the stack will forward
 Link State change indications per default.
*************************************************************************************/
//#define OMB_HOST_APP_REGISTRATION

/*************************************************************************************
 Enable this macro, activates the feature for registration addition register windows
 for implementation details see file AppOMB_DemoApplication_RegisterWindow.c
*************************************************************************************/
//#define OMB_HOST_APP_WINDOW_REGISTRATION

/*************************************************************************************
 Enable this macro will forward store remanent data indications, when the host app
 shall handle the remanent data.
*************************************************************************************/
//#define OMB_HOST_APP_STORES_REMANENT_DATA

/*************************************************************************************
 Enable this macro allows to simulate rotary switches via terminal handler. For details
 see function Protocol_TerminalHandler_callback().
*************************************************************************************/
//#define OMB_HOST_APP_TERMINAL_HANDLER

/*************************************************************************************
 Enable this macro shows how the MAC address can be set by the host application.
**************************************************************************************/
#define OMB_HOST_APP_SETS_MAC_ADDRESS

/*************************************************************************************
 Enable one of the following macro shows the different use cases for IP address
 configuration.
*************************************************************************************/
#define OMB_HOST_APP_CFG_FIX_IP_ADDRESS
// #define OMB_HOST_APP_CFG_DHCP
// #define OMB_HOST_APP_CFG_DHCP_LEARNING
// #define OMB_HOST_APP_CFG_SWITCH_SIMULATION

/*************************************************************************************
 Enable this macro will force the stack to forward Connection Indication packets to
 host application.
**************************************************************************************/
//#define OMB_HOST_APP_CFG_ENABLE_CONNECTION_IND

#ifdef OMB_HOST_APP_WINDOW_REGISTRATION
#ifndef OMB_HOST_APP_REGISTRATION
#error Register_App_Required!!!
#endif
#endif

#ifdef OMB_HOST_APP_STORES_REMANENT_DATA
#ifndef OMB_HOST_APP_REGISTRATION
#error Register_App_Required!!!
#endif
#endif

#ifdef OMB_HOST_APP_CFG_ENABLE_CONNECTION_IND
#ifndef OMB_HOST_APP_REGISTRATION
#error Register_App_Required!!!
#endif

#endif

#endif /* OMB_DEMOAPPLICATION_CONFIG_H_ */
