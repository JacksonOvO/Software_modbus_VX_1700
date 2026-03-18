/*-----------------------------------------------------------------------------------------
------    
------    ecatslv.h
------
-----------------------------------------------------------------------------------------*/

#ifndef _ECATSLV_H_
#define _ECATSLV_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "ecat_def.h"

#include "esc.h"

#include "el9800hw.h"

#include "ET1100Driver.h"


/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/

///////////////////////////////////////////////////////////////
//
//    General
//

#ifndef OBJGETNEXTSTR
    /* the old definition was not working with all compilers */
    /* old:    #define    OBJGETNEXTSTR(p)    ( (OBJCONST CHAR OBJMEM * )( ((UINT32) p) + OBJSTRLEN( (OBJCONST CHAR OBJMEM *) p ) + 1 ) ) */
    #define    OBJGETNEXTSTR(p)    ( (OBJCONST CHAR OBJMEM * )(  &((p)[OBJSTRLEN( (OBJCONST CHAR OBJMEM *) (p) ) + 1]) ) )
#endif

#if MOTOROLA_FORMAT
#ifndef LO_BYTE
    #define    LO_BYTE                            1
#endif

#ifndef HI_BYTE
    #define    HI_BYTE                            0
#endif

#ifndef LOLO_BYTE
    #define    LOLO_BYTE                          3
#endif

#ifndef LOHI_BYTE
    #define    LOHI_BYTE                          2
#endif

#ifndef HILO_BYTE
    #define    HILO_BYTE                         1
#endif

#ifndef HIHI_BYTE
    #define    HIHI_BYTE                          0
#endif

#ifndef LO_WORD
    #define    LO_WORD                            1
#endif

#ifndef HI_WORD
    #define    HI_WORD                            0
#endif

#ifndef SWAPWORD
    #define    SWAPWORD(x)                        ((UINT16)(((((UINT16)(x))&0xFF)<<8)+((((UINT16)(x))&0xFF00)>>8)))
#endif

#ifndef SWAPDWORD
    #define    SWAPDWORD(x)                    ((UINT32)(((((UINT32)(x))&0xFF)<<24)+((((UINT32)(x))&0xFF00)<<8)+((((UINT32)(x))&0xFF0000)>>8)+((((UINT32)(x))&0xFF000000)>>24)))
#endif
#else
#ifndef LO_BYTE
    #define    LO_BYTE                            0
#endif

#ifndef HI_BYTE
    #define    HI_BYTE                            1
#endif

#ifndef LOLO_BYTE
    #define    LOLO_BYTE                          0
#endif

#ifndef LOHI_BYTE
    #define    LOHI_BYTE                          1
#endif

#ifndef HILO_BYTE
    #define    HILO_BYTE                         2
#endif

#ifndef HIHI_BYTE
    #define    HIHI_BYTE                          3
#endif

#ifndef LO_WORD
    #define    LO_WORD                            0
#endif

#ifndef HI_WORD
    #define    HI_WORD                            1
#endif

#ifndef SWAPWORD
    #define    SWAPWORD(x)                        (x)
#endif

#ifndef SWAPDWORD
    #define    SWAPDWORD(x)                     (x)
#endif
#endif //MOTOROLA_FORMAT

#ifndef LOBYTE
    #define    LOBYTE(x)                        ((x)&0xFF)
#endif

#ifndef HIBYTE
    #define    HIBYTE(x)                        (((x)&0xFF00)>>8)
#endif

#ifndef LOLOBYTE
    #define    LOLOBYTE(x)                        ((x)&0xFF)
#endif

#ifndef LOHIBYTE
    #define    LOHIBYTE(x)                        (((x)&0xFF00)>>8)
#endif

#ifndef HILOBYTE
    #define    HILOBYTE(x)                        (((x)&0xFF0000)>>16)
#endif

#ifndef HIHIBYTE
    #define    HIHIBYTE(x)                        (((x)&0xFF000000)>>24)
#endif

#ifndef LOWORD
    #define    LOWORD(x)                        ((x)&0xFFFF)
#endif

#ifndef HIWORD
    #define    HIWORD(x)                        (((x)&0xFFFF0000)>>16)
#endif

#ifndef BIT2BYTE
    #define    BIT2BYTE(x)        (((x)+7)>>3)
#endif

#ifndef BYTE2BIT
    #define    BYTE2BIT(x)        ((x)<<3)
#endif

#ifndef BIT2WORD
    #define    BIT2WORD(x)        (((x)+15)>>4)
#endif

#ifndef BYTE2WORD
    #define    BYTE2WORD(x)    (((x)+1)>>1)
#endif

#ifndef ROUNDUPBYTE2WORD
    #define    ROUNDUPBYTE2WORD(x)    ((((x)+1)>>1)<<1)
#endif

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// State defines
*/

#define     STATE_INIT                        ((UINT8) 0x01)
#define     STATE_PREOP                     ((UINT8) 0x02)
#define     STATE_BOOT                        ((UINT8) 0x03)
#define     STATE_SAFEOP                    ((UINT8) 0x04)
#define     STATE_OP                            ((UINT8) 0x08)

#define    STATE_MASK                        ((UINT8) 0x0F)
#define     STATE_CHANGE                    ((UINT8) 0x10)

#define     BOOT_2_INIT                        (((STATE_BOOT) << 4) | (STATE_INIT))

#define     INIT_2_BOOT                        (((STATE_INIT) << 4) | (STATE_BOOT))
#define     PREOP_2_BOOT                    (((STATE_PREOP) << 4) | (STATE_BOOT))
#define     SAFEOP_2_BOOT                    (((STATE_SAFEOP) << 4) | (STATE_BOOT))
#define     OP_2_BOOT                        (((STATE_OP) << 4) | (STATE_BOOT))

#define     INIT_2_INIT                        (((STATE_INIT) << 4) | (STATE_INIT))
#define     INIT_2_PREOP                    (((STATE_INIT) << 4) | (STATE_PREOP))
#define     INIT_2_SAFEOP                    (((STATE_INIT) << 4) | (STATE_SAFEOP))
#define     INIT_2_OP                        (((STATE_INIT) << 4) | (STATE_OP))

#define     PREOP_2_INIT                    (((STATE_PREOP) << 4) | (STATE_INIT))
#define     PREOP_2_PREOP                    (((STATE_PREOP) << 4) | (STATE_PREOP))
#define     PREOP_2_SAFEOP                    (((STATE_PREOP) << 4) | (STATE_SAFEOP))
#define     PREOP_2_OP                        (((STATE_PREOP) << 4) | (STATE_OP))

#define     SAFEOP_2_INIT                    (((STATE_SAFEOP) << 4) | (STATE_INIT))
#define     SAFEOP_2_PREOP                      (((STATE_SAFEOP) << 4) | (STATE_PREOP))
#define     SAFEOP_2_SAFEOP                    (((STATE_SAFEOP) << 4) | (STATE_SAFEOP))
#define     SAFEOP_2_OP                        (((STATE_SAFEOP) << 4) |( STATE_OP))

#define     OP_2_INIT                        (((STATE_OP) << 4) | (STATE_INIT))
#define     OP_2_PREOP                        (((STATE_OP) << 4) | (STATE_PREOP))
#define     OP_2_SAFEOP                        (((STATE_OP) << 4) | (STATE_SAFEOP))
#define     OP_2_OP                            (((STATE_OP) << 4) | (STATE_OP))

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// ESM transition error codes
*/

#define    SYNCMANCHODDADDRESS                                     0x00
#define    SYNCMANCHADDRESS                                         0x01
#define    SYNCMANCHSIZE                                            0x02
#define    SYNCMANCHSETTINGS                                        0x03
#define    ERROR_SYNCMANCH(code, channel)                    ((code)+((channel)<<2))
#define    ERROR_SYNCMANCHODDADDRESS(channel)                ((SYNCMANCHODDADDRESS)+((channel)<<2))
#define    ERROR_SYNCMANCHADDRESS(channel)                    ((SYNCMANCHADDRESS)+((channel)<<2))
#define    ERROR_SYNCMANCHSIZE(channel)                          ((SYNCMANCHSIZE)+((channel)<<2))
#define    ERROR_SYNCMANCHSETTINGS(channel)                    ((SYNCMANCHSETTINGS)+((channel)<<2))
#define    ERROR_SYNCTYPES                                        0x80
#define    ERROR_DCSYNCCONTROL                                    0x81
#define    ERROR_DCSYNC0CYCLETIME                                0x82
#define    ERROR_DCSYNC1CYCLETIME                                0x83
#define    ERROR_DCCYCLEPARAMETER                                0x84
#define    ERROR_DCLATCHCONTROL                                    0x85

#define    ERROR_INVALIDSTATE                                    0xF0
#define    ERROR_NOMEMORY                                            0xF1
#define    ERROR_OBJECTDICTIONARY                                0xF2
#define    ERROR_NOSYNCMANACCESS                                0xF3
#define    ERROR_NOOFRXPDOS                                        0xF4
#define    ERROR_NOOFTXPDOS                                        0xF5
#define    ERROR_STATECHANGE                                        0xF6

#define    NOERROR_NOSTATECHANGE                                0xFE
#define    NOERROR_INWORK                                            0xFF

#define    EMCY_SM_ERRORCODE                                        0xA000
#define    EMCY_SM_DEVICESPECIFIC                                0xFF00

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// AL Status Codes
*/

#define    ALSTATUSCODE_NOERROR                        0x0000
#define    ALSTATUSCODE_UNSPECIFIEDERROR                0x0001
#define    ALSTATUSCODE_NOMEMORY                        0x0002
#define    ALSTATUSCODE_INVALIDALCONTROL                0x0011
#define    ALSTATUSCODE_UNKNOWNALCONTROL                0x0012
#define    ALSTATUSCODE_BOOTNOTSUPP                    0x0013
#define    ALSTATUSCODE_NOVALIDFIRMWARE                0x0014
#define    ALSTATUSCODE_INVALIDMBXCFGINBOOT            0x0015
#define    ALSTATUSCODE_INVALIDMBXCFGINPREOP        0x0016
#define    ALSTATUSCODE_INVALIDSMCFG                    0x0017
#define    ALSTATUSCODE_NOVALIDINPUTS                    0x0018
#define    ALSTATUSCODE_NOVALIDOUTPUTS                0x0019
#define    ALSTATUSCODE_SYNCERROR                        0x001A
#define    ALSTATUSCODE_SMWATCHDOG                        0x001B
#define    ALSTATUSCODE_SYNCTYPESNOTCOMPATIBLE        0x001C
#define    ALSTATUSCODE_INVALIDSMOUTCFG                 0x001D
#define    ALSTATUSCODE_INVALIDSMINCFG                 0x001E
#define    ALSTATUSCODE_INVALIDWDCFG                    0x001F
#define    ALSTATUSCODE_WAITFORCOLDSTART                0x0020
#define    ALSTATUSCODE_WAITFORINIT                    0x0021
#define    ALSTATUSCODE_WAITFORPREOP                    0x0022
#define    ALSTATUSCODE_WAITFORSAFEOP                    0x0023
#define    ALSTATUSCODE_INVALIDINPUTMAPPING            0x0024
#define    ALSTATUSCODE_INVALIDOUTPUTMAPPING        0x0025
#define    ALSTATUSCODE_INCONSISTENTSETTINGS        0x0026
#define    ALSTATUSCODE_FREERUNNOTSUPPORTED            0x0027
#define    ALSTATUSCODE_SYNCHRONNOTSUPPORTED        0x0028
#define    ALSTATUSCODE_FREERUNNEEDS3BUFFERMODE    0x0029
#define    ALSTATUSCODE_BACKGROUNDWATCHDOG            0x002A
#define    ALSTATUSCODE_NOVALIDINPUTSANDOUTPUTS    0x002B
#define    ALSTATUSCODE_FATALSYNCERROR                0x002C
#define    ALSTATUSCODE_NOSYNCERROR                    0x002D
#define    ALSTATUSCODE_DCINVALIDSYNCCFG                0x0030
#define    ALSTATUSCODE_DCINVALIDLATCHCFG             0x0031
#define    ALSTATUSCODE_DCPLLSYNCERROR                 0x0032
#define    ALSTATUSCODE_DCSYNCIOERROR                     0x0033
#define    ALSTATUSCODE_DCSYNCMISSEDERROR             0x0034
#define    ALSTATUSCODE_DCINVALIDSYNCCYCLETIME        0x0035
#define    ALSTATUSCODE_DCSYNC0CYCLETIME                0x0036
#define    ALSTATUSCODE_DCSYNC1CYCLETIME                0x0037
#define ALSTATUSCODE_MBX_AOE                            0x0041
#define ALSTATUSCODE_MBX_EOE                            0x0042
#define ALSTATUSCODE_MBX_COE                            0x0043
#define ALSTATUSCODE_MBX_FOE                            0x0044
#define ALSTATUSCODE_MBX_SOE                            0x0045
#define ALSTATUSCODE_MBX_VOE                            0x004F
#define    ALSTATUSCODE_EE_NOACCESS                    0x0050
#define    ALSTATUSCODE_EE_ERROR                        0x0051

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// AL event masks
*/

#define     AL_CONTROL_EVENT                 ((UINT16) 0x01)
#define     SYNC0_EVENT                         ((UINT16) 0x04)
#define     SYNC1_EVENT                         ((UINT16) 0x08)
#define     SM_CHANGE_EVENT                 ((UINT16) 0x10)
#ifndef MAX_PD_SYNC_MAN_CHANNELS
    #define    MAX_PD_SYNC_MAN_CHANNELS    2
#endif
#define    MAX_NUMBER_OF_SYNCMAN        ((MAX_PD_SYNC_MAN_CHANNELS)+2)

#define    MAILBOX_WRITE                    0
#define    MAILBOX_READ                    1
#define    PROCESS_DATA_OUT                2
#define    PROCESS_DATA_IN                3

#define     MAILBOX_WRITE_EVENT             ((UINT16) 0x0100)
#define     MAILBOX_READ_EVENT            ((UINT16) 0x0200)
#define     PROCESS_OUTPUT_EVENT         ((UINT16) 0x0400)
#define     PROCESS_INPUT_EVENT             ((UINT16) 0x0800)

#define     PROCESS_DATA_EVENT            ((UINT16) 0x0C00)
#define    NOT_SUPPORTED_EVENTS            ((UINT16) 0xF0FE)

#define    FIRST_PD_SYNC_MAN_CHANNEL    2
#define    FIRST_PD_SYNC_MAN_MASK        0x0400


/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Codes for LED 
//    bit 7: invert flag
//    bit 6: toggle    (if toggle == 1 and number of flashes == 0 => infinite toggle)
//    bit 5: fast toggle flag (50ms cycle)
//    bit 4-0: number of flashes
*/
#define    LED_OFF                    0x00
#define    LED_FLICKERING            0x60
#define    LED_BLINKING            0x40
#define    LED_SINGLEFLASH            0x41
#define    LED_DOUBLEFLASH            0x42
#define    LED_INVERT_DOUBLEFLASH    0xC2
#define    LED_ON                    0x01    

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Addresses
*/

#define    ESC_ADDR_OUTPUTSM                ((ESC_ADDR_SYNCMAN)+(PROCESS_DATA_OUT)*SIZEOF(TSYNCMAN))
#define    ESC_ADDR_INPUTSM                ((ESC_ADDR_SYNCMAN)+(PROCESS_DATA_IN)*SIZEOF(TSYNCMAN))

#define    MEMORY_START_ADDRESS            0x1000

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Overwrites
*/

#ifndef    DC_SYNC_ACTIVE
    #define    DC_SYNC_ACTIVE                DC_SYNC0_ACTIVE
#endif
#ifndef    DC_EVENT_MASK
    #define    DC_EVENT_MASK                PROCESS_OUTPUT_EVENT 
#endif

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Data Types
*/

typedef struct STRUCT_PACKED
{
    UINT16  dataType;
    UINT16  bitLen;
}STRUCT_PACKED2 
TTYPELENGTH;
 
#endif //_ECATSLV_H_

/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#if _ECATSLV_
    #define PROTO 
#else 
    #define PROTO extern
#endif

#if BOOTSTRAPMODE_SUPPORTED
PROTO    BOOL                        bBootMode;
#endif
PROTO    BOOL                        bEcatOutputUpdateRunning;                    // indicates the OP state, will be set in StartOutputHandler
                                                                                        // and reset in StopOutputHandler
PROTO    BOOL                        bEcatInputUpdateRunning;                    // indicates the SAFEOP or OP state, will be set in StartInputHandler
                                                                                        // and reset in Stop InputHandler
PROTO    BOOL                        bEcatFirstOutputsReceived;                // indicates if outputs were received (SM2-event)
                                                                                        // or inputs were read (SM3-event, if the output size is 0),
                                                                                        // has to be set by the application and reset in StopOutputHandler
PROTO    BOOL                        bWdTrigger;                                    // indicates that the SM2 WD trigger bit (0x814 bit6) is set.
PROTO    BOOL                        bDcSyncActive;                                // indicates that the Distributed Clocks synchronization is active,


PROTO    UINT16                        u16SafeOpToOpCounter;
#define SAFEOP2OPTIMEOUT            9000                                    //9 seconds SafeOP to Op timeout
#define MAX_SM_EVENT_MISSED            4

#if DC_SUPPORTED
PROTO    BOOL                        bDcRunning;                                    //indicates if Sync0 events are received

PROTO BOOL                        bSmSyncToggle;                                //this variable is set to false in the PDI Isr and  to true in der coresponding Sync event
PROTO BOOL                        bPllRunning;                                //set to true if Esc/Sync0 sequence is valid
PROTO INT16                        i16WaitForPllRunningTimeout;                //the time bPllRunnig shall be true while statechange from SafeOp to Op
PROTO INT16                        i16WaitForPllRunningCnt;                    

/*ECATCHANGE_START(V4.40) TIMER1*/
PROTO UINT16                    Sync0WdCounter;
PROTO UINT16                    Sync0WdValue;
/*ECATCHANGE_END(V4.40) TIMER1*/
#endif
PROTO BOOL                        bEscIntEnabled;                                // indicates that the ESC interrupt is enabled (SM2/3 or SYNC0/1-event),
                                                                                        // will be set in StartInputHandler and reset in StopInputHandler
PROTO BOOL                        b3BufferMode;                                    // indicates that inputs and outputs are running in 3-Buffer-Mode
PROTO BOOL                        bLocalErrorFlag;                                // contains the information if the application has a local error,
                                                                                        // will be set when calling ECAT_LocalError with an alStatus < STATE_OP,
                                                                                        // will be reset when calling ECAT_LocalError with an alStatus = STATE_OP
                                                                                        // or when returning APPL_StartOutputHandler
PROTO BOOL                        bEcatWaitForAlControlRes;                    // contains the information that the state machine waits for an acknowledge 
                                                                                        // for the last AL_ControlInd from the application
PROTO UINT16                    nEcatStateTrans;
PROTO UINT8                        u8EcatErrorLed;
PROTO UINT8                        u8EcatRunLed;

PROTO UINT16                    nPdInputSize;                                    // contains the input size (SM3 size), has to be written by the application
PROTO UINT16                    nPdOutputSize;                                // contains the output size (SM3 size), has to be written by the application
PROTO UINT8                        nMaxSyncMan;                                    // contains the maximum number of Sync Manager channels, will be initialized in ECAT_Main
PROTO UINT8                        nAlStatus;                                        // contains the actual AL Status, will be written in AL_ControlInd
PROTO UINT16                    EcatWdValue;                                    // contains the value of the watchdog in 100us, will be written in StartInputHandler
PROTO UINT16                    EcatWdCounter;                                    // counter for the watchdog, will be reset in StartInputHandler and from
                                                                                        // the application when outputs were received (SM2-event) or inputs were read
                                                                                        // (SM3-event, if the output size is 0)
PROTO    UINT16                     nEscAddrOutputData;                            // contains the SM2 address
PROTO    UINT16                     nEscAddrInputData;                            // contains the SM3 address


//extern SDOStatus_e;

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------                 
-----------------------------------------------------------------------------------------*/
PROTO void SetALStatus(UINT8 alStatus, UINT16 alStatusCode);
PROTO void AL_ControlInd(UINT8 alControl, UINT16 alStatusCode);
#if !ESC_SM_WD_SUPPORTED
PROTO void ECAT_CheckWatchdog(void);
#endif
#if DC_SUPPORTED
PROTO void DC_CheckWatchdog(void);
#endif
/*ECATCHANGE_START(V4.40) ECAT2*/
PROTO    void CheckIfLocalError(void);
/*ECATCHANGE_END(V4.40) ECAT2*/
PROTO void ECAT_Init(void);
PROTO void ECAT_StateChange(UINT8 alStatus, UINT16 alStatusCode);
void ECAT_Main();
#undef PROTO

