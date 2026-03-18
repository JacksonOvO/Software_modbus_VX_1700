/*-----------------------------------------------------------------------------------------
------
------    Description
------    
------    el9800appl.h
------
------    EL9800 specific objects 
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifdef _EVALBOARD_
    #define PROTO
#else
    #define PROTO extern
#endif

#if EL9800_APPLICATION
/*-----------------------------------------------------------------------------------------
------    
------    Eval board specific objects
------    
-----------------------------------------------------------------------------------------*/

/******************************************************************************
*                    Object 0x1601: digital output RxPDO
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1601[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 001: SubIndex 001 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 002: SubIndex 002 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 003: SubIndex 003 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 004: SubIndex 004 */
#if _PIC24
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 005: SubIndex 005 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 006: SubIndex 006 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 007: SubIndex 007 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 008: SubIndex 008 */
#endif
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}}; /* SubIndex 009: SubIndex 009 */

OBJCONST UCHAR OBJMEM aName0x1601[] = "DO RxPDO-Map\000\377";
#endif //#ifdef _OBJD_

typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
#if _PIC24
   UINT32   aEntries[9];
#else
   UINT32   aEntries[5];
#endif
} STRUCT_PACKED2
TOBJ1601;

PROTO TOBJ1601 sDORxPDOMap
#ifdef _EVALBOARD_
#if _PIC24
 = {9, {0x70100101, 0x70100201, 0x70100301, 0x70100401,0x70100501, 0x70100601, 0x70100701, 0x70100801, 0x08}}
#else
 = {5, {0x70100101, 0x70100201, 0x70100301, 0x70100401, 0x0C}}
#endif
#endif
;


/******************************************************************************
*                    Object 0x1A00: digital input TxPDO
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1A00[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 001: SubIndex 001 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 002: SubIndex 002 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 003: SubIndex 003 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 004: SubIndex 004 */
#if _PIC24
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 005: SubIndex 005 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 006: SubIndex 006 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 007: SubIndex 007 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 008: SubIndex 008 */
#endif
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}}; /* SubIndex 009: SubIndex 009 */
OBJCONST UCHAR OBJMEM aName0x1A00[] = "DI TxPDO-Map\000\377";
#endif //#ifdef _OBJD_

typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
#if _PIC24
   UINT32   aEntries[9];
#else
    UINT32   aEntries[5];
#endif
} STRUCT_PACKED2
TOBJ1A00;

PROTO TOBJ1A00 sDITxPDOMap
#ifdef _EVALBOARD_
#if _PIC24
 = {9, {0x60000101, 0x60000201, 0x60000301, 0x60000401,0x60000501, 0x60000601, 0x60000701, 0x60000801, 0x08}}
#else
 = {5, {0x60000101, 0x60000201, 0x60000301, 0x60000401, 0x0C}}
#endif
#endif
;


/******************************************************************************
*                    Object 0x1A02: analog input TxPDO
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1A02[9] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 001: SubIndex 001 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 002: SubIndex 002 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 003: SubIndex 003 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 004: SubIndex 004 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 005: SubIndex 005 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 006: SubIndex 006 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}, /* SubIndex 007: SubIndex 007 */
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}}; /* SubIndex 008: SubIndex 008 */
OBJCONST UCHAR OBJMEM aName0x1A02[] = "AI TxPDO-Map\000\377";
#endif //#ifdef _OBJD_

typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   UINT32   aEntries[8];
} STRUCT_PACKED2
TOBJ1A02;
PROTO TOBJ1A02 sAITxPDOMap

#ifdef _EVALBOARD_
= {8, {0x60200101, 0x60200201, 0x60200302, 0x60200502, 0x08, 0x18020701, 0x18020901, 0x60201110}}
#endif
;


/******************************************************************************
*                    Object 0x1C12: RxPDO assignment
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1C12[2] = {
   {DEFTYPE_UNSIGNED8, 0x08, ACCESS_READ},
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ}};
OBJCONST UCHAR OBJMEM aName0x1C12[] = "RxPDO assign";
#endif //#ifdef _OBJD_

typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   UINT16   aEntries[1];
} STRUCT_PACKED2
TOBJ1C12;

PROTO TOBJ1C12 sRxPDOassign
#ifdef _EVALBOARD_
= {0x01, {0x1601}}
#endif
;


/******************************************************************************
*                    Object 0x1C13: TxPDO assignment
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1C13[3] = {
   {DEFTYPE_UNSIGNED8, 0x08, ACCESS_READ},
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ},
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ}};
OBJCONST UCHAR OBJMEM aName0x1C13[] = "TxPDO assign";
#endif //#ifdef _OBJD_

typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   UINT16   aEntries[2];
} STRUCT_PACKED2
TOBJ1C13;


PROTO TOBJ1C13 sTxPDOassign
#ifdef _EVALBOARD_
= {0x02, {0x1A00, 0x1A02}}
#endif
;


/******************************************************************************
*                    Object 0x6000: digital input object
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6000[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 001: Switch 1 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 002: Switch 2 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 003: Switch 3 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 004: Switch 4 */
#if _PIC24
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 005: Switch 5 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 006: Switch 6 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 007: Switch 7 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 008: Switch 8 */
   {0x0000, 0x08, 0}}; /* Subindex 009 for align */
OBJCONST UCHAR OBJMEM aName0x6000[] = "DI Inputs\000Switch 1\000Switch 2\000Switch 3\000Switch 4\000Switch 5\000Switch 6\000Switch 7\000Switch 8\000\000\377";
#else
   {0x0000, 0x0C, 0}}; /* Subindex 005 for align */
OBJCONST UCHAR OBJMEM aName0x6000[] = "DI Inputs\000Switch 1\000Switch 2\000Switch 3\000Switch 4\000\000\377";
#endif
#endif //#ifdef _OBJD_

   typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   BOOLEAN(bSwitch1);
   BOOLEAN(bSwitch2);
   BOOLEAN(bSwitch3);
   BOOLEAN(bSwitch4);
#if _PIC24
   BOOLEAN(bSwitch5);
   BOOLEAN(bSwitch6);
   BOOLEAN(bSwitch7);
   BOOLEAN(bSwitch8);
   ALIGN8(SubIndex009)
#else
   ALIGN12(SubIndex005)
#endif
} STRUCT_PACKED2
TOBJ6000;

PROTO TOBJ6000 sDIInputs
#ifdef _EVALBOARD_
#if _PIC24
= {8, 0x00, 0x00, 0x00, 0x00,0x00, 0x00, 0x00, 0x00, 0}
#else
 = {4, 0x00, 0x00, 0x00, 0x00, 0, 0}
#endif
#endif
;


/******************************************************************************
*                    Object 0x6020: analog input object
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6020[18] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 001: Underrange */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 002: Overrange */
   {DEFTYPE_BIT2, 0x02, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 003: Limit 1 */
   {0x0000, 0, 0}, /* Subindex 004 doesn't exist */
   {DEFTYPE_BIT2, 0x02, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 005: Limit 2 */
   {0x0000, 0, 0}, /* Subindex 006 doesn't exist */
   {0x0000, 0x08, 0}, /* Subindex 007 for align */
   {0x0000, 0, 0}, /* Subindex 008 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 009 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 010 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 011 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 012 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 013 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 014 doesn't exist */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 015: TxPDO State */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_TXPDOMAPPING}, /* SubIndex 016: TxPDO Toggle */
   {DEFTYPE_INTEGER16, 0x10, ACCESS_READ | OBJACCESS_TXPDOMAPPING}}; /* SubIndex 017: Analog input */
OBJCONST UCHAR OBJMEM aName0x6020[] = "AI Inputs\000Underrange\000Overrange\000Limit 1\000\000Limit 2\000\000\000\000\000\000\000\000\000\000TxPDO State\000TxPDO Toggle\000Analog input\000\377";
#endif //#ifdef _OBJD_

typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   BOOLEAN(bUnderrange);
   BOOLEAN(bOverrange);
   BIT2(b2Limit1);
   BIT2(b2Limit2);
   ALIGN2(SubIndex007)
   ALIGN6(SubIndex009)
   BOOLEAN(bTxPDOState);
   BOOLEAN(bTxPDOToggle);
   INT16   i16Analoginput;
} STRUCT_PACKED2
TOBJ6020;

PROTO TOBJ6020 sAIInputs
#ifdef _EVALBOARD_
= {17, 0x00, 0x00, 0x00, 0x00, 0, 0, 0x00, 0x00, 0x7FFF}
#endif
;


/******************************************************************************
*                    Object 0x7010: digital output object
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x7010[] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 001: LED 1 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 002: LED 2 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 003: LED 3 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 004: LED 4 */
#if _PIC24
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 005: LED 5 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 006: LED 6 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 007: LED 7 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READ | OBJACCESS_RXPDOMAPPING}, /* SubIndex 008: LED 8 */
   {0x0000, 0x08, 0}}; /* Subindex 008 for align */
OBJCONST UCHAR OBJMEM aName0x7010[] = "DO Outputs\000LED 1\000LED 2\000LED 3\000LED 4\000LED 5\000LED 6\000LED 7\000LED 8\000\000\377";
#else
   {0x0000, 0x0C, 0}}; /* Subindex 005 for align */
OBJCONST UCHAR OBJMEM aName0x7010[] = "DO Outputs\000LED 1\000LED 2\000LED 3\000LED 4\000\000\377";
#endif
#endif //#ifdef _OBJD_


typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   BOOLEAN(bLED1);
   BOOLEAN(bLED2);
   BOOLEAN(bLED3);
   BOOLEAN(bLED4);
#if _PIC24
   BOOLEAN(bLED5);
   BOOLEAN(bLED6);
   BOOLEAN(bLED7);
   BOOLEAN(bLED8);
   ALIGN8(SubIndex008)
#else
   ALIGN12(SubIndex005)
#endif
} STRUCT_PACKED2
TOBJ7010;

PROTO TOBJ7010 sDOOutputs 
#ifdef _EVALBOARD_
#if _PIC24
= {8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0}
#else
 = {4, 0x00, 0x00, 0x00, 0x00, 0, 0}
#endif
#endif
;


/******************************************************************************
*                    Object 0x8020: analog input settings object
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x8020[21] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}, /* SubIndex 001: Enable user scale */
   {0x0800, 0x03, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}, /* SubIndex 002: Presentation */
   {0x0000, 0, 0}, /* Subindex 003 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 004 doesn't exist */
   {0x0000, 0x02, 0}, /* Subindex 005 for align */
   {0x0000, 0, 0}, /* Subindex 006 doesn't exist */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}, /* SubIndex 007: Enable limit 1 */
   {DEFTYPE_BOOLEAN, 0x01, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}, /* SubIndex 008: Enable limit 2 */
   {0x0000, 0x08, 0}, /* Subindex 009 for align */
   {0x0000, 0, 0}, /* Subindex 010 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 011 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 012 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 013 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 014 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 015 doesn't exist */
   {0x0000, 0, 0}, /* Subindex 016 doesn't exist */
   {DEFTYPE_INTEGER16, 0x10, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}, /* SubIndex 017: Offset */
   {DEFTYPE_INTEGER32, 0x20, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}, /* SubIndex 018: Gain */
   {DEFTYPE_INTEGER16, 0x10, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}, /* SubIndex 019: Limit 1 */
   {DEFTYPE_INTEGER16, 0x10, ACCESS_READWRITE | OBJACCESS_BACKUP | OBJACCESS_SETTINGS}}; /* SubIndex 020: Limit 2 */
OBJCONST UCHAR OBJMEM aName0x8020[] = "AI Settings\000Enable user scale\000Presentation\000\000\000\000\000Enable limit 1\000Enable limit 2\000\000\000\000\000\000\000\000\000Offset\000Gain\000Limit 1\000Limit 2\000\377";
#endif //#ifdef _OBJD_

typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   BOOLEAN(bEnableuserscale);
   BIT3(b3Presentation);
   ALIGN2(SubIndex005)
   BOOLEAN(bEnablelimit1);
   BOOLEAN(bEnablelimit2);
   ALIGN8(SubIndex009)
   INT16   i16Offset;
   INT32   i32Gain;
   INT16   i16Limit1;
   INT16   i16Limit2;
} STRUCT_PACKED2
TOBJ8020;

PROTO TOBJ8020 sAISettings
#ifdef _EVALBOARD_
= {20, 0x00, 0x00, 0, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00}
#endif
;

/******************************************************************************
*                    Object 0xF000
******************************************************************************/
typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   UINT16   u16Moduleindexdistance;
   UINT16   u16Maximumnumberofmodules;
} STRUCT_PACKED2
TOBJF000;

PROTO TOBJF000 sModulardeviceprofile
#ifdef _EVALBOARD_
= {2, 0x10, 0x03}
#endif
;
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xF000[3] = {
   {DEFTYPE_UNSIGNED8, 0x8, ACCESS_READ }, /* Subindex 000 */
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ}, /* SubIndex 001: Module index distance */
   {DEFTYPE_UNSIGNED16, 0x10, ACCESS_READ}}; /* SubIndex 002: Maximum number of modules */
OBJCONST UCHAR OBJMEM aName0xF000[] = "Modular device profile\000Module index distance\000Maximum number of modules\000\377";
#endif

/******************************************************************************
*                    Object 0xF010: 
******************************************************************************/
typedef struct STRUCT_PACKED {
   UINT16   u16SubIndex0;
   UINT32   aEntries[3];
} STRUCT_PACKED2
TOBJF010;

PROTO TOBJF010 sModulelist
#ifdef _EVALBOARD_
= {0x03,{0x64, 0xC8, 0x12C}}
#endif
;

#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0xF010[] = {
   {DEFTYPE_UNSIGNED8, 0x08, ACCESS_READ},
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ},
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ},
   {DEFTYPE_UNSIGNED32, 0x20, ACCESS_READ}};
OBJCONST UCHAR OBJMEM aName0xF010[] = "Module list";



#if !STATIC_OBJECT_DIC
/*if _PIC18 is enabled the object dictionary is fixed defined in coeappl.c*/
TOBJECT    OBJMEM EL9800ObjDic[] = {
   /* Object 0x1601 */
   {NULL,NULL,  0x1601, {DEFTYPE_PDOMAPPING, 8 | (OBJCODE_REC << 8)}, asEntryDesc0x1601, aName0x1601, &sDORxPDOMap, NULL, NULL, 0x0000 },
   /* Object 0x1A00 */
   {NULL,NULL,   0x1A00, {DEFTYPE_PDOMAPPING, 9 | (OBJCODE_REC << 8)}, asEntryDesc0x1A00, aName0x1A00, &sDITxPDOMap, NULL, NULL, 0x0000 },
   /* Object 0x1A02 */
   {NULL,NULL,   0x1A02, {DEFTYPE_PDOMAPPING, 8 | (OBJCODE_REC << 8)}, asEntryDesc0x1A02, aName0x1A02, &sAITxPDOMap, NULL, NULL, 0x0000 },
    /* Object 0x1C12 */
   {NULL,NULL,   0x1C12, {DEFTYPE_UNSIGNED16, 1 | (OBJCODE_ARR << 8)}, asEntryDesc0x1C12, aName0x1C12, &sRxPDOassign, NULL, NULL, 0x0000 },    
     /* Object 0x1C13 */
    {NULL,NULL,   0x1C13, {DEFTYPE_UNSIGNED16, 2 | (OBJCODE_ARR << 8)}, asEntryDesc0x1C13, aName0x1C13, &sTxPDOassign, NULL, NULL, 0x0000 },
   /* Object 0x6000 */
   {NULL,NULL,   0x6000, {DEFTYPE_RECORD, 8 | (OBJCODE_REC << 8)}, asEntryDesc0x6000, aName0x6000, &sDIInputs, NULL, NULL, 0x0000 },
   /* Object 0x6020 */
   {NULL,NULL,   0x6020, {DEFTYPE_RECORD, 17 | (OBJCODE_REC << 8)}, asEntryDesc0x6020, aName0x6020, &sAIInputs, NULL, NULL, 0x0000 },
   /* Object 0x7010 */
   {NULL,NULL,   0x7010, {DEFTYPE_RECORD, 8 | (OBJCODE_REC << 8)}, asEntryDesc0x7010, aName0x7010, &sDOOutputs, NULL, NULL, 0x0000 },
    /* Object 0x8020 */
   {NULL,NULL,   0x8020, {DEFTYPE_RECORD, 20 | (OBJCODE_REC << 8)}, asEntryDesc0x8020, aName0x8020, &sAISettings, OBJ_ReadSettings, OBJ_WriteSettings, 0x0008 },
    /* Object 0xF000 */
   {NULL,NULL,   0xF000, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0xF000, aName0xF000, &sModulardeviceprofile, NULL, NULL, 0x0000 },
   /* Object 0xF010 */
   {NULL,NULL,   0xF010, {DEFTYPE_UNSIGNED32, 3 | (OBJCODE_ARR << 8)}, asEntryDesc0xF010, aName0xF010, &sModulelist, NULL, NULL, 0x0000 },
   {NULL,NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL}};
#endif //#if !STATIC_OBJECT_DIC
#endif    //#ifdef _OBJD_

PROTO void EL9800_Application(void);
#endif //#if EL9800_APPLICATION

#undef PROTO

