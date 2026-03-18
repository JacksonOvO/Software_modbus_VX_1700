/*-----------------------------------------------------------------------------------------
------
------    Description
------    
------    sdoserv.h
------
------    SDO-Server definitions
------                                                                                                                                                                 ------
-----------------------------------------------------------------------------------------*/

#ifndef _SDOSERV_H_
#define _SDOSERV_H_

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/

#include "ecatcoe.h"

/*-----------------------------------------------------------------------------------------
------    
------    Defines and Types
------    
-----------------------------------------------------------------------------------------*/

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Error Codes
*/

#define    ERROR_SDOINVALIDCOMMAND        0x1101
#define    ERROR_SDOINVALIDHEADER        0x1102
#define    ERROR_SDONOTSUPPORTED        0x1103

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// SDO services
*/

#define    SDOHEADER_SIZEINDICATOR                    ((UINT8) 0x01)
#define    SDOHEADER_TRANSFERTYPE                    ((UINT8) 0x02)
#define    SDOHEADER_DATASETSIZE                    ((UINT8) 0x0C)
#define    SDOHEADER_COMPLETEACCESS                ((UINT8) 0x10)
#define    SDOHEADER_COMMAND                            ((UINT8) 0xE0)
#define    SDOHEADERSHIFT_SIZEINDICATOR            ((UINT8) 0)
#define    SDOHEADERSHIFT_TRANSFERTYPE            ((UINT8) 1)
#define    SDOHEADERSHIFT_DATASETSIZE                ((UINT8) 2)
#define    SDOHEADERSHIFT_INDEXACCESS                ((UINT8) 4)
#define    SDOHEADERSHIFT_COMMAND                    ((UINT8) 5)
#define    SDOSERVICE_SIZEINDICATOR                ((UINT8) 0x01)
#define    SDOSERVICE_TRANSFERTYPE                    ((UINT8) 0x02)
#define    SDOSERVICE_DATASETSIZESHIFT            ((UINT8) 2)
#define    SDOSERVICE_COMMANDSHIFT                    ((UINT8) 5)
#define    SDOSERVICE_INITIATEDOWNLOADREQ        ((UINT8) (0x01 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_INITIATEDOWNLOADRES        ((UINT8) (0x03 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_DOWNLOADSEGMENTREQ            ((UINT8) (0x00 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_DOWNLOADSEGMENTRES            ((UINT8) (0x01 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_INITIATEUPLOADREQ            ((UINT8) (0x02 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_INITIATEUPLOADRES            ((UINT8) (0x02 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_UPLOADSEGMENTREQ            ((UINT8) (0x03 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_UPLOADSEGMENTRES            ((UINT8) (0x00 << (SDOHEADERSHIFT_COMMAND)))
#define    SDOSERVICE_ABORTTRANSFER                ((UINT8) (((UINT8) 0x04) << (SDOHEADERSHIFT_COMMAND)))

///////////////////////////////////////////////////////////////////////////////////////////
/*/////////////////////////////////////////////////////////////////////////////////////////
//
// SDO structures
*/

///////////////////////////////////////////////////////////////////////////////////////////
// BASIC structures:

// initial service header:
typedef struct STRUCT_PACKED
{
#if BYTE_NOT_SUPPORTED
    UINT8 Sdo[2];
            #define            SDOHEADER_COMMANDOFFSET                0
            #define            SDOHEADER_INDEXLOOFFSET                0
            #define            SDOHEADER_INDEXHIOFFSET                1
            #define            SDOHEADER_SUBINDEXOFFSET            1
            #define            SDOHEADER_COMMANDMASK                0xFF
            #define            SDOHEADER_INDEXLOSHIFT                8
            #define            SDOHEADER_INDEXHIMASK                0xFF
            #define            SDOHEADER_SUBINDEXSHIFT                8
#else
    UINT8 Sdo[4];
#if MOTOROLA_16BIT
            #define            SDOHEADER_COMMANDOFFSET                1
            #define            SDOHEADER_INDEXLOOFFSET                0
            #define            SDOHEADER_INDEXHIOFFSET                3
            #define            SDOHEADER_SUBINDEXOFFSET            2
#else
            #define            SDOHEADER_COMMANDOFFSET                0
            #define            SDOHEADER_INDEXLOOFFSET                1
            #define            SDOHEADER_INDEXHIOFFSET                2
            #define            SDOHEADER_SUBINDEXOFFSET            3
#endif
            #define            SDOHEADER_COMMANDMASK                0xFF
            #define            SDOHEADER_INDEXLOSHIFT                0
            #define            SDOHEADER_INDEXHIMASK                0xFF
            #define            SDOHEADER_SUBINDEXSHIFT                0
#endif
}STRUCT_PACKED2 
TINITSDOHEADER;

// complete initial service header: 
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TINITSDOHEADER        SdoHeader;
}STRUCT_PACKED2 
TINITSDOMBX;

// defines:
#define MAX_EXPEDITED_DATA            4
#define MIN_SEGMENTED_DATA            ((UINT16) 7)
#define EXPEDITED_FRAME_SIZE        ( SIZEOF( TCOEHEADER ) + SIZEOF( TINITSDOHEADER ) + (MAX_EXPEDITED_DATA) )
#define DOWNLOAD_NORM_REQ_SIZE    ( SIZEOF( TCOEHEADER ) + SIZEOF( TINITSDOHEADER ) + 4    )
/* HBu 06.02.06: names of defines changed */
/* HBu 21.03.06: the SDO_Download-Response has to have always 8 bytes */
#define DOWNLOAD_NORM_RES_SIZE    ( SIZEOF( TCOEHEADER ) + SIZEOF( TINITSDOHEADER ) + 4 )
#define UPLOAD_NORM_RES_SIZE        ( SIZEOF( TCOEHEADER ) + SIZEOF( TINITSDOHEADER ) + 4 )
#define SEGMENT_NORM_HEADER_SIZE    ( SIZEOF( TCOEHEADER ) + 1 )
#define SEGMENT_NORM_RES_SIZE        ( (SEGMENT_NORM_HEADER_SIZE) + (MIN_SEGMENTED_DATA) )
#define SEGMENT_MBX_SIZE            ( SIZEOF( UMBXHEADER ) + (SEGMENT_NORM_HEADER_SIZE) )
 
// segmented service header with data:
typedef struct STRUCT_PACKED
{
    UINT8        SegHeader;
                #define    SEGHEADER_NOMOREFOLLOWS            ((UINT8) 0x01)
                #define    SEGHEADER_SEGDATASIZE            ((UINT8) 0x0E)
                #define    SEGHEADER_TOGGLE                    ((UINT8) 0x10)
                #define    SEGHEADER_COMMAND                    ((UINT8) 0xE0)
                #define    SEGHEADERSHIFT_SEGDATASIZE        ((UINT8) 1)
                #define    SEGHEADERSHIFT_TOGGLE            ((UINT8) 4)
                #define    SEGHEADERSHIFT_COMMAND            ((UINT8) 5)
      UINT8    Data[(MAX_MBX_DATA_SIZE)-(SEGMENT_NORM_HEADER_SIZE)];
}STRUCT_PACKED2 
TSDOSEGHEADERDATA;

///////////////////////////////////////////////////////////////////////////////////////////
// DOWNLOAD service structures:

// expedited download request:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TINITSDOHEADER        SdoHeader;
  UINT16                    Data[(MAX_EXPEDITED_DATA) >> 1];
}STRUCT_PACKED2 
TINITSDODOWNLOADEXPREQMBX;

// normal download resquest: 
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TINITSDOHEADER        SdoHeader;
  UINT16                CompleteSize[2];
  UINT16                Data[(((MAX_MBX_DATA_SIZE)-(DOWNLOAD_NORM_REQ_SIZE)) >> 1)];
}STRUCT_PACKED2 
TINITSDODOWNLOADNORMREQMBX;

// expedited and normal download response:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TINITSDOHEADER        SdoHeader;
}STRUCT_PACKED2 
TINITSDODOWNLOADRESMBX;

// segmented download request:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TSDOSEGHEADERDATA     SdoHeader;    // data is included in header !
}STRUCT_PACKED2 
TDOWNLOADSDOSEGREQMBX;

// segmented download response:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  UINT8                     SegHeader;
}STRUCT_PACKED2 
TDOWNLOADSDOSEGRESMBX;


///////////////////////////////////////////////////////////////////////////////////////////
// UPLOAD service structures:

// expedited and normal upload request:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TINITSDOHEADER        SdoHeader;
}STRUCT_PACKED2 
TINITSDOUPLOADREQMBX;

// expedited upload response:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;    // 6 bytes
  TCOEHEADER            CoeHeader;    // 2 bytes
  TINITSDOHEADER        SdoHeader;    // 4 bytes
  UINT16                Data[((MAX_EXPEDITED_DATA) >> 1)];
}STRUCT_PACKED2 
TINITSDOUPLOADEXPRESMBX;
    
// normal upload response:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TINITSDOHEADER        SdoHeader;
  UINT16                CompleteSize[2];
  UINT16                Data[(((MAX_MBX_DATA_SIZE)-(UPLOAD_NORM_RES_SIZE)) >> 1)];
}STRUCT_PACKED2 
TINITSDOUPLOADNORMRESMBX;

// segmented upload request:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  UINT8                     SegHeader;
}STRUCT_PACKED2 
TUPLOADSDOSEGREQMBX;

// segmented upload response:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TSDOSEGHEADERDATA     SdoHeader;    // data is included in header ! 
}STRUCT_PACKED2 
TUPLOADSDOSEGRESMBX;

///////////////////////////////////////////////////////////////////////////////////////////
// ABORT service structure and defines:

// abort request:
typedef struct STRUCT_PACKED
{
  UMBXHEADER            MbxHeader;
  TCOEHEADER            CoeHeader;
  TINITSDOHEADER        SdoHeader;
  UINT32             AbortCode;
}STRUCT_PACKED2 
TABORTSDOTRANSFERREQMBX;

#define ABORT_NORM_RES_SIZE    ( SIZEOF( TCOEHEADER ) + SIZEOF( TINITSDOHEADER ) + 4 )

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// Abort codes
*/

#define ABORTIDX_TOGGLE_BIT_NOT_CHANGED                                            0x01
#define ABORTIDX_SDO_PROTOCOL_TIMEOUT                                            0x02
#define ABORTIDX_COMMAND_SPECIFIER_UNKNOWN                                        0x03
#define ABORTIDX_OUT_OF_MEMORY                                                    0x04
#define ABORTIDX_UNSUPPORTED_ACCESS                                                0x05
#define ABORTIDX_WRITE_ONLY_ENTRY                                                0x06
#define ABORTIDX_READ_ONLY_ENTRY                                                0x07
#define ABORTIDX_OBJECT_NOT_EXISTING                                            0x08
#define ABORTIDX_OBJECT_CANT_BE_PDOMAPPED                                         0x09
#define ABORTIDX_MAPPED_OBJECTS_EXCEED_PDO                                        0x0A
#define ABORTIDX_PARAM_IS_INCOMPATIBLE                                            0x0B
#define ABORTIDX_INTERNAL_DEVICE_INCOMPATIBILITY                                0x0C
#define ABORTIDX_HARDWARE_ERROR                                                    0x0D
#define ABORTIDX_PARAM_LENGTH_ERROR                                                0x0E
#define ABORTIDX_PARAM_LENGTH_TOO_LONG                                            0x0F
#define ABORTIDX_PARAM_LENGTH_TOO_SHORT                                            0x10
#define ABORTIDX_SUBINDEX_NOT_EXISTING                                            0x11
#define ABORTIDX_VALUE_EXCEEDED                                                    0x12
#define ABORTIDX_VALUE_TOO_GREAT                                                0x13
#define ABORTIDX_VALUE_TOO_SMALL                                                0x14
#define ABORTIDX_MAX_VALUE_IS_LESS_THAN_MIN_VALUE                                0x15
#define ABORTIDX_GENERAL_ERROR                                                    0x16
#define ABORTIDX_DATA_CANNOT_BE_READ_OR_STORED                                    0x17
#define ABORTIDX_DATA_CANNOT_BE_ACCESSED_BECAUSE_OF_LOCAL_CONTROL                0x18
#define ABORTIDX_IN_THIS_STATE_DATA_CANNOT_BE_READ_OR_STORED                    0x19
#define ABORTIDX_NO_OBJECT_DICTIONARY_IS_PRESENT                                0x1A
#define ABORTIDX_WORKING                                                        0xFF

#define ABORT_NOERROR                                                            0x00000000
#define ABORT_TOGGLE_BIT_NOT_CHANGED                                            0x05030000
#define ABORT_SDO_PROTOCOL_TIMEOUT                                                0x05040000
#define ABORT_COMMAND_SPECIFIER_UNKNOWN                                            0x05040001
#define ABORT_OUT_OF_MEMORY                                                        0x05040005
#define ABORT_UNSUPPORTED_ACCESS                                                0x06010000
#define ABORT_WRITE_ONLY_ENTRY                                                    0x06010001
#define ABORT_READ_ONLY_ENTRY                                                    0x06010002
#define ABORT_OBJECT_NOT_EXISTING                                                0x06020000
#define ABORT_OBJECT_CANT_BE_PDOMAPPED                                             0x06040041
#define ABORT_MAPPED_OBJECTS_EXCEED_PDO                                            0x06040042
#define ABORT_PARAM_IS_INCOMPATIBLE                                                0x06040043
#define ABORT_INTERNAL_DEVICE_INCOMPATIBILITY                                    0x06040047
#define ABORT_HARDWARE_ERROR                                                    0x06060000
#define ABORT_PARAM_LENGTH_ERROR                                                0x06070010
#define ABORT_PARAM_LENGTH_TOO_LONG                                                0x06070012
#define ABORT_PARAM_LENGTH_TOO_SHORT                                            0x06070013
#define ABORT_SUBINDEX_NOT_EXISTING                                                0x06090011
#define ABORT_VALUE_EXCEEDED                                                    0x06090030
#define ABORT_VALUE_TOO_GREAT                                                    0x06090031
#define ABORT_VALUE_TOO_SMALL                                                    0x06090032
#define ABORT_MAX_VALUE_IS_LESS_THAN_MIN_VALUE                                    0x06090036
#define ABORT_GENERAL_ERROR                                                        0x08000000
#define ABORT_DATA_CANNOT_BE_READ_OR_STORED                                        0x08000020
#define ABORT_DATA_CANNOT_BE_READ_OR_STORED_BECAUSE_OF_LOCAL_CONTROL            0x08000021
#define ABORT_DATA_CANNOT_BE_READ_OR_STORED_IN_THIS_STATE                        0x08000022
#define ABORT_NO_OBJECT_DICTIONARY_IS_PRESENT                                    0x08000023

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// SDO Information services
*/

#define    SDOINFOSERVICE_OBJDICTIONARYLIST_Q    0x01
#define    SDOINFOSERVICE_OBJDICTIONARYLIST_S    0x02
#define    SDOINFOSERVICE_OBJDESCRIPTION_Q         0x03
#define    SDOINFOSERVICE_OBJDESCRIPTION_S        0x04 
#define    SDOINFOSERVICE_ENTRYDESCRIPTION_Q     0x05
#define    SDOINFOSERVICE_ENTRYDESCRIPTION_S     0x06
#define    SDOINFOSERVICE_ERROR_Q                     0x07
#define    SDOINFOSERVICE_INCOMPLETE                 0x80

/*/////////////////////////////////////////////////////////////////////////////////////////
//
// SDO Information service structures:
*/

// SDO Information / Object Dictionary Lists:
typedef struct STRUCT_PACKED
{
    UINT16                ListType;
        #define    INFO_LIST_TYPE_LENGTH    0
        #define    INFO_LIST_TYPE_ALL        1
        #define    INFO_LIST_TYPE_RXPDO        2
        #define    INFO_LIST_TYPE_TXPDO        3
        #define    INFO_LIST_TYPE_BACKUP    4
        #define    INFO_LIST_TYPE_SET        5
        #define    INFO_LIST_TYPE_MAX        5
}STRUCT_PACKED2 
TSDOINFOLIST;

#define    OBJFLAGS_MAXSUBINDEXMASK    0x00FF            
#define    OBJFLAGS_MAXSUBINDEXSHIFT    0            
#define    OBJFLAGS_OBJCODEMASK            0x0F00            
#define    OBJFLAGS_OBJCODESHIFT        8            
#define    OBJCODE_VAR                    0x07
#define    OBJCODE_ARR                    0x08
#define    OBJCODE_REC                    0x09

typedef struct STRUCT_PACKED
{
        UINT16            DataType;            // refer to data type index
        UINT16            ObjFlags;
#if MOTOROLA_FORMAT
                            #define    OBJFLAGS_MAXSUBINDEXMASK    0xFF00            
                            #define    OBJFLAGS_MAXSUBINDEXSHIFT    8            
                            #define    OBJFLAGS_OBJCODEMASK            0x000F            
                            #define    OBJFLAGS_OBJCODESHIFT        0            
#else
                            
#endif
                                
//        char                Name[];                // rest of mailbox data
}STRUCT_PACKED2 
TSDOINFOOBJDESC;
typedef struct STRUCT_PACKED TETHERCAT_SDO_INFO_OBJ 
{
    UINT16                    Index;
    TSDOINFOOBJDESC    Res;
}STRUCT_PACKED2 
TSDOINFOOBJ, *PTSDOINFOOBJ;
#define    ACCESS_READWRITE            0x003F
#define    ACCESS_READ                    0x0007
#define    ACCESS_READ_PREOP            0x0001
#define    ACCESS_READ_SAFEOP        0x0002
#define    ACCESS_READ_OP                0x0004
#define    ACCESS_WRITE                0x0038
#define    ACCESS_WRITE_PREOP        0x0008
#define    ACCESS_WRITE_SAFEOP        0x0010
#define    ACCESS_WRITE_OP            0x0020
#define    OBJACCESS_NOPDOMAPPING    0x0000
#define    OBJACCESS_RXPDOMAPPING    0x0040
#define    OBJACCESS_TXPDOMAPPING    0x0080
#define    OBJACCESS_BACKUP            0x0100
#define    OBJACCESS_SETTINGS        0x0200
#define    OBJACCESS_SAFEINPUTS        0x0400
#define    OBJACCESS_SAFEOUTPUTS    0x0800
#define    OBJACCESS_SAFEPARAMETER    0x1000

// SDO Information / Entry Description:
typedef struct STRUCT_PACKED
{
    UINT16                DataType;                // refer to data type index
    UINT16                BitLength;
    UINT16                ObjAccess;                // Bit 0: Read Access in Pre-Op
                                                // Bit 1: Read Access in Safe-Op
                                                // Bit 2: Read Access in Op
                                                // Bit 3: Write Access in Pre-Op
                                                // Bit 4: Write Access in Safe-Op
                                                // Bit 5: Write Access in Op
                                                // Bit 6: mapbar in RxPDO
                                                // Bit 7: mapbar in TxPDO
                                                // Bit 8: entry will be included in backup
                                                // Bit 9: entry will be included in settings

            
//        UINT16            UnitType;                // optional if bit3 of valueInfo
//        UINT8                DefaultValue[];        // optional if bit4 of valueInfo
//        UINT8                MinValue[];                // optional if bit5 of valueInfo
//        UINT8                MaxValue[];                // optional if bit6 of valueInfo
//        char                Desc[];                    // rest of mailbox data
}STRUCT_PACKED2 
TSDOINFOENTRYDESC;

// ObjCategory values:
#define    OBJ_OPTIONAL                0x00
#define    OBJ_MANDATORY              0x01

#define SIZEOF_MAXVALUEINFO        26            // 2 Bytes UnitType + ( 3 * DEFTYPE_REAL64 ) 

typedef struct STRUCT_PACKED
{
    UINT16                Index;
    union STRUCT_PACKED
    {
#if BYTE_NOT_SUPPORTED
        UINT8                b[1];
                            #define    ENTRY_OFFS_SUBINDEX        0
                            #define    ENTRY_OFFS_VALUEINFO        0
                            #define    ENTRY_MASK_SUBINDEX        0x00FF
                            #define    ENTRY_MASK_VALUEINFO        0xFF00
#else
        UINT8                b[2];
#if MOTOROLA_16BIT
                            #define    ENTRY_OFFS_SUBINDEX        1
                            #define    ENTRY_OFFS_VALUEINFO        0
#else
                            #define    ENTRY_OFFS_SUBINDEX        0
                            #define    ENTRY_OFFS_VALUEINFO        1
#endif
#endif
        UINT16            w;
    }STRUCT_PACKED2 
    Info;
    TSDOINFOENTRYDESC    Res;
}STRUCT_PACKED2 
TSDOINFOENTRY;

// SDO Information / Error:
typedef struct STRUCT_PACKED
{
    UINT32                ErrorCode;
//    char                    ErrorText[];
}STRUCT_PACKED2 
TSDOINFOERROR;


// SDO Information / Header
typedef struct STRUCT_PACKED
{
    union STRUCT_PACKED
    {
#if BYTE_NOT_SUPPORTED
        UINT8        b[1];
                    #define    INFOHEAD_OFFS_OPCODE                    0
#else
        UINT8        b[2];
#if MOTOROLA_16BIT
                    #define    INFOHEAD_OFFS_OPCODE                    1
#else
                    #define    INFOHEAD_OFFS_OPCODE                    0
#endif
#endif
                    #define    INFOHEADER_OPCODEMASK                0x7F        
                    #define    INFOHEADER_INCOMPLETEMASK            0x80
        UINT16    w;
    }STRUCT_PACKED2 
    InfoHead;
    UINT16                FragmentsLeft;

    union STRUCT_PACKED
    {
        TSDOINFOLIST    List;
        TSDOINFOOBJ        Obj;
        TSDOINFOENTRY    Entry;
        TSDOINFOERROR    Error;
        UINT16             Data[1];
    }STRUCT_PACKED2 
    Data;
}STRUCT_PACKED2 
TSDOINFOHEADER;


// SDO Information / complete structure                                     
typedef struct STRUCT_PACKED
{
  UMBXHEADER        MbxHeader;
  TCOEHEADER        CoeHeader;
  TSDOINFOHEADER    SdoHeader;
}STRUCT_PACKED2 
TSDOINFORMATION;                            
             
#define SIZEOF_SDOINFOHEAD                4
#define SIZEOF_SDOINFO                    ( (SIZEOF( TCOEHEADER )) + (SIZEOF_SDOINFOHEAD ))
#define SIZEOF_SDOINFOSTRUCT            ( (SIZEOF( UMBXHEADER )) + (SIZEOF( TCOEHEADER )) + (SIZEOF_SDOINFOHEAD) )
#define SIZEOF_SDOINFOLISTHEAD        2
#define SIZEOF_SDOINFOLISTSTRUCT        (( SIZEOF( TCOEHEADER )) + (SIZEOF_SDOINFOHEAD) + (SIZEOF_SDOINFOLISTHEAD) )
#define SIZEOF_SDOINFOOBJSTRUCT        ( (SIZEOF( TCOEHEADER )) + (SIZEOF_SDOINFOHEAD) + (SIZEOF( TSDOINFOOBJ )) )        
/*ECATCHANGE_START(V4.40) SDO1*/
#define SIZEOF_SDOINFOENTRYREQHEAD        4
#define SIZEOF_SDOINFOENTRYREQSTRUCT    ( (SIZEOF( TCOEHEADER )) + (SIZEOF_SDOINFOHEAD) + (SIZEOF_SDOINFOENTRYREQHEAD) )
/*ECATCHANGE_END(V4.40) SDO1*/
#define SIZEOF_SDOINFOERRORSTRUCT    ( (SIZEOF( TCOEHEADER )) + (SIZEOF_SDOINFOHEAD) + (SIZEOF( TSDOINFOERROR )) )

/*-----------------------------------------------------------------------------------------
------    
------    global variables
------    
-----------------------------------------------------------------------------------------*/

#if _SDOSERV_
    #define PROTO
#else 
    #define PROTO extern
#endif

PROTO UINT8    VARMEM                aSdoInfoHeader[((SIZEOF_SDOINFOSTRUCT)+(SIZEOF_SDOINFOLISTHEAD))];
#if SEGMENTED_SDO_SUPPORTED
PROTO    UINT16    VARMEM                nSdoInfoFragmentsLeft;
#endif

/*-----------------------------------------------------------------------------------------
------  
------    global functions
------    
-----------------------------------------------------------------------------------------*/

PROTO    UINT8 SDOS_SdoInfoInd(TSDOINFORMATION MBXMEM *pSdoInfoInd);
PROTO    UINT8 SDOS_SdoInd(TINITSDOMBX MBXMEM *pSdoMbx);
#if SDO_RES_INTERFACE
PROTO    void    SDOS_SdoRes(UINT8 abort, UINT32 objLength, UINT16 MBXMEM *pData);
#endif

PROTO    void     OBJ_CopyNumberToString(UCHAR MBXMEM *pStr, UINT8 Number);
#undef PROTO

#endif //_SDOSRV_H_
