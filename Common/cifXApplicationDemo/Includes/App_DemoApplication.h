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

#ifndef COMPONENTS_CIFXAPPLICATIONDEMO_INCLUDES_APP_DEMOAPPLICATION_H_
#define COMPONENTS_CIFXAPPLICATIONDEMO_INCLUDES_APP_DEMOAPPLICATION_H_

/*****************************************************************************/
/*! General Inclusion Area                                                   */
/*****************************************************************************/

#include <stdio.h>                  /** Include C standard library input/output header */
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "Hil_Compiler.h"
#include "cifXErrors.h"             /** Include cifX driver API error definition */
#include "cifXUser.h"               /** Include cifX driver API definition       */
#include "hostAbstractionLayer.h"
#include "App_EventHandler.h"


/*****************************************************************************/
/*! General Definition Area                                                   */
/*****************************************************************************/

#define MAX_COMMUNICATION_CHANNEL_COUNT   3

/***************************/
#ifndef DEMO_QUIET
#define PRINTF printf
#else
#define PRINTF(...)
#endif
/***************************/

/*****************************************************************************/
/*! FORWARD DECLARATIONS                                                     */
/*****************************************************************************/

enum   APP_EVENT_Etag;
struct APP_DATA_Ttag;

/*****************************************************************************/
/*! PROCESS DATA                                                             */
/*****************************************************************************/

#ifdef __HIL_PRAGMA_PACK_ENABLE
#pragma __HIL_PRAGMA_PACK_1(APP_DEMO_DATA)
#endif

typedef __HIL_PACKED_PRE struct APP_PROCESS_DATA_INPUT_Ttag /* Consumed data (PLC Output) */
{
    uint8_t bytes[1024*2];
} __HIL_PACKED_POST APP_PROCESS_DATA_INPUT_T;

typedef __HIL_PACKED_PRE struct APP_PROCESS_DATA_OUTPUT_Ttag /* Produced data (PLC Input) */
{
    uint8_t bytes[1024*2];
} __HIL_PACKED_POST APP_PROCESS_DATA_OUTPUT_T;

#ifdef __HIL_PRAGMA_PACK_ENABLE
#pragma __HIL_PRAGMA_UNPACK_1(APP_DEMO_DATA)
#endif

/*****************************************************************************/
/*! ACYCLIC DATA                                                             */
/*****************************************************************************/

typedef __HIL_PACKED_PRE struct APP_ACYCLIC_DATA_Ttag
{
  /* Acyclic data of sensors */
  uint8_t  bSensor1_Mode;             /* Is updated whenever is is accesses (bus or terminal) */
  uint16_t usSensor1_StatusCode;      /* Is updated App_IODataHandler()                       */

  uint8_t  bSensor2_Mode;             /* Is updated whenever is is accesses (bus or terminal) */
  uint16_t usSensor2_StatusCode;      /* Is updated App_IODataHandler()                       */

  /* Acyclic data of actuators */
  uint8_t  bActuator1_Mode;           /* Is updated whenever is is accesses (bus or terminal) */
  uint16_t usActuator1_StatusCode;    /* Is updated App_IODataHandler()                       */

  uint8_t  bActuator2_Mode;           /* Is updated whenever is is accesses (bus or terminal) */
  uint16_t usActuator2_StatusCode;    /* Is updated App_IODataHandler()                       */

} __HIL_PACKED_POST APP_ACYCLIC_DATA_T;

/*****************************************************************************/
/*! APPLICATION DEMO RESOURCES                                               */
/*****************************************************************************/

/** Defines entry points for the protocol specific functions */
typedef struct PROTOCOL_DESCRIPTOR_Ttag
{
  uint32_t (*pfStartChannelConfiguration)(struct APP_DATA_Ttag*);                             /* configure the channel     */
  uint32_t (*pfPacketHandler)(struct APP_DATA_Ttag*);                                         /* handle packets            */
  void     (*pfEventHandler)(struct APP_DATA_Ttag*, enum APP_EVENT_Etag, uint32_t);           /* handle events             */
  uint32_t (*pfTerminalHandler)(struct APP_DATA_Ttag*, char*);                                /* handle terminal input     */

} PROTOCOL_DESCRIPTOR_T;

/** A communication channel contains a channel handle, a packet,
    and the protocol descriptor to be associated by the application
*/
typedef struct APP_COMM_CHANNEL_Ttag
{
  CIFX_PACKET             tPacket;
  CIFXHANDLE              hChannel;         /** Handle of netX DPM communication channel                */
  CHANNEL_INFORMATION     tChannelInfo;     /** DPM channel information. Read during application start. */
  PROTOCOL_DESCRIPTOR_T   tProtocol;
} APP_COMM_CHANNEL_T;

typedef struct APP_DATA_Ttag
{
  APP_COMM_CHANNEL_T       *aptChannels[MAX_COMMUNICATION_CHANNEL_COUNT];
  BOARD_INFORMATION         tBoardInfo;       /** netX Board information. Read during application start.  */

  bool                      fRunning;
  bool                      fInputDataValid;

  APP_PROCESS_DATA_INPUT_T  tInputData;       /** Consumed process data. Data that is received from the PLC. */
  APP_PROCESS_DATA_OUTPUT_T tOutputData;      /** Produced process data. Data that is sent to the PLC.       */
  APP_ACYCLIC_DATA_T        tAcyclicData;     /** Application data available via acyclic accesses.           */
} APP_DATA_T;

typedef  struct APP_CONFIG_DATA_Ttag /* Produced data (PLC Input) */
{
    uint32_t IO_Module[32];                             //128

    uint16_t  Debounce_Time;                            //130
    uint8_t  The_Sample_Accuracy_Of_Module;             //131
    uint8_t  Encoder_Resolution_Ratio;                  //132
    uint8_t The_Filter_Algorithm_Select;                //133
    uint8_t The_Filter_Algorithm_Parameters;            //134
    uint8_t Filter_Width_3;                             //135
    uint8_t Filter_Width_1;                             //136
    uint8_t Voltage_Range;                              //137
    uint8_t Current_Range;                              //138
    uint8_t Voltage_Current_Range;                      //139
    uint8_t Cold_Junction_Compensation;                 //140
    uint8_t Filter_Width_2;                             //141
    uint8_t TC_Type;                                    //142
    uint8_t RTD_Type;                                   //143
    uint8_t Connection_Type;                            //144
    uint8_t Encoder_Range_Value;                        //145
    uint8_t Encoder_Multiple_Value;                     //146
    uint8_t Count_Mode;                                 //147
    uint8_t Encoder_Filter_Width;                       //148
    uint8_t Encoder_Filter_Type_1;                      //149
    uint8_t Encoder_Rate_Type;                          //150
    uint8_t Encoder_Filter_Type_2;                      //151
    uint8_t Baud_Rate;                                  //152
    uint8_t Data_Bits;                                  //153
    uint8_t Parity_Bits;                                //154
    uint8_t Stop_Bits;                                  //155
    uint8_t Communication_Protocol;                     //156
    uint8_t Interval_Time;                              //157
    uint8_t Communication_Mode;                         //158
    uint8_t Rev_Mode;                                   //159
    uint8_t reserved;
} APP_CONFIG_DATA_T;

#define Entry_Count_Max      30
#define Max_Module_List_Len  60
typedef struct {
  uint32_t module_id;
  char module_name[10];
  uint8_t entry_count;
  uint8_t entry_byte_len[Entry_Count_Max];
  uint8_t entry_addr[Entry_Count_Max];//130,131≈‰÷√∂‘œÛ
}Module_Config_Entry_List_t;


extern  const Module_Config_Entry_List_t module_config_entry_list[Max_Module_List_Len];
/*****************************************************************************/
/*! FUNCTION PROTOTYPES                                                      */
/*****************************************************************************/

void App_IODataHandler(void* ptAppResources);
void App_IO_UpdateCycleCounter(APP_DATA_T* ptAppData);

int App_CifXApplicationDemo(char* szDeviceName);
void App_Selftest(void);
void App_ReadBoardInfo(const CIFXHANDLE hDriver, char* szBoardName, BOARD_INFORMATION* const ptBoardInfo);
void App_ReadChannelInfo(const CIFXHANDLE hChannel, CHANNEL_INFORMATION* const ptChannelInfo);

int32_t  App_AllChannels_Open(APP_DATA_T* ptAppData, CIFXHANDLE hDriver, char* szBoardName);
uint32_t App_AllChannels_Configure(APP_DATA_T* ptAppData);
uint32_t App_AllChannels_PacketHandler(APP_DATA_T* ptAppData);

void App_AllChannels_EventHandler(APP_DATA_T* ptAppData, enum APP_EVENT_Etag eEvent, uint32_t ulEventData);
void App_AllChannels_TerminalHandler(APP_DATA_T* ptAppData, char* szTerminalBuffer);
void App_AllChannels_WaitReady(APP_DATA_T* ptAppData);
void App_AllChannels_GetChannelInfo_WaitReady(APP_DATA_T* ptAppData);
void App_AllChannels_Close(APP_DATA_T* ptAppData);
extern void AppOMB_Connection_Indication(APP_DATA_T* ptAppData);
extern void SlaveDiagnosisManager();
extern void SystemLEDControl( void );
extern void ScanPLCManagerSlaveStation();
typedef struct PROTOCOL_IDENTIFICATION_Ttag
{
  const char* szFirmwareName;
  const uint16_t usFirmwareMajor;
  const uint16_t usFirmwareMinor;
} PROTOCOL_IDENTIFICATION_T;

extern PROTOCOL_IDENTIFICATION_T g_tProtocolIdentification;

#endif /** COMPONENTS_CIFXAPPLICATIONDEMO_INCLUDES_APP_DEMOAPPLICATION_H_ */
