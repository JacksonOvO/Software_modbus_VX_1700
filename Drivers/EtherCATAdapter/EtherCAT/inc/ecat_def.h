/*-----------------------------------------------------------------------------------------
------    
------    ecat_def.h
------   
-----------------------------------------------------------------------------------------*/

#ifndef _ECATDEF_H_
#define _ECATDEF_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/
#include <stdlib.h>
#include <string.h>

/*-----------------------------------------------------------------------------------------
------    
------    Slave Sample Code Configuration Defines
------    
-----------------------------------------------------------------------------------------*/

/* MCI_HW: Shall be set if the MCI of the ESC is connected. */
#define MCI_HW                                    0

/* EL9800_HW: Shall be set if the Slave code shall executed on an EL9800 Evaluation Board 
(if the MCI interface provided by EL9800 board should be used MCI_HW shall be set and this define shall be reset).
Should also set if desired host controller is connected via SPI to the ESC. */
#define EL9800_HW                                 0

/* FC1100_HW: Shall be set if the EtherCAT slave controller is located on an FC1100 PCI card.
If this define is set MCI_HW shall also be set. */
#define FC1100_HW                                 0

/* _PIC18: Microchip PIC18F452 Specific Code 
This processor is mounted on the Beckhoff Slave Evaluation Board (Hardware version up to EL9800_2). */
#define _PIC18                                    0

/* _PIC24: Microchip PIC24HJ128GP306 Specific Code 
This processor is mounted on the Beckhoff Slave Evaluation Board (Hardware version up to EL9800_4A). */
#define _PIC24                                    0

/* BYTE_NOT_SUPPORTED: If the microcontroller cannot make 8 bit access to external memory, then this switch shall be set.
Furthermore, MOTOROLA_FORMAT shall be reset.  */
#define BYTE_NOT_SUPPORTED                        0

/* MOTOROLA_16BIT: If the microcontroller always make 16 bit access to external memory, operates in motorola format
and the switching of the high and low byte is done in hardware. */
#define MOTOROLA_16BIT                            0

/* MOTOROLA_FORMAT: If the microcontroller works with motorola format, then this switch shall be set. In that case all WORD-
and DWORD-accesses will make a BYTE- or WORD-swapping, the makros SWAPWORD and SWAPDWORD in ecatslv.h might be adapted. 
If this switch is set, then MOTOROLA_16BIT shall be reset. */
#define MOTOROLA_FORMAT                           0

/* EXT_DEBUGER_INTERFACE: If this switch is set, the external debugger interface on the EL9800_4A (_PIC24) will be activated.
This define will be ignored if _PIC24 is not set. */
#define EXT_DEBUGER_INTERFACE                     0

/* LEDS_SUPPORTED: Map EtherCAT State to indication led  */
#define LEDS_SUPPORTED                            1

/* AL_EVENT_ENABLED: If an interrupt routine shall be called when one of the Events in the AL Event Register (0x220) changes, 
this switch has to be defined to 1 (synchronous modes are supported). 
If the AL Event register shall only be polled, this switch has to be efined to 0 (only free run mode is supported). */
#define AL_EVENT_ENABLED                          0

/* DC_SUPPORTED: If distributed clocks should be supported by the slave, then this switch shall be set.
If this switch is set, then also AL_EVENT_ENABLED shall be set. */
#define DC_SUPPORTED                              0

/* ECAT_TIMER_INT: If this switch is set, then the watchdog time for the EtherCAT watchdog will be checked in a timer interrupt routine. */
#define ECAT_TIMER_INT                            0

/* INTERRUPTS_SUPPORTED: If this switch is set the slave stack provides functions to access the EEPROM.
NOTE: value will be evaluated automatically!! */
#if DC_SUPPORTED || AL_EVENT_ENABLED || ECAT_TIMER_INT
#define INTERRUPTS_SUPPORTED                      1
#else
#define INTERRUPTS_SUPPORTED                      0
#endif

/* EL9800_APPLICATION: Shall be set if the Slave Sample Code runs on an EL9800_x Evaluation Board. */
#define EL9800_APPLICATION                        0

/* CiA402_DEVICE: If this switch is set, then the sample implementation of CiA402 device profile will be activated. */
#define CiA402_DEVICE                             0

/* SAMPLE_APPLICATION: This define is set if no hardware specififc Application is selected.
NOTE: value will be evaluated automatically!! */
#if !EL9800_APPLICATION  && !CiA402_DEVICE
#define SAMPLE_APPLICATION                        1
#else
#define SAMPLE_APPLICATION                        0
#endif

/* MAILBOX_QUEUE: If this switch is set, the mailbox services will be stored in a queue.
With this switch reset only one mailbox service can be processed in parallel. */
#define MAILBOX_QUEUE                             0

/* AOE_SUPPORTED: If the AoE services are supported, then this switch shall be set. */
#define AOE_SUPPORTED                             0

/* COE_SUPPORTED: If the CoE services are supported, then his switch shall be set. */
#define COE_SUPPORTED                             1

/* COMPLETE_ACCESS_SUPPORTED: If the complete SDO access (accessing all entries of an object with one SDO service, then this
switch shall be set. Furthermore,COE_SUPPORTED shall be set. */
#define COMPLETE_ACCESS_SUPPORTED                 1

/* SEGMENTED_SDO_SUPPORTED: If the segmented SDO services should be supported, then this switch shall be set.
Furthermore, COE_SUPPORTED shall be set. */
#define SEGMENTED_SDO_SUPPORTED                   1

/* SDO_RES_INTERFACE: If a SDO response cannot be generated immediately (e.g. when access over
a serial interface is needed), this switch should be set. In that case ABORTIDX_WORKING shall be
returned from OBJ_Read or OBJ_Write and the response shall be sent by calling SDOS_SdoRes, when
the response is available. */
#define SDO_RES_INTERFACE                         1

/* BACKUP_PARAMETER_SUPPORTED: If this switch is set, then the functions in the application example to load and
store backup parameter will be compiled. Furthermore, COE_SUPPORTED shall be set. */
#define BACKUP_PARAMETER_SUPPORTED                0

/* DIAGNOSIS_SUPPORTED: If this define is set the slave stack supports diagnosis messages (Object 0x10F3). 
To support diagnosis messages COE_SUPPORTED shall be enabled and the platform shall support dynamic memmory allocation.
NOTE: this feature is implemented according to ETG.1020 (Draft V.0.9.1) */
#define DIAGNOSIS_SUPPORTED                       0

/* EMERGENCY_SUPPORTED: If this define is set the slave stack supports emergency messages. COE_SUPPORTED or SOE_SUPPORTED shall be enabled */
#define EMERGENCY_SUPPORTED                       0

/* VOE_SUPPORTED: If the VoE services should be supported, then this switch shall be set. This means only the calling of the 
VoE functions in mailbox.c are implemented, but the VoE service functions have to be added. Furthermore, the example code cannot be linked
correctly, because these functions are missing. */
#define VOE_SUPPORTED                             0

/* SOE_SUPPORTED: If the SoE services should be supported, then this switch shall be set. This means only the calling of the 
SoE functions in mailbox.c are implemented, but the SoE service functions have to be added. Furthermore, the example code cannot be linked
correctly, because these functions are missing. */
#define SOE_SUPPORTED                             0

/* EOE_SUPPORTED: If the EoE services should be supported, then this switch shall be set. */
#define EOE_SUPPORTED                             0

/* FOE_SUPPORTED: If the FoE services should be supported, then this switch shall be set.  */
#define FOE_SUPPORTED                             0

/* FOE_SAVE_FILES: If set incomming Files are stored in "aFileData" max file size is set by MAX_FILE_SIZE. */
#define FOE_SAVE_FILES                            0

/* BOOTSTRAPMODE_SUPPORTED: If the firmware update over FoE services should be supported, then this switch shall be set.
If this switch is set, then also FOE_SUPPORTED shall be set.  */
#define BOOTSTRAPMODE_SUPPORTED                   0

/* OP_PD_REQUIRED: if this switch is reset the state transition SAFEOP_2_OP will also successful if no process data was received and the watchdog will only be active when first process data was received (bEcatFirstOutputsReceived) */
#define OP_PD_REQUIRED                            1

/* ESC_SM_WD_SUPPORTED: This switch should be set if the SyncManger watchdog provided by the ESC should be used. If reset the process data watchdog is triggered by a local timer */
#define ESC_SM_WD_SUPPORTED                       0

/* STATIC_OBJECT_DIC: If this switch is set, the object dictionary is "build" static (by default only PIC18 objects are added static) */
#define STATIC_OBJECT_DIC                         0

/* ESC_EEPROM_ACCESS_SUPPORT: If this switch is set the slave stack provides functions to access the EEPROM. */
#define ESC_EEPROM_ACCESS_SUPPORT                 0


/*-----------------------------------------------------------------------------------------
------    
------    Compiler Defines
------    
-----------------------------------------------------------------------------------------*/

/* FALSE: Will be used for variables from type BOOL */
#define FALSE                                     0

/* TRUE: Will be used for variables from type BOOL  */
#define TRUE                                      1

/* BOOL: Should be adapted to the boolean type of the microcontroller */
#define BOOL                                      UINT8

/* UINT8: Should be adapted to the unsigned8 type of the microcontroller  */
#define UINT8                                     unsigned char

/* UINT16: Should be adapted to the unsigned16 type of the microcontroller  */
#define UINT16                                    unsigned short

/* UINT32: Should be adapted to the unsigned32 type of the microcontroller  */
#define UINT32                                    unsigned long

/* USHORT: Should be adapted to the unsigned16 type of the microcontroller */
#define USHORT                                    unsigned short

/* INT8: Should be adapted to the integer8 type of the microcontroller */
#define INT8                                      char

/* INT16: Should be adapted to the integer16 type of the microcontroller  */
#define INT16                                     short

/* INT32: Should be adapted to the integer32 type of the microcontroller */
#define INT32                                     long

/* CHAR: Should be adapted to the character type of the microcontroller */
#define CHAR                                      char

/* UCHAR: Should be adapted to the unsigned character type of the microcontroller */
#define UCHAR                                     unsigned char

/* HUGE: Should be adapted to the huge type of the microcontroller, if the microcontroller
does not support a huge type, HUGE shall be defined to nothing */
#define HUGE 

/* HMEMSET: Should be defined to the memset function for huge memory, if the microcontroller
does not support a huge type, HMEMSET shall be defined to a 'normal' memset function */
#define HMEMSET                                   memset

/* HMEMCPY: Should be defined to the memcpy function for huge memory, if the microcontroller
does not support a huge type, HMEMCPY shall be defined to a 'normal' memcpy function */
#define HMEMCPY                                   memcpy

/* HMEMCMP: Should be defined to the memcmp function for huge memory, if the microcontroller
does not support a huge type, HMEMCMP shall be defined to a 'normal' memcmp function */
#define HMEMCMP                                   memcmp

/* ESCMEM: Should be defined to select the memory type of the ESC memory (e.g. near, far or huge), if the microcontroller
does not support different memory types, ESCMEM shall be defined to nothing */
#define ESCMEM 

/* ESCMEMCPY: Should be defined to the memcpy function for ESCMEM memory, if the microcontroller
does not support different memory types, ESCMEMCPY shall be defined to a 'normal' memcpy function */
#define ESCMEMCPY                                 memcpy

/* ESCMEMSET: Should be defined to the memset function for ESCMEM memory, if the microcontroller
does not support different memory types, ESCMEMSET shall be defined to a 'normal' memset function */
#define ESCMEMSET                                 memset

/* ESCMBXMEMCPY: Should be defined to the memcpy function for copying ESCMEM memory to or from MBXMEM memory, if the microcontroller
does not support different memory types, ESCMBXMEMCPY shall be defined to a 'normal' memcpy function */
#define ESCMBXMEMCPY                              memcpy

/* MBXMEM: Should be defined to select the memory type of the memory used for mailbox communication (e.g. near, far or huge), 
if the microcontroller does not support different memory types, MBXMEM shall be defined to nothing */
#define MBXMEM 

/* MBXMEMCPY: Should be defined to the memcpy function for MBXMEM memory, if the microcontroller
does not support different memory types, MBXMEMCPY shall be defined to a 'normal' memcpy function */
#define MBXMEMCPY                                 memcpy

/* MBXMEMCMP: Should be defined to the memcmp function for MBXMEM memory, if the microcontroller
does not support different memory types, MBXMEMCMP shall be defined to a 'normal' memcmp function */
#define MBXMEMCMP                                 memcmp

/* MBXMEMSET: Should be defined to the memcpy function for MBXMEM memory, if the microcontroller
does not support different memory types, MBXMEMSET shall be defined to a 'normal' memset function */
#define MBXMEMSET                                 memset

/* MBXSTRLEN: Should be defined to the strlen function for MBXMEM memory, if the microcontroller
does not support different memory types, MBXSTRLEN shall be defined to a 'normal' strlen function */
#define MBXSTRLEN                                 strlen

/* MBXSTRCPY: Should be defined to the strcpy function for MBXMEM memory, if the microcontroller
does not support different memory types, MBXSTRCPY shall be defined to a 'normal' strcpy function */
#define MBXSTRCPY                                 memcpy

/* OBJCONST: Should be used to define the object dictionary in ROM (f.e. define OBJCONST const) or
in RAM (e.g. define OBJCONST) */
#if DIAGNOSIS_SUPPORTED
#define OBJCONST 
#else
#define OBJCONST                                  const
#endif

/* VARCONST: Should be used to define the constant variables in ROM (f.e. define VARCONST const) or
in RAM (e.g. define VARCONST) */
#define VARCONST 

/* VARVOLATILE: Should be used to prevent dummy variables to be deleted due to compiler optimization.  */
#define VARVOLATILE                               volatile

/* OBJMEM: Should be defined to select the memory type of the memory used for the object dictionary (e.g. near, far or huge), 
if the microcontroller does not support different memory types, OBJMEM shall be defined to nothing */
#define OBJMEM 

/* OBJTOMBXMEMCPY: Should be defined to the memcpy function for copying OBJMEM memory to MBXMEM memory, if the microcontroller
does not support different memory types, OBJTOMBXMEMCPY shall be defined to a 'normal' memcpy function */
#define OBJTOMBXMEMCPY                            memcpy

/* OBJTOMBXSTRCPY: Should be defined to the strcpy function for copying OBJMEM memory to MBXMEM memory, if the microcontroller
does not support different memory types, OBJTOMBXSTRCPY shall be defined to a 'normal' memcpy function */
#define OBJTOMBXSTRCPY                            memcpy

/* OBJMEMCPY: Should be defined to the memcpy function for OBJMEM memory, if the microcontroller
does not support different memory types, OBJMEMCPY shall be defined to a 'normal' memcpy function */
#define OBJMEMCPY                                 memcpy

/* OBJSTRLEN: Should be defined to the strlen function for OBJMEM memory, if the microcontroller
does not support different memory types, OBJSTRLEN shall be defined to a 'normal' strlen function */
#define OBJSTRLEN                                 strlen

/* OBJSTRCPY: Should be defined to the strcpy function for OBJMEM memory, if the microcontroller
does not support different memory types, OBJSTRCPY shall be defined to a 'normal' strcpy function */
#define OBJSTRCPY                                 memcpy

/* MAKE_HUGE_PTR: Should be defined to the initialize a pointer variable with an absolute address */
#if !_PIC24
#define MAKE_HUGE_PTR                             _mkhp
#else
#define MAKE_HUGE_PTR 
#endif

/* MAKE_PTR_TO_ESC: Should be defined to the initialize the pointer to the ESC */
#if MCI_HW && !FC1100_HW
#define MAKE_PTR_TO_ESC                           &sEsc
#else
#define MAKE_PTR_TO_ESC 
#endif


/* EMCYMEMCPY: Should be defined to the memcpy function for EMCYMEM memory, if the microcontroller
does not support different memory types, EMCYMEMCPY shall be defined to a 'normal' memcpy function */
#define EMCYMEMCPY                                memcpy

/* EMCYMEMSET: Should be defined to the memset function for EMCYMEM memory, if the microcontroller
does not support different memory types, EMCYMEMSET shall be defined to a 'normal' memcset function */
#define EMCYMEMSET                                memset

/* EMCYMEM: Should be defined to select the memory type of the memory used for the emergencies (e.g. near, far or huge), 
if the microcontroller does not support different memory types, EMCYMEM shall be defined to nothing */
#define EMCYMEM                                   UINT8

/* ALLOCMEM(size): Should be defined to the alloc function to get dynamic memory */
#define ALLOCMEM(size)                            malloc((size))

/* FREEMEM(pointer): Should be defined to the free function to put back dynamic memory */
#define FREEMEM(pointer)                          free((pointer))

/* VARMEMSET: Should be defined to the memset function for VARMEM memory, if the microcontroller
does not support different memory types, EMCYMEMSET shall be defined to a 'normal' memcset function */
#define VARMEMSET                                 memset

/* VARMEM: Should be defined to select the memory type of the memory used for dynamic memory (e.g. near, far or huge), 
if the microcontroller does not support different memory types, VARMEM shall be defined to nothing */
#define VARMEM 

/* MEM_ADDR: Type to access local memory addresses */
#if FC1100_HW
#define MEM_ADDR                                  UINT32
#elif _PIC24
#define MEM_ADDR                                  UINT16
#else
#define MEM_ADDR                                  UINT8
#endif

/* APPL_AllocMailboxBuffer(size): Should be defined to a function to get a buffer for a mailbox service,
this is only used if the switch MAILBOX_QUEUE is set */
#if MAILBOX_QUEUE
#define APPL_AllocMailboxBuffer(size)             malloc((size))
#else
#define APPL_AllocMailboxBuffer(size) 
#endif

/* APPL_FreeMailboxBuffer(pointer): Should be defined to a function to put back a buffer for a mailbox service,
this is only used if the switch MAILBOX_QUEUE is set */
#if MAILBOX_QUEUE
#define APPL_FreeMailboxBuffer(pointer)           free((pointer))
#else
#define APPL_FreeMailboxBuffer(pointer) 
#endif

/* STRUCT_PACKED: Is defined after the typedef struct construct to pack the structures if necessary */
#define STRUCT_PACKED 

/* STRUCT_PACKED2: Is defined after the typedef struct {} construct to pack the structures if necessary */
#define STRUCT_PACKED2 


/*-----------------------------------------------------------------------------------------
------    
------    Application Specific Defines
------    
-----------------------------------------------------------------------------------------*/

/* MAX_DIAG_MSG: Number of diagnosis message ringbuffer */
#define MAX_DIAG_MSG                              0x14

/* MAX_EMERGENCIES: Number of emergencies supported in parallel */
#define MAX_EMERGENCIES                           0x1

/* MAX_FILE_SIZE: Maximum file size */
#define MAX_FILE_SIZE                             0x500

/* VENDOR_ID: Object 0x1018 SI1 (Vendor ID) 
An unique EtherCAT Vendor ID is required.Please find your ID here http://www.ethercat.org/en/vendor_id_list.html.
If your company is not listet assign an ID at http://www.ethercat.org/memberarea/vendor_id.asp */
#define VENDOR_ID                                 0x0000177A

/* PRODUCT_CODE: Object 0x1018 SI2 (Product code) */

#define PRODUCT_CODE                              0x00000001


/* REVISION_NUMBER: Object 0x1018 SI3 (Revision number) */
#if CiA402_DEVICE
#define REVISION_NUMBER                           0x101070
#elif EL9800_APPLICATION && _PIC18
#define REVISION_NUMBER                           0x10070
#elif EL9800_APPLICATION && _PIC24
#define REVISION_NUMBER                           0x100070
#elif FC1100_HW
#define REVISION_NUMBER                           0x00100004
#elif MCI_HW
#define REVISION_NUMBER                           0x10082
#else
#define REVISION_NUMBER                           0x00010001
#endif

/* SERIAL_NUMBER: Object 0x1018 SI4 (Serial number) */
#define SERIAL_NUMBER                             0x0

/* DEVICE_PROFILE_TYPE: Device type of the slave (Object 0x1000)  */
#if CiA402_DEVICE
#define DEVICE_PROFILE_TYPE                       0x00020192
#else
#define DEVICE_PROFILE_TYPE                       0x1389
#endif

/* DEVICE_NAME: Name of the slave (Object 0x1008) */
#define DEVICE_NAME                               "EA7000"


/* DEVICE_NAME_LEN: Length of 'DEVICE_NAME' */
#define DEVICE_NAME_LEN                           0x9


/* DEVICE_HW_VERSION: Hardware version of the slave (Object 0x1009) */
#if _PIC24
#define DEVICE_HW_VERSION                         "EL9800.4"
#elif _PIC18
#define DEVICE_HW_VERSION                         "EL9800.2"
#elif FC1100_HW
#define DEVICE_HW_VERSION                         "FC1100"
#else
#define DEVICE_HW_VERSION                         "EA7000.2"
#endif

/* DEVICE_HW_VERSION_LEN: Length of 'DEVICE_HW_VERSION' including '\0' */
#if FC1100_HW
#define DEVICE_HW_VERSION_LEN                     6
#else
#define DEVICE_HW_VERSION_LEN                     8
#endif

/* DEVICE_SW_VERSION: Software version of the slave (Object 0x100A) */
#define DEVICE_SW_VERSION                         "2.00"

/* DEVICE_SW_VERSION_LEN: Length of 'DEVICE_SW_VERSION' including '\0' */
#define DEVICE_SW_VERSION_LEN                     5

/* MIN_PD_WRITE_ADDRESS: Minimum address for the process output data (Sync Manager 2)
inside the application memory of the EtherCAT Slave Controller which could be set by the master */
#define MIN_PD_WRITE_ADDRESS                      0x1000

/* MAX_PD_WRITE_ADDRESS: Maximum address for the process output data (Sync Manager 2)
inside the application memory of the EtherCAT Slave Controller which could be set by the master */
#define MAX_PD_WRITE_ADDRESS                      0x2000

/* MIN_PD_READ_ADDRESS: Minimum address for the process input data (Sync Manager 3)
inside the application memory of the EtherCAT Slave Controller which could be set by the master */
#define MIN_PD_READ_ADDRESS                       0x1000

/* MAX_PD_READ_ADDRESS: Maximum address for the process input data (Sync Manager 3)
inside the application memory of the EtherCAT Slave Controller which could be set by the master */
#define MAX_PD_READ_ADDRESS                       0x2000

/* MIN_MBX_SIZE: Minimum mailbox size (Sync Manager 0 and 1) which could be set by the master. The SSC don't support fragmneted SDO info objec/entry service => at least entry info including 12byte name shall fit in the mailbox buffer */
#define MIN_MBX_SIZE                              0x0022

/* MAX_MBX_SIZE: Maximum mailbox size (Sync Manager 0 and 1) which could be set by the master */
#define MAX_MBX_SIZE                              0x0500                   // ÐÞ¸Ä

/* MIN_MBX_WRITE_ADDRESS: Minimum address for the write (receive) mailbox (Sync Manager 0) */
#define MIN_MBX_WRITE_ADDRESS                     0x1000

/* MAX_MBX_WRITE_ADDRESS: Maximum address for the write (receive) mailbox (Sync Manager 0) */
#define MAX_MBX_WRITE_ADDRESS                     0x2000

/* MAX_PD_INPUT_SIZE: Maximum size of the process input data (Sync Manager 3) for cyclic exchange */
#define MAX_PD_INPUT_SIZE                         0x0244

/* MIN_MBX_READ_ADDRESS: Minimum address for the read (send) mailbox (Sync Manager 1) */
#define MIN_MBX_READ_ADDRESS                      0x1000

/* MAX_MBX_READ_ADDRESS: Maximum address for the read (send) mailbox (Sync Manager 1) */
#define MAX_MBX_READ_ADDRESS                      0x2000

/* MAX_PD_OUTPUT_SIZE: Maximum size of the process output data (Sync Manager 2) for cyclic exchange */
#define MAX_PD_OUTPUT_SIZE                        0x244

/* MIN_PD_CYCLE_TIME: Minimum cycle time in ns the slave is supporting 
(entry 0x1C32:05 or entry 0x1C33:05) */
#define MIN_PD_CYCLE_TIME                         0x7A120

/* MAX_PD_CYCLE_TIME: Maximum cycle time in ns the slave is supporting */
#define MAX_PD_CYCLE_TIME                         0xC3500000

/* PD_OUTPUT_DELAY_TIME: Minimum output delay time in ns the slave is supporting (entry 0x1C32:09) */
#define PD_OUTPUT_DELAY_TIME                      0x0

/* PD_OUTPUT_CALC_AND_COPY_TIME: Output calc+copy time in ns the slave is supporting (entry 0x1C32:06) */
#define PD_OUTPUT_CALC_AND_COPY_TIME              0x0

/* PD_INPUT_CALC_AND_COPY_TIME: Input calc+copy time in ns the slave is supporting (entry 0x1C33:06) */
#define PD_INPUT_CALC_AND_COPY_TIME               0x0

/* PD_INPUT_DELAY_TIME: Input delay time in ns the slave is supporting (entry 0x1C33:09) */
#define PD_INPUT_DELAY_TIME                       0x0



/*-----------------------------------------------------------------------------------------
------    
------    Test Configuration Defines
------    
-----------------------------------------------------------------------------------------*/

#if MCI_HW && EL9800_HW
#error Select only one PDI. If the the MCI interface on the EL9800 platform is required select "MCI_HW"
#endif

#if EL9800_HW && FC1100_HW
#error Select only one predefined hardware platform
#endif

#if EL9800_HW && !EL9800_APPLICATION && !CiA402_DEVICE
#warning To enable EL9800 process data (LEDs, Switches and Analog Input) enable EL9800_Application
#endif

#if EL9800_HW && !_PIC24 && !_PIC18
#warning EL9800_HW is enabled and no PIC is selected => the SPI connector TP204/J204 shall be used to connect to host controller. If the onboard MCI connector (TP208/J208) is required enable MCI_HW
#endif

#if FC1100_HW && !MCI_HW
#error If FC1100_HW is enabled MCI_HW need also be enabled, FC1100 requires generic MCI functions
#endif

#if FC1100_HW && AL_EVENT_ENABLED
#error The FC1100_HW configuration does not support PDI interrupt by default
#endif

#if _PIC18 && _PIC24
#error Select only one PIC
#endif

#if _PIC18 && !STATIC_OBJECT_DIC
#error The PIC18 configuration requires a static object dictionary
#endif

#if _PIC18 && !EL9800_HW
#error EL9800HW shall be enabled if PIC18 is set (confiuration for EL9800_2)
#endif

#if _PIC24 && !EL9800_HW
#error EL9800HW shall be enabled if PIC24 is set (confiuration for EL9800_4)
#endif

#if EXT_DEBUGER_INTERFACE && !_PIC24
#warning The define "EXT_DEBUGER_INTERFACE" is only required for EL9800 PIC24 platforms
#endif

#if ECAT_TIMER_INT && _PIC18
#error The PIC18 configuration does not support timer interrupts by default
#endif

#if DC_SUPPORTED && (_PIC18 || FC1100_HW)
#error The configuration for "FC1100_HW" and "_PIC18" does not support DC synchronisation by default
#endif

#if LEDS_SUPPORTED && _PIC18
#error The PIC18 platform (EL9800_2) does not support status LEDs
#endif

#if SEGMENTED_SDO_SUPPORTED && _PIC18
#error The PIC18 configuration does not support segmented SDO
#endif

#if MAILBOX_QUEUE && _PIC18
#error The PIC18 configuration does not support mailbox queue
#endif

#if EL9800_APPLICATION && !EL9800_HW
#error EL9800_HW shall be enabled if EL9800_Application is set
#endif

#if EL9800_APPLICATION && CiA402_DEVICE
#error EL9800_Application and CiA402_Device excludes each other
#endif

#if VOE_SUPPORTED 
#warning VoE mailbox functions and structs need to be implemented and defined
#endif

#if BOOTSTRAPMODE_SUPPORTED && !FOE_SUPPORTED
#error FoE should be enabled, if Bootstrap state is supported 
#endif

#if AOE_SUPPORTED && !MAILBOX_QUEUE
#error AoE requires mailbox queue support
#endif

#if DIAGNOSIS_SUPPORTED && _PIC18
#error PIC18 configuration does not support diagnosis messages
#endif

#if DIAGNOSIS_SUPPORTED &&  !COE_SUPPORTED
#error Diagnosis history requires CoE support
#endif

#if EMERGENCY_SUPPORTED && !COE_SUPPORTED && !SOE_SUPPORTED
#error CoE or SoE shall be enabled if Emergency support is set
#endif

#if FOE_SAVE_FILES && !FOE_SUPPORTED
#error FoE shall be enabled if FoE save files is set
#endif

#if CiA402_DEVICE && !COE_SUPPORTED
#error CoE shall be enabled if CiA402Device set
#endif

#if COMPLETE_ACCESS_SUPPORTED && !COE_SUPPORTED
#error CoE shall be enabled if complete access is set
#endif

#if SEGMENTED_SDO_SUPPORTED && !COE_SUPPORTED
#error CoE shall be enabled if segmented SDO access is set
#endif

#if SDO_RES_INTERFACE && !COE_SUPPORTED
#error CoE shall be enabled if SDO response interface is set
#endif

#if BACKUP_PARAMETER_SUPPORTED && !COE_SUPPORTED
#error CoE shall be enabled if Backup Parameter is set
#endif

#if DIAGNOSIS_SUPPORTED && !COE_SUPPORTED
#error CoE shall be enabled if diagnosis history (0x10F3) is set
#endif


#endif // _ECATDEF_H_

