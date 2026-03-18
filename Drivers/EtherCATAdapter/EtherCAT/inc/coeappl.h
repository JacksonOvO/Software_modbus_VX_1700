/*-----------------------------------------------------------------------------------------
------
------    Description
------    
------    coeappl.h
------
------    CANopen over EtherCAT application example
------    
------
-----------------------------------------------------------------------------------------*/

#ifndef _COEAPPL_H_
#define _COEAPPL_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include    "sdoserv.h"
#include    "objdef.h"
/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/

#if _COEAPPL_
    #define PROTO
#else 
    #define PROTO extern
#endif

/*-----------------------------------------------------------------------------------------
------    
------    Global variables
------    
-----------------------------------------------------------------------------------------*/
 
/*-----------------------------------------------------------------------------------------
------  
------    Global functions
------    
-----------------------------------------------------------------------------------------*/
PROTO    void COE_ObjInit(void);
PROTO    void COE_Main(void);
#if !STATIC_OBJECT_DIC
PROTO UINT16 COE_ObjDictionaryInit(void);
//PROTO UINT16 COE_AddObjectToDic(TOBJECT OBJMEM * pNewObjEntry);
PROTO void COE_RemoveDicEntry(UINT16 index);
PROTO void COE_ClearObjDictionary(void);
#endif//#if !STATIC_OBJECT_DIC

#if SDO_RES_INTERFACE
PROTO UINT8 OBJ_WriteSettings( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
PROTO UINT8 OBJ_ReadSettings( UINT16 index, UINT8 subindex, UINT32 dataSize, UINT16 MBXMEM * pData, UINT8 bCompleteAccess );
#else
#define    OBJ_WriteSettings    NULL
#define    OBJ_ReadSettings    NULL
#endif
#undef PROTO

#endif //_COEAPPL_H_

