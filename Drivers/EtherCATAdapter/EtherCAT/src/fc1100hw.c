// SlaveSampleCode.cpp : Defines the entry point for the console application.
//



#ifdef _WIN32
#include <stdio.h>
#include <tchar.h>
#include "TcHelper.h"
#endif

#include "ecat_def.h"
#if FC1100_HW

#define _FC1100_
#include "fc1100hw.h"
#undef _FC1100_
#include "ecatappl.h"

UINT16 * pFc1100Device;
HANDLE gDoneEvent;
HANDLE hTimerQueue;

#if !ECAT_TIMER_INT 
UINT16 TimerCnt;
#endif

UINT16* GetFc1100Pointer(void)
{
    pFc1100Device = (UINT16*) MapESCPointer();
#ifdef _CONSOLE
    printf("device pointer:  %X.\r\n",pFc1100Device);
#endif
    return pFc1100Device;
}

void FreeFc1100Handle(void)
{
    UnmapESCPointer();
    pFc1100Device = NULL;
}

BOOL WINAPI ConsoleHandler(DWORD CEvent)
{
    switch(CEvent)
    {
    case CTRL_CLOSE_EVENT:
            bRunApplication = FALSE;
        break;
    }
    return TRUE;
}

VOID CALLBACK TimerRoutine(PVOID lpParam, BOOLEAN TimerOrWaitFired)
{
    
#if ECAT_TIMER_INT
    ECAT_CheckTimer();
#else
    TimerCnt++;
#endif
    SetEvent(gDoneEvent);
}

BOOL InitSystemEvents(void)
{
    BOOL Result =  FALSE;
    HANDLE hTimer = NULL;
    hTimerQueue = NULL;

    // Use an event object to track the TimerRoutine execution
    gDoneEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (NULL != gDoneEvent)
    {
        // Create the timer queue.
        hTimerQueue = CreateTimerQueue();
        if (NULL != hTimerQueue)
        {
            // Set a timer to call the timer routine in 10 seconds.
            if (CreateTimerQueueTimer( &hTimer, hTimerQueue, (WAITORTIMERCALLBACK)TimerRoutine, NULL , 1, 1, 0))
            {
                Result =  TRUE;
            }
        }
    }
#if !ECAT_TIMER_INT 
    TimerCnt = 0;
#endif

    if(Result == TRUE)
        Result =  SetConsoleCtrlHandler( (PHANDLER_ROUTINE)ConsoleHandler,TRUE);


    return Result;
}

void FreeTimerResources(void)
{
    CloseHandle(gDoneEvent);

    if(hTimerQueue != NULL)
    {
        // Delete all timers in the timer queue.
        if (!DeleteTimerQueue(hTimerQueue))
        {
#ifdef _CONSOLE
            printf("DeleteTimerQueue failed (%X)\n", GetLastError());
#endif
        }
    }

}

#if !ECAT_TIMER_INT
UINT16 HW_GetTimerRegister(void)
{
    return TimerCnt;
}

void HW_ClearTimerRegister(void)
{
    TimerCnt = 0;
}
#endif 

#endif //#if FC1100_HW

