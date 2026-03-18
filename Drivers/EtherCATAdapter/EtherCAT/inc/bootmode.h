/*-----------------------------------------------------------------------------------------
------    
------    bootmode.h
------
-----------------------------------------------------------------------------------------*/

#if BOOTSTRAPMODE_SUPPORTED

#if _BOOTMODE_
    #define PROTO 
#else 
    #define PROTO extern
#endif
/*-----------------------------------------------------------------------------------------
------  
------    function prototypes
------    
-----------------------------------------------------------------------------------------*/
PROTO    void BL_Start( UINT8 State);
PROTO    void BL_StartDownload(UINT32 password);
PROTO   UINT16 BL_Data(UINT16 *pData,UINT16 Size);

#endif //#if BOOTSTRAPMODE_SUPPORTED
