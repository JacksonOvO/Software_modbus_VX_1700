/*-----------------------------------------------------------------------------------------
------
------    Description
------    
------    fc1100hw.h
------
------    Specific functions for FC1100 hardware
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifndef _WIN32_WINNT            // Specifies that the minimum required platform is Windows Vista.
#define _WIN32_WINNT 0x0600     // Change this to the appropriate value to target other versions of Windows.
#endif

/*-----------------------------------------------------------------------------------------
------  
------    Timer 
------    
-----------------------------------------------------------------------------------------*/
#define ECAT_TIMER_INC_P_MS        0x1


/*-----------------------------------------------------------------------------------------
------  
------    exported functions 
------    
-----------------------------------------------------------------------------------------*/
#ifdef _FC1100_
    #define PROTO 
#else 
    #define PROTO extern
#endif

PROTO UINT16 * GetFc1100Pointer(void);
PROTO void FreeFc1100Handle(void);
PROTO BOOL InitSystemEvents(void);
PROTO void FreeTimerResources(void);
PROTO UINT16 HW_GetTimerRegister(void);
PROTO void HW_ClearTimerRegister(void);

#undef PROTO
