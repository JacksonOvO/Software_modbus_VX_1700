/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  ET1100Driver.c
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者: 杨文凡 we014
*完成日期:  2013/7/15
*
*修改记录1:
*    修改日期:
*    版 本 号:V1.0
*    修 改 人:杨文凡
*    修改内容:
******************************************************************/

/******************************************************************
*                             头文件                              *
******************************************************************/
#include "ET1100Driver.h" 
#include "ET1100Driveropt.h" 
#include "objdef.h"
#include "coeappl.h"
#include "Ecatappl.h"
#include "ComTypes.h"
#include "MbCommunication.h"
#include "ConfigFiles.h"
#include "SEGGER_RTT.h"

#define PRINTF(...) //SEGGER_RTT_printf(0, __VA_ARGS__) 
#define ZLT_PRINTF(...) SEGGER_RTT_printf(0, __VA_ARGS__) 

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
/* 入参检查-返回入参为空*/
#define ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(parameter) \
{\
    if (parameter == NULL)\
    {\
        return E_ETHERCAT_ERROR_NULL_PARA;\
    }\
}

/* 入参检查-返回0*/
#define ET1100_DRIVER_0_RETURN_NULL_CHECK(parameter) \
{\
    if (parameter == NULL)\
    {\
        return 0;\
    }\
}

/* 入参检查-无返回值*/
#define ET1100_DRIVER_NOT_RETURN_NULL_CHECK(parameter) \
{\
    if (parameter == NULL)\
    {\
        return;\
    }\
}

/* 对象字典缓冲区剩余空间检查*/

#define ET1100_DRIVER_REMAIN_BUFFER_CHECK(CurBufAddr, StartBufAddr) \
{\
    if ((CurBufAddr >= 0) && ((CurBufAddr - StartBufAddr) >= DICTIONARY_BUFF_SIZE))\
    {\
        return E_ETHERCAT_ERROR_DICTIONARY_BUFFER_NOT_ENOUGH;\
    }\
}
#define MAX_INDEX_NUM   (40)

#define DIVIDE_STRING_LENGTH  (1)
#define DIAGNOSE_SDO_HEAD_LENGTH  (14)
#define CONFIG_SDO_HEAD_LENGTH  (11)
#define SLAVE_NO_CONFIG_STRING_OFFSET   (2)
#define SLAVE_CONFIG_STRING_OFFSET   (13)
#define SLAVE_SDO_CONFIG_VALUE_OFFSET   (4)
#define SDO_SLAVE_MODEL_NAME_LENGTH   (6)
#define SDO_SLAVE_STATION_NUM_HIGH_BYTE  (7)
#define SDO_SLAVE_STATION_NUM_LOW_BYTE  (8)
#define SDO_SLAVE_STATION_GET_HIGH_OFFSET  (4)
#define SDO_SLAVE_STATION_GET_ASCII  (0x30)
#define SDO_SLAVE_STATION_GET_ASCII_LOW  (0x40)

/******************************************************************
*                           数据类型                              *
******************************************************************/
/* 对象字典PDO信息定义*/
typedef struct
{
    uint16_t usAdapterIndex; /* 适配器索引0-表示不存在*/
    uint8_t ucUpIndexCount; /* 上行索引个数-不包括适配器索引*/
    uint8_t ucDownIndexCount; /* 下行索引个数*/
} DictionaryPDOInfo_t;
typedef struct
{
    uint16_t usCopyLength;
    PDOSecondValue_t *ptPDOSecondValue;
} PDODataIndex_t;

uint8_t ucGateWayDiagnosisNmae[]="Adapter Diagnosis\000Scan Cycle\000HardWare Revison\000SoftWare Revison\000\337";

/******************************************************************
*                         全局变量定义                            *
******************************************************************/
OS_SEM semSDODownDataArrive;   /* 以太网驱动数据接收信号量 */
OS_SEM semSDOUpDataSent;   /* 以太网驱动数据接收信号量 */

uint8_t gucaDictionaryBuffer[DICTIONARY_BUFF_SIZE];
uint8_t *pucDictionaryCurPtr = NULL;
TOBJECT OBJMEM *gpSDOObjectDictionary = NULL;
TOBJECT OBJMEM *gpPDOObjectDictionary = NULL;
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
uint8_t ucDictionarySDOCount = 0;
uint8_t ucDictionaryPDOCount = 0;
uint8_t ucaSDOSubIndexCount[128];
uint8_t ucaPDOSubIndexCount[128];
uint8_t ucSDOCurSubIndex = 0;
uint8_t ucPDOCurSubIndex =2;
#endif

PDODataIndex_t gucaPdoUpDataIndex[MAX_INDEX_NUM*3];
PDODataIndex_t gucaPdoDownDataIndex[MAX_INDEX_NUM*2];

NVIC_InitTypeDef NVIC_SPIInitStructure;

/* 全局函数引用*/
extern UINT8 MainInit(void);
extern void MainLoop();
extern uint8_t ET_SPI_RXBUF[3];
extern uint8_t ET_SPI_TXBUF[3];
extern uint8_t ucSlaveInfoScan[MAX_SLAVE_SCAN_INFO_LENGTH];
extern uint8_t ucConfigDeviceInfo[MAX_DEVICE_INFO_LENGTH]; /* 1KB */
extern SlaveConfigControl_t gtaSlaveConfigControl[MAX_SLAVE_STATION_COUNT];   /*实时数据区*/

ModuleName_t gtaSlaveModuleName[MAX_SLAVE_STATION_COUNT];
SDOTOBJF050 guaSlaveModuleList={MAX_SLAVE_STATION_COUNT,{0}};
SDOTOBJF050 guaSlaveModuleList1={MAX_SLAVE_STATION_COUNT,{0}};
SDOTOBJF050 guaSlaveModuleList2={MAX_SLAVE_STATION_COUNT,{0}};

uint16_t usUpSencondSubIndexCount = 0;
uint16_t usDownSencondSubIndexCount = 0;
SlaveConfigType_t gtaSlaveConfigType[MAX_SLAVE_STATION_COUNT];
uint8_t ucSlaveConfigTypeNum = 0;
extern GWLedStatus_e GWLedState;
extern uint8_t ucSlaveStationCount;
extern uint8_t ucStandardDeviceInfo[MAX_DEVICE_INFO_LENGTH]; /* 1KB */
extern SlaveModel_t gtaSlaveModelScan[MAX_SLAVE_STATION_COUNT]; /* 从站实际产品型号*/

/******************************************************************
*                          局部函数声明                            *
******************************************************************/
/* SDO局部函数*/
static ET1100DriverError_e SDODictionaryArrayAlloc(GateWayControl_t *ptGateWayControlIn, SlaveStationControl_t *ptSlaveStationControlIn, 
                                            SlaveConfigControl_t *ptSlaveConfigControlIn, uint8_t ucSlaveCountIn);
static ET1100DriverError_e SDOSubIndexAlloc(AnalogGroup_t *ptAnalogGroupIn, uint16_t ObjAccess, 
                                            OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, uint8_t *pucSDOSubIndexCount);
static ET1100DriverError_e SDOValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn);

/* PDO局部函数*/
static ET1100DriverError_e PDODownFirstSubIndexAlloc(AnalogGroup_t *ptDownAnalogGroupIn,  
                DigitalGroup_t *ptDownDigitalGroupIn, uint16_t ObjAccessIn, OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, 
                uint8_t *pucDownDigitalSubIndexCountOut, uint8_t *pucDownAnalogSubIndexCountOut);
static ET1100DriverError_e PDOUpFirstSubIndexAlloc(AnalogGroup_t *ptUpAnalogGroupIn, DigitalGroup_t *ptUpDigitalGroupIn,
                  DigitalGroup_t *ptWarnDigitalGroupIn, uint16_t ObjAccessIn, OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, 
                  uint8_t *pucUpDigitalSubIndexOut, uint8_t *pucUpAnalogSubIndexOut, uint8_t *pucWarnSubIndexOut);
static ET1100DriverError_e PDOSecondSubIndexAlloc(uint8_t ucFirstSubIndexCountIn, PDOFirstValue_t *ptPDOFirstValueIn, 
                     UINT16 usSecondObjectAccessIn, OBJCONST TSDOINFOENTRYDESC OBJMEM **ppSecondEntryDescOut, uint8_t ucPDOSubIndeStartAddrIn);
static uint8_t SecondDigitalValueAlloc(DigitalGroup_t *ptDigitalGroupIn, uint8_t **ppucCurSecondValueInOut, 
                                                    uint8_t *pucDigitalCountOut);
static uint8_t SecondAnalogValueAlloc(AnalogGroup_t *ptAnalogGroupIn, uint8_t **ppucCurSecondValueInOut);
static uint8_t PDOFirstDigitalValueAlloc(DigitalGroup_t *ptDigitalGroupIn, uint8_t ucSlaveIndexIn, 
                                                    uint8_t ucSubIndexIn, uint16_t usFirstIndexValue, uint32_t **ppuiCurFirstValueInOut);
static uint8_t PDOFirstAnalogValueAlloc(AnalogGroup_t *ptAnalogGroupIn, uint8_t ucSlaveIndexIn, 
                                                 uint8_t ucSubIndexIn, uint16_t usFirstIndexValue, uint32_t **ppuiCurFirstValueInOut);
static ET1100DriverError_e PDOUpSecondDigitalValueAlloc(void MBXMEM **ppValueOut, DigitalGroup_t *ptDigitalGroupIn);
static ET1100DriverError_e PDODownSecondDigitalValueAlloc(void MBXMEM **ppValueOut, DigitalGroup_t *ptDigitalGroupIn);
static ET1100DriverError_e PDODownSecondAnalogValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn);
static ET1100DriverError_e PDOUpFirstValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn, 
                                 DigitalGroup_t *ptDigitalGroupIn, DigitalGroup_t *ptWarnGroupIn, uint8_t ucSlaveIndexIn);
static ET1100DriverError_e PDODownFirstValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn, 
                                 DigitalGroup_t *ptDigitalGroupIn, uint8_t ucSlaveIndexIn);
static ET1100DriverError_e DictionaryNameAlloc(UCHAR **ppNameOut, DictionaryName_e eDictionaryNameIn, uint8_t ucSlaveIndexIn);
static void SetObjectElement(TOBJECT    OBJMEM *pObjectOut, uint16_t IndexIn, uint16_t DataTypeIn, uint16_t ObjFlagsIn);
static uint8_t GetAnalogSubIndexCount(uint8_t ucAnalogCountIn, AnalogInfo_t *ptAnalogInfoIn);
static uint8_t GetDigitalSubIndexCount(uint8_t ucDigitalCountIn, DigitalInfo_t *ptDigitalInfoIn);
static ET1100DriverError_e PDODictionaryArrayAlloc(GateWayControl_t *ptGateWayControlIn, SlaveStationControl_t *ptSlaveStationControlIn, 
                                            uint8_t ucSlaveCountIn, DictionaryPDOInfo_t *ptDictionaryPDOInfoOut);
static ET1100DriverError_e PDODictionaryEntryAlloc(DictionaryPDOInfo_t *ptDictionaryPDOInfoIn, uint8_t ucSlaveCountIn, 
                                                        uint8_t ucEntryUpIndexIn, uint8_t ucEntryDownIndexIn, SlaveStationControl_t *ptSlaveStationControlIn);
//static uint8_t ET1100DriverHardWareInit(void);  修改成FSMC接口，此接口移出
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
static void OutPutDictionary(TOBJECT    OBJMEM *pDictionaryObjectArrayIn, uint8_t ucDictionaryArrayCountIn, uint8_t ucaSubIndexArrayIn[]);
#endif
void GetSlaveInfoString(DictionaryName_e eDictionaryNameIn, uint8_t *pucStringBuffOut, 
                                                uint8_t *pucSlaveInfoIn);
static ET1100DriverError_e DictionarySDONameAlloc(UCHAR **ppNameOut, DictionaryName_e eDictionaryNameIn, 
                                      uint8_t ucSlaveIndexIn, uint8_t *pucSlaveStringCount);
static ET1100DriverError_e SlaveSDONameAlloc(UCHAR **ppNameOut, uint8_t ucSlaveIndexIn, 
                                   DictionaryName_e eDictionaryNameIn, uint8_t *pucIdCountOut,uint16_t *pusStringLengthOut);
static ET1100DriverError_e ConfigSDOSubIndexAlloc(ConfigGroup_t *ptConfigGroupIn, uint16_t ObjAccess, 
                                            OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, uint8_t *pucSDOSubIndexCount);
static ET1100DriverError_e ConfigSDOValueAlloc(void MBXMEM **ppValueOut, ConfigGroup_t *ptConfigGroupIn);
static ET1100DriverError_e PDOUpWarnValueAlloc(void MBXMEM **ppValueOut, DigitalGroup_t *ptWarnGroupIn);
static ET1100DriverError_e PDOUpSecondAnalogValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn);
static ET1100DriverError_e ConfigurationSubIndexAlloc(OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut);
static ET1100DriverError_e DetectedModuleListSubIndexAlloc(OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut,uint8_t WriteEnable);
static ET1100DriverError_e SpecialConfigSDOSubIndexAlloc(ConfigGroup_t *ptConfigGroupIn, uint16_t ObjAccess, 
                                            OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, uint8_t *pucSDOSubIndexCount);
static ET1100DriverError_e SpecialConfigSDOValueAlloc(void MBXMEM **ppValueOut, uint8_t ucSlaveTopoglyIn, ConfigGroup_t *ptConfigGroupIn);

/******************************************************************
*                         全局函数实现                            *
******************************************************************/
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2014/8/27                              we014 杨文凡
******************************************************************/
void InitPDODataIndex(uint8_t ucEntryIndexIn)
{
    PDOEntrySubIndex_t *ptPDOEntryValue = NULL;
    uint16_t usEntrySubIndexCount = 0;
    uint16_t *pusFirstIndexValue = NULL; 
    uint16_t usFirstSubIndexCount = 0;
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t k = 0;
    OBJCONST TOBJECT OBJMEM * ptPDOFirstObject = NULL;
    OBJCONST TOBJECT OBJMEM * ptPDOSecondObject = NULL;
    PDOFirstValue_t *ptPDOFirstValue = NULL;
    PDOSecondValue_t *ptPDOSecondValue = NULL;
    uint16_t usSecondIndex = 0;
    uint16_t usSecondIndex1 = 0;
    uint16_t usSecondIndex1Count = 0;
    uint16_t usSecondIndex2 = 0;
    uint16_t usSecondIndex2Count = 0;
    uint16_t usSecondIndex3Count = 0;
    uint16_t usSecondIndex3 = 0;
    uint32_t *puiFirstValue = NULL;
    uint16_t usBitLength = 0; 
    uint16_t usCopyLength = 0;
    uint8_t ucPdoIndexOffset = 0;
    
    if (PDO_ARRAY_ENTRY_UP_INDEX == ucEntryIndexIn)
    {
        usUpSencondSubIndexCount = 0;
        nPdInputSize = 0;
    }

    if (PDO_ARRAY_ENTRY_DOWN_INDEX == ucEntryIndexIn)
    {
        usDownSencondSubIndexCount = 0;
        
        nPdOutputSize = 0;
    }

    if (ucEntryIndexIn != PDO_ARRAY_ENTRY_UP_INDEX && ucEntryIndexIn != PDO_ARRAY_ENTRY_DOWN_INDEX)
    {
        return;
    }    

    /*检查是否存在上下行数据*/
    ptPDOEntryValue = (PDOEntrySubIndex_t *)(gpPDOObjectDictionary[ucEntryIndexIn].pVarPtr);
    if (ptPDOEntryValue == NULL)
    {
        return;
    }

    /* 同步上下行数据*/
    usEntrySubIndexCount = ptPDOEntryValue->usSubIndex0;
    pusFirstIndexValue = ptPDOEntryValue->ausEntrySubIndex;

    for (i=0; i<usEntrySubIndexCount; i++, pusFirstIndexValue++)
    {
        /* 获取周期性数据第一层的对象指针*/
        ptPDOFirstObject = OBJ_GetObjectHandle(*pusFirstIndexValue);
        if (ptPDOFirstObject == NULL)
        {
            continue;
        }
        
        /* 获取第一层对象的Value*/
        ptPDOFirstValue = (PDOFirstValue_t *)(ptPDOFirstObject->pVarPtr);
        usFirstSubIndexCount = ptPDOFirstValue->usSubIndex0;
        puiFirstValue = ptPDOFirstValue->auiFirstValue;

        usSecondIndex1 = ((*puiFirstValue)&PDO_SECOND_INDEX_IN_FIRST_VALUE) >> RIGHT_SHIFT_COUNT_FOR_PDO_SECOND_INDEX;

        for (k=0;k<usFirstSubIndexCount;k++,puiFirstValue++)
        {
            /* 获取周期性数据第二层的INDEX 以及对象指针*/
            usSecondIndex = ((*puiFirstValue)&PDO_SECOND_INDEX_IN_FIRST_VALUE) >> RIGHT_SHIFT_COUNT_FOR_PDO_SECOND_INDEX;
            if (usSecondIndex1 != usSecondIndex) 
            {
                usSecondIndex2 = usSecondIndex;
                break;
            }
        }
        usSecondIndex1Count = k;
        for (k=0;k<(usFirstSubIndexCount - usSecondIndex1Count);k++,puiFirstValue++)
        {
            /* 获取周期性数据第二层的INDEX 以及对象指针*/
            usSecondIndex = ((*puiFirstValue)&PDO_SECOND_INDEX_IN_FIRST_VALUE) >> RIGHT_SHIFT_COUNT_FOR_PDO_SECOND_INDEX;
            if (usSecondIndex2 != usSecondIndex) 
            {
                usSecondIndex3 = usSecondIndex;
                break;
            }

        }
        usSecondIndex2Count = k;
        
        puiFirstValue = puiFirstValue - usSecondIndex1Count - usSecondIndex2Count;
        usSecondIndex3Count = usFirstSubIndexCount - usSecondIndex2Count - usSecondIndex1Count;

        /*第一类*/
        if (usSecondIndex1Count>0)
        {
            ptPDOSecondObject = OBJ_GetObjectHandle(usSecondIndex1);

            if (ptPDOSecondObject == NULL || ptPDOSecondObject->pVarPtr == NULL)
            {
                continue;
            }

             usBitLength = 0;
             for (j=0; j<usSecondIndex1Count; j++,puiFirstValue++)
             {
                usBitLength += ((*puiFirstValue)&PDO_LENGTH_IN_FIRST_VALUE);
             } 
             
             if ((usBitLength%ET1100_DRIVER_WORD_SIZE) == 0)
             {
                 usCopyLength = usBitLength/ET1100_DRIVER_BYTE_SIZE;
             }
             else if ((usBitLength%ET1100_DRIVER_WORD_SIZE) >= 8)
             {
                 usCopyLength = (usBitLength/ET1100_DRIVER_BYTE_SIZE) + 1;
             }
             else
             {
                 usCopyLength = (usBitLength/ET1100_DRIVER_BYTE_SIZE) + 2;
             }

             if (ucEntryIndexIn == PDO_ARRAY_ENTRY_UP_INDEX)
             {
                 gucaPdoUpDataIndex[ucPdoIndexOffset].usCopyLength = usCopyLength;
                 ptPDOSecondValue = (PDOSecondValue_t *)ptPDOSecondObject->pVarPtr;
                 gucaPdoUpDataIndex[ucPdoIndexOffset].ptPDOSecondValue = ptPDOSecondValue;
                 usUpSencondSubIndexCount++;
                 nPdInputSize = nPdInputSize + usCopyLength;
             }
             else
             {
                 /**/
                 gucaPdoDownDataIndex[ucPdoIndexOffset].usCopyLength = usCopyLength;
                 ptPDOSecondValue = (PDOSecondValue_t *)ptPDOSecondObject->pVarPtr;
                 gucaPdoDownDataIndex[ucPdoIndexOffset].ptPDOSecondValue = ptPDOSecondValue;
                 usDownSencondSubIndexCount++;
                 
                 nPdOutputSize = nPdOutputSize + usCopyLength;
             }
             
             ucPdoIndexOffset++;
        }

        /*第二类*/
        if (usSecondIndex2Count>0)
        {
            ptPDOSecondObject = OBJ_GetObjectHandle(usSecondIndex2);

            if (ptPDOSecondObject == NULL || ptPDOSecondObject->pVarPtr == NULL)
            {
                continue;
            }

             usBitLength = 0;
             for (j=0; j<usSecondIndex2Count; j++,puiFirstValue++)
             {
                usBitLength += ((*puiFirstValue)&PDO_LENGTH_IN_FIRST_VALUE);
             } 
             
             if ((usBitLength%ET1100_DRIVER_WORD_SIZE) == 0)
             {
                 usCopyLength = usBitLength/ET1100_DRIVER_BYTE_SIZE;
             }
             else if ((usBitLength%ET1100_DRIVER_WORD_SIZE) >= 8)
             {
                 usCopyLength = (usBitLength/ET1100_DRIVER_BYTE_SIZE) + 1;
             }
             else
             {
                 usCopyLength = (usBitLength/ET1100_DRIVER_BYTE_SIZE) + 2;
             }

             if (ucEntryIndexIn == PDO_ARRAY_ENTRY_UP_INDEX)
             {
                 gucaPdoUpDataIndex[ucPdoIndexOffset].usCopyLength = usCopyLength;
                 ptPDOSecondValue = (PDOSecondValue_t *)ptPDOSecondObject->pVarPtr;
                 gucaPdoUpDataIndex[ucPdoIndexOffset].ptPDOSecondValue = ptPDOSecondValue;
                 usUpSencondSubIndexCount++;
                 nPdInputSize = nPdInputSize + usCopyLength;
             }
             else
             {
                 /**/
                 gucaPdoDownDataIndex[ucPdoIndexOffset].usCopyLength = usCopyLength;
                 ptPDOSecondValue = (PDOSecondValue_t *)ptPDOSecondObject->pVarPtr;
                 gucaPdoDownDataIndex[ucPdoIndexOffset].ptPDOSecondValue = ptPDOSecondValue;
                 usDownSencondSubIndexCount++;
                 
                 nPdOutputSize = nPdOutputSize + usCopyLength;
             }
             
             ucPdoIndexOffset++;
        }

        /*第二类*/
        if (usSecondIndex3Count>0)
        {
            ptPDOSecondObject = OBJ_GetObjectHandle(usSecondIndex3);

            if (ptPDOSecondObject == NULL || ptPDOSecondObject->pVarPtr == NULL)
            {
                continue;
            }

             usBitLength = 0;
             for (j=0; j<usSecondIndex3Count; j++,puiFirstValue++)
             {
                usBitLength += ((*puiFirstValue)&PDO_LENGTH_IN_FIRST_VALUE);
             } 
             
             if ((usBitLength%ET1100_DRIVER_WORD_SIZE) == 0)
             {
                 usCopyLength = usBitLength/ET1100_DRIVER_BYTE_SIZE;
             }
             else if ((usBitLength%ET1100_DRIVER_WORD_SIZE) >= 8)
             {
                 usCopyLength = (usBitLength/ET1100_DRIVER_BYTE_SIZE) + 1;
             }
             else
             {
                 usCopyLength = (usBitLength/ET1100_DRIVER_BYTE_SIZE) + 2;
             }

             if (ucEntryIndexIn == PDO_ARRAY_ENTRY_UP_INDEX)
             {
                 gucaPdoUpDataIndex[ucPdoIndexOffset].usCopyLength = usCopyLength;
                 ptPDOSecondValue = (PDOSecondValue_t *)ptPDOSecondObject->pVarPtr;
                 gucaPdoUpDataIndex[ucPdoIndexOffset].ptPDOSecondValue = ptPDOSecondValue;
                 usUpSencondSubIndexCount++;
                 nPdInputSize = nPdInputSize + usCopyLength;
             }
             else
             {
                 /**/
                 gucaPdoDownDataIndex[ucPdoIndexOffset].usCopyLength = usCopyLength;
                 ptPDOSecondValue = (PDOSecondValue_t *)ptPDOSecondObject->pVarPtr;
                 gucaPdoDownDataIndex[ucPdoIndexOffset].ptPDOSecondValue = ptPDOSecondValue;
                 usDownSencondSubIndexCount++;
                 
                 nPdOutputSize = nPdOutputSize + usCopyLength;
             }
             
             ucPdoIndexOffset++;
        }
    }

    return;
}
/******************************************************************
*函数名称:SyncPDOOutputData
*功能描述:将从ET1100中获取的下行数据同步到对象字典中
*输入参数:pucOutputDataIn 从ET1100中读出的下行数据
*输出参数:usOutputDataLengthIn 从ET1100中读出的下行数据长度
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/19                               we016
******************************************************************/
void SyncPDOData(uint8_t ucEntryIndexIn, uint8_t *pucPDODataInOut, uint16_t usPDODataLengthIn)
{
    uint8_t *pucCurOutputData = NULL;
    uint8_t i = 0;
    uint16_t usSencondSubIndexCount = 0;
    
    /* 输入参数检查*/
    ET1100_DRIVER_NOT_RETURN_NULL_CHECK(pucPDODataInOut);
    if (usPDODataLengthIn == 0)
    {
        return;
    }
    if (ucEntryIndexIn != PDO_ARRAY_ENTRY_UP_INDEX && ucEntryIndexIn != PDO_ARRAY_ENTRY_DOWN_INDEX)
    {
        return;
    }    

    if (PDO_ARRAY_ENTRY_UP_INDEX == ucEntryIndexIn)
    {
        usSencondSubIndexCount = usUpSencondSubIndexCount;
    }

    if (PDO_ARRAY_ENTRY_DOWN_INDEX == ucEntryIndexIn)
    {
        usSencondSubIndexCount = usDownSencondSubIndexCount;
    }
    
    pucCurOutputData = pucPDODataInOut;
    for (i=0; i<usSencondSubIndexCount; i++)
    {
        /* 同步ET1100与对象字典中的数据*/
        if (ucEntryIndexIn == PDO_ARRAY_ENTRY_UP_INDEX)
        {
            if (gucaPdoUpDataIndex[i].usCopyLength > 0)
            {
                memcpy(pucCurOutputData, gucaPdoUpDataIndex[i].ptPDOSecondValue->aucPDOSecondValue, gucaPdoUpDataIndex[i].usCopyLength);
                pucCurOutputData = pucCurOutputData + gucaPdoUpDataIndex[i].usCopyLength;
            }
        }
        else
        {
            if (gucaPdoDownDataIndex[i].usCopyLength > 0)
            {
                memcpy(gucaPdoDownDataIndex[i].ptPDOSecondValue->aucPDOSecondValue, pucCurOutputData, gucaPdoDownDataIndex[i].usCopyLength);
                pucCurOutputData = pucCurOutputData + gucaPdoDownDataIndex[i].usCopyLength;
            }
        }
                
    }

    return;

}

/******************************************************************
*函数名称:GetPDODataLength
*功能描述:获取PDO输入或输出数据长度
*输入参数:ptPDOEntryObjectIn 输入或输出对象入口
*输出参数:pusPDODataLengthOut 输入或输出数据长度
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/16                               we016
******************************************************************/
ET1100DriverError_e GetPDODataLength(uint8_t ucPDOEntryIndexIn, uint16_t *pusPDODataLengthOut)
{
    uint16_t usEntrySubIndexCount = 0;
    uint16_t usFirstSubIndexCount = 0;
    uint16_t usBitLength = 0; 
    PDOEntrySubIndex_t *ptPDOEntryValue = NULL;
    PDOFirstValue_t *ptPDOFirstValue = NULL;
    uint16_t *pusFirstIndexValue = NULL; 
    uint32_t *puiFirstValue = NULL;
    OBJCONST TOBJECT OBJMEM * ptPDOFirstObject = NULL;
    uint8_t i = 0;
    uint8_t j = 0;


    /* 输入参数检查*/
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pusPDODataLengthOut);    

    /* 检查是否存在上行或下行数据*/
    ptPDOEntryValue = (PDOEntrySubIndex_t *)(gpPDOObjectDictionary[ucPDOEntryIndexIn].pVarPtr);
    if (ptPDOEntryValue == NULL)
    {
        *pusPDODataLengthOut = 0;
        return E_ETHERCAT_ERROR_NONE;
    }
    
    /* 计算PLC输入或输出数据长度*/
    usEntrySubIndexCount = ptPDOEntryValue->usSubIndex0;
    pusFirstIndexValue = ptPDOEntryValue->ausEntrySubIndex;
    usBitLength = 0;
    for (i=0; i<usEntrySubIndexCount; i++, pusFirstIndexValue++)
    {
        ptPDOFirstObject = OBJ_GetObjectHandle(*pusFirstIndexValue);
        if (ptPDOFirstObject == NULL)
        {
            return E_ETHERCAT_ERROR_GET_DICTIONARY_OBJECT;
        }

        ptPDOFirstValue = (PDOFirstValue_t *)(ptPDOFirstObject->pVarPtr);
        usFirstSubIndexCount = ptPDOFirstValue->usSubIndex0;
        puiFirstValue = ptPDOFirstValue->auiFirstValue;
        for (j=0; j<usFirstSubIndexCount; j++, puiFirstValue++)
        {
            usBitLength += ((*puiFirstValue)&PDO_LENGTH_IN_FIRST_VALUE);
        }
    }

    *pusPDODataLengthOut = (usBitLength + BIT_2_BYTE_ADD_NUMBER) >> RIGTH_SHIFT_COUNT_FOR_DIVISION_8;

    return E_ETHERCAT_ERROR_NONE;

}

/******************************************************************
*函数名称:EtherCATDictionaryInit
*功能描述:进行对象字典初始化
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e EtherCATDictionaryInit(GateWayControl_t *ptGateWayControlInOut, SlaveStationControl_t *ptSlaveStationControlInOut, 
                                               SlaveConfigControl_t *ptSlaveConfigControlIn, uint8_t ucSlaveCountIn)
{  
    uint8_t i = 0;
    uint8_t ucSubIndexCount = 0;    
    uint8_t ucPDOUpDigitalSubIndexCount = 0;
    uint8_t ucPDOUpAnalogSubIndexCount = 0;
    uint8_t ucPDOWarnSubIndexCount = 0;
    uint8_t ucPDODownDigitalSubIndexOCount = 0;
    uint8_t ucPDODownAnalogSubIndexOCount = 0;
    OBJCONST TSDOINFOENTRYDESC OBJMEM     *pEntryDesc = NULL;
    OBJCONST TSDOINFOENTRYDESC OBJMEM     *pSecondEntryDesc = NULL;
    uint8_t  *pName = NULL;
    void MBXMEM *pFirstValue = NULL;
    void MBXMEM *pSecondValue = NULL;
    void MBXMEM *pValue = NULL;
    AnalogGroup_t *ptAnalogGroup = NULL;
    ConfigGroup_t *ptConfigGroup = NULL;
    SlaveStationControl_t *ptSlaveStationControl = NULL;
    SlaveConfigControl_t *ptSlaveConfigControl = NULL;
    uint8_t ucSDOArrIndex = SDO_ARR_INDEX;
    uint8_t ucPDOArrIndex = PDO_ARR_INDEX;
    AnalogGroup_t *ptUpAnalogGroup = NULL;
    AnalogGroup_t *ptDownAnalogGroup = NULL;
    DigitalGroup_t *ptUpDigitalGroup = NULL;
    DigitalGroup_t *ptDownDigitalGroup = NULL;
    DigitalGroup_t *ptWarnDigitalGroup = NULL;
    DictionaryPDOInfo_t tDictionaryPDOInfo;
    ET1100DriverError_e eDictionaryInitResult = E_ETHERCAT_ERROR_BUTT;
    uint8_t ucSDOStringCount = 0;
    uint8_t ucPDOSubIndeStartAddr = 0;
    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptGateWayControlInOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptSlaveStationControlInOut);
    
    pucDictionaryCurPtr = gucaDictionaryBuffer;
        
    /* SDO 对象字典初始化 */
    /* SDO对象字典入口数组*/
    eDictionaryInitResult = SDODictionaryArrayAlloc(ptGateWayControlInOut, ptSlaveStationControlInOut, 
                                                    ptSlaveConfigControlIn, ucSlaveCountIn);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
        return eDictionaryInitResult;
    }

    /* SDO 诊断对象字典诊断信息的SubIndex, Name, Var初始化*/
    ptSlaveStationControl = ptSlaveStationControlInOut;
    for (i=0; i<ucSlaveCountIn+1; i++)
    {
        pEntryDesc = NULL;
        pName = NULL;
        pValue = NULL;
        ptAnalogGroup = NULL;

        if (i == 0)
        {
           ptAnalogGroup = &(ptGateWayControlInOut->tDiagnosisAnalog);
        }
        else
        {
           ptAnalogGroup = &(ptSlaveStationControl->tDiagnosisAnalog);
        }
        
        /*计算SubIndex个数，并生成SUBINDEX数组*/
        eDictionaryInitResult = SDOSubIndexAlloc(ptAnalogGroup, ACCESS_READ, &pEntryDesc, &ucSubIndexCount);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }

        /* 不存在SUBINDEX数组*/
        if (ucSubIndexCount <= 0)
        {
            continue;
        }
        
        /* 子索引数组*/
        gpSDOObjectDictionary[ucSDOArrIndex].pEntryDesc = pEntryDesc;
        
        /* 给SDO命名 */
        eDictionaryInitResult = DictionarySDONameAlloc(&pName, E_DICTIONARY_NAME_SDO_DIAGNOSIS, i, &ucSDOStringCount);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        
        gpSDOObjectDictionary[ucSDOArrIndex].pName = (OBJCONST UCHAR OBJMEM *)pName;

        if (ucSDOArrIndex != 0)
        {
            gpSDOObjectDictionary[ucSDOArrIndex].ObjDesc.ObjFlags= ucSDOStringCount|0x900;
        }
        else
        {
            gpSDOObjectDictionary[ucSDOArrIndex].pName = (OBJCONST UCHAR OBJMEM *)ucGateWayDiagnosisNmae;
            
            gpSDOObjectDictionary[ucSDOArrIndex].ObjDesc.ObjFlags= 3|0x900;
        }
        /* 给SDO赋值 */
        eDictionaryInitResult = SDOValueAlloc(&pValue, ptAnalogGroup);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        gpSDOObjectDictionary[ucSDOArrIndex].pVarPtr = pValue;

        if (i > 0)
        {
            ptSlaveStationControl++;
        }

        ucSDOArrIndex++;

    }

    /*配置信息SDO生成*/
    ptSlaveConfigControl = ptSlaveConfigControlIn;
    for (i=0; i<ucSlaveCountIn; i++,ptSlaveConfigControl++)
    {
        pEntryDesc = NULL;
        pName = NULL;
        pValue = NULL;
        ptConfigGroup = NULL;

        ptConfigGroup = &(ptSlaveConfigControl->tConfigData);

        /*计算subindex个数，生成subindex数组*/
        eDictionaryInitResult = ConfigSDOSubIndexAlloc(ptConfigGroup, ACCESS_READWRITE, &pEntryDesc, &ucSubIndexCount);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }

        /* 不存在SUBINDEX数组*/
        if (ucSubIndexCount <= 0)
        {
            continue;
        }
        /* 子索引数组*/
        gpSDOObjectDictionary[ucSDOArrIndex].pEntryDesc = pEntryDesc;
        
        /* 给SDO命名 */
        eDictionaryInitResult = DictionarySDONameAlloc(&pName, E_DICTIONARY_NAME_SDO_CONFIG, i, &ucSDOStringCount);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        
        gpSDOObjectDictionary[ucSDOArrIndex].pName = (OBJCONST UCHAR OBJMEM *)pName;

        gpSDOObjectDictionary[ucSDOArrIndex].ObjDesc.ObjFlags= ucSDOStringCount|0x900;

        /*给SDO赋值*/
        eDictionaryInitResult = ConfigSDOValueAlloc(&pValue, ptConfigGroup);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        gpSDOObjectDictionary[ucSDOArrIndex].pVarPtr = pValue;

        ucSDOArrIndex++;
    }

    /*生成8xx0的SDO对象字典*/
    for (i=0; i<MAX_SLAVE_STATION_COUNT; i++)
    {
        pEntryDesc = NULL;
        
        /*计算subindex个数，生成subindex数组*/
        eDictionaryInitResult = ConfigurationSubIndexAlloc(&pEntryDesc);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        gpSDOObjectDictionary[ucSDOArrIndex].pEntryDesc = pEntryDesc;

        /* 给SDO命名 */
        eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_SDO_CONFIGURATION, i+1);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        gpSDOObjectDictionary[ucSDOArrIndex].pName = pName;

        /*给SDO赋值*/
        gtaSlaveModuleName[i].usSubindex0 = 1;
        gpSDOObjectDictionary[ucSDOArrIndex].pVarPtr = &gtaSlaveModuleName[i];
        ucSDOArrIndex++;
    }
    
    /*生成f030的SDO对象字典*/
    pEntryDesc = NULL;
    
    /*计算subindex个数，生成subindex数组*/
    eDictionaryInitResult = DetectedModuleListSubIndexAlloc(&pEntryDesc,1);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
        return eDictionaryInitResult;
    }
    gpSDOObjectDictionary[ucSDOArrIndex].pEntryDesc = pEntryDesc;
    
    /* 给SDO命名 */
    eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_SDO_CONFIGURATION, 0);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
        return eDictionaryInitResult;
    }
    gpSDOObjectDictionary[ucSDOArrIndex].pName = pName;
    /*给SDO赋值*/
    gpSDOObjectDictionary[ucSDOArrIndex].pVarPtr = &guaSlaveModuleList1;
    ucSDOArrIndex++;   
  
    /*生成f050的SDO对象字典*/
    pEntryDesc = NULL;
    
    /*计算subindex个数，生成subindex数组*/
    eDictionaryInitResult = DetectedModuleListSubIndexAlloc(&pEntryDesc,1);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
        return eDictionaryInitResult;
    }
    gpSDOObjectDictionary[ucSDOArrIndex].pEntryDesc = pEntryDesc;
    
    /* 给SDO命名 */
    eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_SDO_CONFIGURATION, 0);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
        return eDictionaryInitResult;
    }
    gpSDOObjectDictionary[ucSDOArrIndex].pName = pName;
    /*给SDO赋值*/
    gpSDOObjectDictionary[ucSDOArrIndex].pVarPtr = &guaSlaveModuleList;
    ucSDOArrIndex++;

         /*生成f080的SDO对象字典*/
    pEntryDesc = NULL;
    
    /*计算subindex个数，生成subindex数组*/
    eDictionaryInitResult = DetectedModuleListSubIndexAlloc(&pEntryDesc,0);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
      return eDictionaryInitResult;
    }
    gpSDOObjectDictionary[ucSDOArrIndex].pEntryDesc = pEntryDesc;
    
    /* 给SDO命名 */
    eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_SDO_SPECIAL_CONFIG, 0);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
      return eDictionaryInitResult;
    }
    gpSDOObjectDictionary[ucSDOArrIndex].pName = pName;
    /*给SDO赋值*/
    gpSDOObjectDictionary[ucSDOArrIndex].pVarPtr = &guaSlaveModuleList2;
    ucSDOArrIndex++;      
    
    /*特殊类型对象字典*/
    ptSlaveConfigControl = ptSlaveConfigControlIn;
    for (i=0; i<ucSlaveConfigTypeNum; i++)
    {
        pEntryDesc = NULL;
        pName = NULL;
        pValue = NULL;
        ptConfigGroup = NULL;
        ptSlaveConfigControl = ptSlaveConfigControlIn + gtaSlaveConfigType[i].ucSlaveStationNum;

        ptConfigGroup = &(ptSlaveConfigControl->tConfigData);

        /*计算subindex个数，生成subindex数组*/
        eDictionaryInitResult = SpecialConfigSDOSubIndexAlloc(ptConfigGroup, ACCESS_READWRITE, &pEntryDesc, &ucSubIndexCount);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }

        /* 不存在SUBINDEX数组*/
        if (ucSubIndexCount <= 0)
        {
            continue;
        }
        /* 子索引数组*/
        gpSDOObjectDictionary[ucSDOArrIndex].pEntryDesc = pEntryDesc;
        
        /* 给SDO命名 */
        eDictionaryInitResult = DictionarySDONameAlloc(&pName, E_DICTIONARY_NAME_SDO_SPECIAL_CONFIG, i, &ucSDOStringCount);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        
        /*给SDO赋值*/
        eDictionaryInitResult = SpecialConfigSDOValueAlloc(&pValue, i, ptConfigGroup);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        gpSDOObjectDictionary[ucSDOArrIndex].pVarPtr = pValue;

        ucSDOArrIndex++;
    }

    


    
    /* PDO 对象字典初始化 */
    /* 对象字典入口数组初始化*/
    memset(&tDictionaryPDOInfo, 0, sizeof(DictionaryPDOInfo_t));
    eDictionaryInitResult = PDODictionaryArrayAlloc(ptGateWayControlInOut, ptSlaveStationControlInOut, 
                                                        ucSlaveCountIn, &tDictionaryPDOInfo);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
        return eDictionaryInitResult;
    }
    
    /* PDO上下行数据总体信息的SubIndex, Var初始化*/
    eDictionaryInitResult = PDODictionaryEntryAlloc(&tDictionaryPDOInfo, ucSlaveCountIn, PDO_ARRAY_ENTRY_UP_INDEX, 
                                             PDO_ARRAY_ENTRY_DOWN_INDEX, ptSlaveStationControlInOut);
    if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
    {
        return eDictionaryInitResult;
    }

    /* 入口数组中各元素的SubIndex, Name, Var初始化*/
    ptSlaveStationControl = ptSlaveStationControlInOut;
    for (i=0; i<ucSlaveCountIn; i++)
    {
        pEntryDesc = NULL;
        pName = NULL;
        pFirstValue = NULL;
        pSecondValue = NULL;
        ptUpAnalogGroup = NULL;          
        ptDownAnalogGroup = NULL;
        ptUpDigitalGroup = NULL;          
        ptDownDigitalGroup = NULL;
        ptWarnDigitalGroup = NULL;

        ptUpAnalogGroup = &(ptSlaveStationControl->tUpBusinessAnalog);
        ptDownAnalogGroup = &(ptSlaveStationControl->tDownBusinessAnalog);
        ptUpDigitalGroup = &(ptSlaveStationControl->tUpBusinessDigital);
        ptDownDigitalGroup = &(ptSlaveStationControl->tDownBusinessDigital);
        ptWarnDigitalGroup = &(ptSlaveStationControl->tWarnDigital);
        
        /*生产1Axx的subindex*/
        eDictionaryInitResult = PDOUpFirstSubIndexAlloc(ptUpAnalogGroup, ptUpDigitalGroup, ptWarnDigitalGroup, ACCESS_READ, 
                                         &pEntryDesc, &ucPDOUpDigitalSubIndexCount, &ucPDOUpAnalogSubIndexCount, &ucPDOWarnSubIndexCount);        
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }

        ucPDOSubIndeStartAddr = 0;

        /* 存在上行数据，分配firstvalue, name, secondindex, secondvalue */
        if ((ucPDOUpDigitalSubIndexCount+ucPDOUpAnalogSubIndexCount+ucPDOWarnSubIndexCount) > 0)
        {
            /* 子索引数组*/
            ucPDOArrIndex++;
            gpPDOObjectDictionary[ucPDOArrIndex].pEntryDesc = pEntryDesc;
            
            /* Name */
            eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN_MAPPING, i+1);
            if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
            {
                return eDictionaryInitResult;
            }
            gpPDOObjectDictionary[ucPDOArrIndex].pName = pName;

            /* value */
            eDictionaryInitResult = PDOUpFirstValueAlloc(&pFirstValue, ptUpAnalogGroup, ptUpDigitalGroup, ptWarnDigitalGroup, i);
            if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
            {
                return eDictionaryInitResult;
            }
            gpPDOObjectDictionary[ucPDOArrIndex].pVarPtr = pFirstValue;

            
            /*生产6xx0的subindex:通道数据*/            
            /* 子索引数组*/ 
            if (ucPDOUpDigitalSubIndexCount > 0)
            {
                ucPDOArrIndex++;
                eDictionaryInitResult = PDOSecondSubIndexAlloc(ucPDOUpDigitalSubIndexCount, (PDOFirstValue_t *)pFirstValue, 
                                                                ACCESS_READ | OBJACCESS_TXPDOMAPPING, &pSecondEntryDesc, ucPDOSubIndeStartAddr);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pEntryDesc = pSecondEntryDesc;

                /* Name */
                eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN, i+1);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pName = pName;

                /* value */
                eDictionaryInitResult = PDOUpSecondDigitalValueAlloc(&pSecondValue, ptUpDigitalGroup);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pVarPtr = pSecondValue;

                ucPDOSubIndeStartAddr = ucPDOSubIndeStartAddr + ucPDOUpDigitalSubIndexCount;
            }
            
            /*生产6xx1的subindex:模拟量通道数据*/            
            /* 子索引数组*/ 
            if (ucPDOUpAnalogSubIndexCount > 0)
            {
                ucPDOArrIndex++;
                eDictionaryInitResult = PDOSecondSubIndexAlloc(ucPDOUpAnalogSubIndexCount, (PDOFirstValue_t *)pFirstValue, 
                                                       ACCESS_READ | OBJACCESS_TXPDOMAPPING, &pSecondEntryDesc, ucPDOSubIndeStartAddr);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pEntryDesc = pSecondEntryDesc;

                /* Name */
                eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN, i+1);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pName = pName;

                /* value */
                eDictionaryInitResult = PDOUpSecondAnalogValueAlloc(&pSecondValue, ptUpAnalogGroup);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pVarPtr = pSecondValue;
                ucPDOSubIndeStartAddr = ucPDOSubIndeStartAddr + ucPDOUpAnalogSubIndexCount;

            }
            /*生产6xx2的subindex:告警数据*/            
            /* 子索引数组*/   
            if (ucPDOWarnSubIndexCount > 0)
            {
                ucPDOArrIndex++;
                eDictionaryInitResult = PDOSecondSubIndexAlloc(ucPDOWarnSubIndexCount, (PDOFirstValue_t *)pFirstValue, 
                                                                    ACCESS_READ | OBJACCESS_TXPDOMAPPING, &pSecondEntryDesc, ucPDOSubIndeStartAddr);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pEntryDesc = pSecondEntryDesc;

                /* Name */
                eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN, i+1);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pName = pName;

                /* value */
                eDictionaryInitResult = PDOUpWarnValueAlloc(&pSecondValue, ptWarnDigitalGroup);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pVarPtr = pSecondValue;
                ucPDOSubIndeStartAddr = ucPDOSubIndeStartAddr + ucPDOWarnSubIndexCount;

            }
        }

        /*生成16xx的subindex*/
        eDictionaryInitResult = PDODownFirstSubIndexAlloc(ptDownAnalogGroup, ptDownDigitalGroup, ACCESS_READ, 
                                    &pEntryDesc, &ucPDODownDigitalSubIndexOCount,&ucPDODownAnalogSubIndexOCount);
        if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
        {
            return eDictionaryInitResult;
        }
        
        ucPDOSubIndeStartAddr = 0;

        /* 存在下行数据，分配firstvalue, name, secondindex, secondvalue */
        if ((ucPDODownDigitalSubIndexOCount + ucPDODownAnalogSubIndexOCount) > 0)
        {
            /* 子索引数组*/
            ucPDOArrIndex++;
            gpPDOObjectDictionary[ucPDOArrIndex].pEntryDesc = pEntryDesc;
            
            /* Name */
            eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_DOWN_PDO_SERVICE_WARN_MAPPING, i+1);
            if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
            {
                return eDictionaryInitResult;
            }
            gpPDOObjectDictionary[ucPDOArrIndex].pName = pName;

            /* value */
            eDictionaryInitResult = PDODownFirstValueAlloc(&pFirstValue, ptDownAnalogGroup, ptDownDigitalGroup, i);
            if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
            {
                return eDictionaryInitResult;
            }
            gpPDOObjectDictionary[ucPDOArrIndex].pVarPtr = pFirstValue;

            /*生成7xx0的subindex:数字量*/
            if (ucPDODownDigitalSubIndexOCount > 0)
            {
                ucPDOArrIndex++;
                /* 子索引数组*/        
                eDictionaryInitResult = PDOSecondSubIndexAlloc(ucPDODownDigitalSubIndexOCount, (PDOFirstValue_t *)pFirstValue, 
                                                    ACCESS_READ | OBJACCESS_RXPDOMAPPING, &pSecondEntryDesc, ucPDOSubIndeStartAddr);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pEntryDesc = pSecondEntryDesc;

                /* Name */
                eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_DOWN_PDO_SERVICE_WARN, i+1);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pName = pName;
               
                /* value */
                eDictionaryInitResult = PDODownSecondDigitalValueAlloc(&pSecondValue, ptDownDigitalGroup);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pVarPtr = pSecondValue;
                ucPDOSubIndeStartAddr = ucPDOSubIndeStartAddr + ucPDODownDigitalSubIndexOCount;
            }

            /*生成7xx1的subindex:模拟量*/
            if (ucPDODownAnalogSubIndexOCount > 0)
            {
                ucPDOArrIndex++;
                /* 子索引数组*/        
                eDictionaryInitResult = PDOSecondSubIndexAlloc(ucPDODownAnalogSubIndexOCount, (PDOFirstValue_t *)pFirstValue, 
                                                     ACCESS_READ | OBJACCESS_RXPDOMAPPING, &pSecondEntryDesc, ucPDOSubIndeStartAddr);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pEntryDesc = pSecondEntryDesc;

                /* Name */
                eDictionaryInitResult = DictionaryNameAlloc(&pName, E_DICTIONARY_NAME_DOWN_PDO_SERVICE_WARN, i+1);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pName = pName;
               
                /* value */
                eDictionaryInitResult = PDODownSecondAnalogValueAlloc(&pSecondValue, ptDownAnalogGroup);
                if (eDictionaryInitResult != E_ETHERCAT_ERROR_NONE)
                {
                    return eDictionaryInitResult;
                }
                gpPDOObjectDictionary[ucPDOArrIndex].pVarPtr = pSecondValue;
                ucPDOSubIndeStartAddr = ucPDOSubIndeStartAddr + ucPDODownAnalogSubIndexOCount;
            }
        }

        ptSlaveStationControl++;
        
    }

#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
    printf("\n\n======SDO Dictionary Content======\n\n");
    OutPutDictionary(gpSDOObjectDictionary, ucDictionarySDOCount, ucaSDOSubIndexCount);
    printf("\n\n======PDO Dictionary Content======\n\n");
    OutPutDictionary(gpPDOObjectDictionary, ucDictionaryPDOCount, ucaPDOSubIndexCount);
#endif
            
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:SDODictionaryDownRead
*功能描述:邮箱对象字典读
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e SDODictionaryDownRead(uint8_t *pucBufferOut, uint16_t usBufferLengthIn)
{       
    uint8_t *pucSDODefaultValue = NULL;

    /*判断buffer是否为空*/
    if (NULL == pucBufferOut)
    {
       return E_ETHERCAT_ERROR_DATA_BUFF_NULL;
    }
    /*判断读取数据长度是否合法*/
    if ((usBufferLengthIn <= SDO_MIN_LENGTH) || (usBufferLengthIn > SDO_UP_MAX_LENGTH))
    {
       return E_ETHERCAT_ERROR_DATA_LENGTH;
    }
    
    pucSDODefaultValue = (uint8_t *)(gpSDOObjectDictionary[SDO_ARRAY_DEFAULT_DOWN_INDEX].pVarPtr);
    /*从对象字典中读取数据*/

    memcpy(pucBufferOut, pucSDODefaultValue, usBufferLengthIn);

    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:SDODictionaryUpWrite
*功能描述:邮箱对象字典写
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e SDODictionaryUpWrite(uint8_t *pucBufferIn, uint16_t usBufferLengthIn)
{       
    uint8_t *pucSDODefaultValue = NULL;


    /*判断buffer是否为空*/
    if (NULL == pucBufferIn)
    {
        return E_ETHERCAT_ERROR_DATA_BUFF_NULL;
    }
    /*判断写入数据长度是否合法*/
    if ((usBufferLengthIn <= SDO_MIN_LENGTH) || (usBufferLengthIn > SDO_UP_MAX_LENGTH))
    {
        return E_ETHERCAT_ERROR_DATA_LENGTH;
    }

    pucSDODefaultValue = (uint8_t *)(gpSDOObjectDictionary[SDO_ARRAY_DEFAULT_UP_INDEX].pVarPtr);

    memcpy(pucSDODefaultValue + 1, pucBufferIn, usBufferLengthIn);
       
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:SDODictionaryUpFlagSet
*功能描述:邮箱对象字典标志置位
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e SDODictionaryUpFlagSet(SDOUpStatus_e eUpFlagIn)
{   
    uint8_t *pucSDODefaultValue = NULL;
    
     /* 入参判断*/
    if (NULL == eUpFlagIn)
    {
        return  E_ETHERCAT_ERROR_DATA_BUFF_NULL;
    }

    pucSDODefaultValue = (uint8_t *)(gpSDOObjectDictionary[SDO_ARRAY_DEFAULT_UP_INDEX].pVarPtr);

    switch(eUpFlagIn)
    {
    case E_EtherCAT_SDO_NO_READ:
    {
        /**/        
        *pucSDODefaultValue = E_EtherCAT_SDO_NO_READ;
        break;
    }
    case E_EtherCAT_SDO_ALREADY_READ:
    {
        /**/        
        *pucSDODefaultValue = E_EtherCAT_SDO_ALREADY_READ;
        break;
    }
    default:
    {
        return E_ETHERCAT_ERROR_SET_UP_FlAG;
    }
    }
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:EtherCATMainLoop
*功能描述:EtherCAT主循环，完成通信同步和状态切换
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e EtherCATMainLoop()
{
    if (bRunApplication)
    {        
        /*EtherCAT主循环*/
        MainLoop();
    }
            
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:EtherCATPLCStatusCheck
*功能描述:PLC状态检测
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e EtherCATPLCStatusCheck(EtherCATPLCStatus_e *peEtherCATPLCStatusOut)
{
    /* 入参判断*/
    if (NULL == peEtherCATPLCStatusOut)
    {
        return  E_ETHERCAT_ERROR_DATA_BUFF_NULL;
    }
    /*判断PLC是否处于SAFEOP或者OP*/
    if (bEcatInputUpdateRunning)
    {           
        *peEtherCATPLCStatusOut = E_EtherCAT_PLC_SAFE;
        /*如果处于OP*/
        if (bEcatOutputUpdateRunning)
        {            
            *peEtherCATPLCStatusOut = E_EtherCAT_PLC_ON_LINE;
        }
    }
    else 
    {
        /*PLC不在线*/
        *peEtherCATPLCStatusOut = E_EtherCAT_PLC_OFF_LINE;
    }

    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:ET1100DriverInit
*功能描述:进行ET1100驱动初始化
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e ET1100DriverInit(void)
{
#if 0
	if(0 != ET1100DriverHardWareInit())
    {
        return E_ETHERCAT_ERROR_INIT_PARA;
    }
#endif
	/*复位LAN9252*/
	ResetLan9252();
	/*初始化FSMC接口,无返回值*/
	FSMC_Init();


    if (0 != MainInit())
    {
        return E_ETHERCAT_ERROR_INIT_PARA;
    }
    
    bRunApplication = TRUE;

    return E_ETHERCAT_ERROR_NONE;
}


#if 0   //此处修改为FSMC接口，不再使用IO模块总线具体实现方法见FSMC.c文件
/******************************************************************
*                         局部函数实现                            *
******************************************************************/
/******************************************************************
*函数名称:ET1100DriverInit
*功能描述:进行ET1100驱动初始化
*输入参数:无
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
static uint8_t ET1100DriverHardWareInit(void)
{  
   /*配置所有GPIO管脚*/
     GPIO_InitTypeDef GPIO_InitStructure;
    /*开启GPIOD,E的时钟*/
    RCC_AHB1PeriphClockCmd(GPIOA_CLOCK_ENABLE|GPIOB_CLOCK_ENABLE|GPIOC_CLOCK_ENABLE|GPIOD_CLOCK_ENABLE|GPIOE_CLOCK_ENABLE, ENABLE);
    /*清空*/
    memset(&GPIO_InitStructure,0,sizeof(GPIO_InitTypeDef));
    /*将PB10配置成输入模式*/
    GPIO_InitStructure.GPIO_Pin = ET1100_ROM_LOADED_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;    
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_Init(ET1100_ROM_LOADED_GPIO, &GPIO_InitStructure);

    /*配置地址线GPIOE为输出模式*/
    GPIO_InitStructure.GPIO_Pin = ADDRESS_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(ADDRESS_BUS_GPIO, &GPIO_InitStructure);

    /*写信号置输出模式*/
    GPIO_InitStructure.GPIO_Pin = ET1100_WR_PIN;
    GPIO_Init(ET1100_WR_GPIO, &GPIO_InitStructure);
    /*读信号置输出模式*/
    GPIO_InitStructure.GPIO_Pin = ET1100_RD_PIN;
    GPIO_Init(ET1100_RD_GPIO, &GPIO_InitStructure);
    /*片选信号置输出模式*/
    GPIO_InitStructure.GPIO_Pin = ET1100_CS_PIN;
    GPIO_Init(ET1100_CS_GPIO, &GPIO_InitStructure);

    /*配置数据线为输入模式*/ 
    GPIO_InitStructure.GPIO_Pin = DATA_PIN;    
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;     
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(DATA_BUS_GPIO, &GPIO_InitStructure);

    /*初始化完成后将写与读信号置高电平*/
    GPIO_SetBits(ET1100_WR_GPIO,ET1100_WR_PIN); 

    GPIO_SetBits(ET1100_RD_GPIO,ET1100_RD_PIN); 

    /*拉高片选信号*/
    GPIO_SetBits(ET1100_CS_GPIO,ET1100_CS_PIN); 

    /*配置BUSY信号为输入模式*/
    memset(&GPIO_InitStructure,0,sizeof(GPIO_InitTypeDef));
    GPIO_InitStructure.GPIO_Pin = ET1100_BUSY_PIN;    
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;     
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(ET1100_BUSY_GPIO, &GPIO_InitStructure);
    
    return 0;
}
#endif
/******************************************************************
*函数名称:SDOSubIndexAlloc
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/02                             we016 
******************************************************************/
static ET1100DriverError_e SDOSubIndexAlloc(AnalogGroup_t *ptAnalogGroupIn, uint16_t ObjAccess, 
                                            OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, uint8_t *pucSDOSubIndexCount)
{
    uint8_t i = 0;
    uint8_t DictionaryAnalogCount = 0;
    uint8_t ucAnalogCount = ptAnalogGroupIn->ucDataCount;
    AnalogInfo_t *ptAnalogInfo = ptAnalogGroupIn->ptAnalogInfo;
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;

    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptAnalogGroupIn);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppEntryDescOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucSDOSubIndexCount);

    ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
    *ppEntryDescOut = NULL;
        
    for (i=0; i<ucAnalogCount; i++, ptAnalogInfo++)
    {

        if (ptAnalogInfo->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            if (DictionaryAnalogCount == 0)
            {
                ptSubIndexArr = ptSubIndexArr + 1;
            }

            switch(ptAnalogInfo->ucDataByteLength)
            {
            case TWO_BYTE_TRANSMIT_TYPE:     /*2字节传输*/
            {
                ptSubIndexArr->DataType = DEFTYPE_UNSIGNED16;
                break;
            }
            case FOUR_BYTE_TRANSMIT_TYPE:    /*4字节传输*/
            {
                ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
                break;
            }
            case EIGHT_BYTE_TRANSMIT_TYPE:   /*8字节传输*/
            {
                ptSubIndexArr->DataType = DEFTYPE_UNSIGNED64;
                break;
            }
            default:
            {
            }
            }
            ptSubIndexArr->BitLength = ptAnalogInfo->ucDataBitLength;
            ptSubIndexArr->ObjAccess = ObjAccess;

            DictionaryAnalogCount++;
            ptSubIndexArr++;
        }

    }

    if (DictionaryAnalogCount != 0)
    {
        *ppEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM *)pucDictionaryCurPtr;
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArr;

        /* 赋值第一个subIndex*/
        ptSubIndexArr = ptSubIndexArr - DictionaryAnalogCount - 1;
        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED8;
        ptSubIndexArr->BitLength = ET1100_DRIVER_BYTE_SIZE;
        ptSubIndexArr->ObjAccess = ObjAccess;        
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    *pucSDOSubIndexCount = DictionaryAnalogCount;
    
    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:ConfigSDOSubIndexAlloc
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/02                             we016 
******************************************************************/
static ET1100DriverError_e ConfigSDOSubIndexAlloc(ConfigGroup_t *ptConfigGroupIn, uint16_t ObjAccess, 
                                            OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, uint8_t *pucSDOSubIndexCount)
{
    uint8_t i = 0;
    uint8_t DictionaryConfigCount = 0;
    uint8_t ucConfigCount = ptConfigGroupIn->ucConfigCount;
    ConfigInfo_t *ptConfigInfo = ptConfigGroupIn->ptConfigInfo;
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;

    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptConfigGroupIn);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppEntryDescOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucSDOSubIndexCount);

    ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
    *ppEntryDescOut = NULL;
        
    for (i=0; i<ucConfigCount; i++, ptConfigInfo++)
    {
        if (DictionaryConfigCount == 0)
        {
            ptSubIndexArr = ptSubIndexArr + 1;
        }

        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
        ptSubIndexArr->BitLength = ptConfigInfo->ucDataBitLength;
        ptSubIndexArr->ObjAccess = ObjAccess;

        DictionaryConfigCount++;
        ptSubIndexArr++;
    }

    if (DictionaryConfigCount != 0)
    {
        *ppEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM *)pucDictionaryCurPtr;
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArr;

        /* 赋值第一个subIndex*/
        ptSubIndexArr = ptSubIndexArr - DictionaryConfigCount - 1;
        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED8;
        ptSubIndexArr->BitLength = ET1100_DRIVER_BYTE_SIZE;
        ptSubIndexArr->ObjAccess = ACCESS_READWRITE;        
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    *pucSDOSubIndexCount = DictionaryConfigCount;
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:ConfigSDOSubIndexAlloc
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/02                             we016 
******************************************************************/
static ET1100DriverError_e SpecialConfigSDOSubIndexAlloc(ConfigGroup_t *ptConfigGroupIn, uint16_t ObjAccess, 
                                            OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, uint8_t *pucSDOSubIndexCount)
{
    uint8_t i = 0;
    uint8_t DictionaryConfigCount = 0;
    uint8_t ucConfigCount = ptConfigGroupIn->ucConfigCount;
    ConfigInfo_t *ptConfigInfo = ptConfigGroupIn->ptConfigInfo;
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;

    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptConfigGroupIn);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppEntryDescOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucSDOSubIndexCount);

    ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
    *ppEntryDescOut = NULL;
    ucConfigCount = ucConfigCount + DICTIONARY_SPECIAL_STATION_AND_IDENT_COUNT;
    
    for (i=0; i<ucConfigCount; i++)
    {
        if (DictionaryConfigCount == 0)
        {
            ptSubIndexArr = ptSubIndexArr + 1;
        }

        if (i<DICTIONARY_SPECIAL_STATION_AND_IDENT_COUNT)
        {
            ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
            ptSubIndexArr->BitLength = 32;
            ptSubIndexArr->ObjAccess = ObjAccess;
            
            DictionaryConfigCount++;
            ptSubIndexArr++;
        }
        else
        {
            ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
            ptSubIndexArr->BitLength = ptConfigInfo->ucDataBitLength;
            ptSubIndexArr->ObjAccess = ObjAccess;
            
            DictionaryConfigCount++;
            ptSubIndexArr++;
            ptConfigInfo++;
        }
    }

    if (DictionaryConfigCount != 0)
    {
        *ppEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM *)pucDictionaryCurPtr;
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArr;

        /* 赋值第一个subIndex*/
        ptSubIndexArr = ptSubIndexArr - DictionaryConfigCount - 1;
        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED16;
        ptSubIndexArr->BitLength = ET1100_DRIVER_WORD_SIZE;
        ptSubIndexArr->ObjAccess = ACCESS_READ;        
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    *pucSDOSubIndexCount = DictionaryConfigCount;
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:ConfigSDOSubIndexAlloc
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/02                             we016 
******************************************************************/
static ET1100DriverError_e ConfigurationSubIndexAlloc(OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut)
{
    uint8_t DictionaryConfigCount = 0;
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;
    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppEntryDescOut);

    ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
    *ppEntryDescOut = NULL;
        
    if (DictionaryConfigCount == 0)
    {
        ptSubIndexArr = ptSubIndexArr + 1;
    }

    ptSubIndexArr->DataType = DEFTYPE_VISIBLESTRING;
    ptSubIndexArr->BitLength = BYTE2BIT(6);
    ptSubIndexArr->ObjAccess = ACCESS_WRITE;

    DictionaryConfigCount++;
    ptSubIndexArr++;

    if (DictionaryConfigCount != 0)
    {
        *ppEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM *)pucDictionaryCurPtr;
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArr;

        /* 赋值第一个subIndex*/
        ptSubIndexArr = ptSubIndexArr - DictionaryConfigCount - 1;
        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED16;
        ptSubIndexArr->BitLength = ET1100_DRIVER_WORD_SIZE;
        ptSubIndexArr->ObjAccess = ACCESS_READ;        
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:ConfigSDOSubIndexAlloc
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/02                             we016 
******************************************************************/
static ET1100DriverError_e DetectedModuleListSubIndexAlloc(OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut,uint8_t WriteEnable)
{
    uint8_t i = 0;
    uint8_t DictionaryConfigCount = 0;
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;
    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppEntryDescOut);

    ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
    *ppEntryDescOut = NULL;

    for (i=0; i<MAX_SLAVE_STATION_COUNT; i++)
    {
        if (DictionaryConfigCount == 0)
        {
            ptSubIndexArr = ptSubIndexArr + 1;
        }

        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
        ptSubIndexArr->BitLength = ET1100_DRIVER_DOUBLE_WORD_SIZE;
        if(WriteEnable==1)  ptSubIndexArr->ObjAccess = ACCESS_READWRITE;
        else                ptSubIndexArr->ObjAccess = ACCESS_READ;

        DictionaryConfigCount++;
        ptSubIndexArr++;
    }
    if (DictionaryConfigCount != 0)
    {
        *ppEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM *)pucDictionaryCurPtr;
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArr;

        /* 赋值第一个subIndex*/
        ptSubIndexArr = ptSubIndexArr - DictionaryConfigCount - 1;
        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED8;
        ptSubIndexArr->BitLength = ET1100_DRIVER_BYTE_SIZE;
        ptSubIndexArr->ObjAccess = ACCESS_READ;        
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/02                             we016 
******************************************************************/
static ET1100DriverError_e PDODownFirstSubIndexAlloc(AnalogGroup_t *ptDownAnalogGroupIn,  
                DigitalGroup_t *ptDownDigitalGroupIn, uint16_t ObjAccessIn, OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, 
                uint8_t *pucDownDigitalSubIndexCountOut, uint8_t *pucDownAnalogSubIndexCountOut)
{
    uint8_t ucDownAnalogCount = 0;   
    uint8_t ucDownDigitalCount = 0;
    uint8_t ucDownSubIndexCount = 0;
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;
    uint8_t i = 0;


    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppEntryDescOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucDownDigitalSubIndexCountOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucDownAnalogSubIndexCountOut);

    *ppEntryDescOut = NULL;
    *pucDownDigitalSubIndexCountOut = 0;
    *pucDownAnalogSubIndexCountOut = 0;


    /* 获取下行模拟量SUBINDEX个数*/
    if (ptDownAnalogGroupIn != NULL)
    {
        ucDownAnalogCount = GetAnalogSubIndexCount(ptDownAnalogGroupIn->ucDataCount, ptDownAnalogGroupIn->ptAnalogInfo);
    }

    /* 获取下行数字量SUBINDEX个数*/
    if (ptDownDigitalGroupIn != NULL)
    {
        ucDownDigitalCount = GetDigitalSubIndexCount(ptDownDigitalGroupIn->ucDataCount, ptDownDigitalGroupIn->ptDigitalInfo);
    }

    /* 初始化SUBINDEX数组*/
    ucDownSubIndexCount = ucDownAnalogCount + ucDownDigitalCount;
    if (ucDownSubIndexCount > 0)
    {
        /*初始化第一个SUBINDEX */
        ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED8;
        ptSubIndexArr->BitLength = ET1100_DRIVER_BYTE_SIZE;
        ptSubIndexArr->ObjAccess = ObjAccessIn;
        ptSubIndexArr = ptSubIndexArr + 1;

        /* 初始化其它SUBINDEX */
        for (i=0; i<ucDownSubIndexCount; i++, ptSubIndexArr++)
        {
            ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
            ptSubIndexArr->BitLength = ET1100_DRIVER_DOUBLE_WORD_SIZE;
            ptSubIndexArr->ObjAccess = ObjAccessIn;
        }

        /* 补齐*/
        if (ucDownDigitalCount%ET1100_DRIVER_WORD_SIZE != 0)
        {
            ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
            ptSubIndexArr->BitLength = ET1100_DRIVER_DOUBLE_WORD_SIZE;
            ptSubIndexArr->ObjAccess = ObjAccessIn;
            ptSubIndexArr++;
        }

        /* 结束处理*/
        *ppEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM     *)pucDictionaryCurPtr;
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArr;

    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    *pucDownDigitalSubIndexCountOut = ucDownDigitalCount;
    *pucDownAnalogSubIndexCountOut = ucDownAnalogCount;

    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDOUpFirstSubIndexAlloc(AnalogGroup_t *ptUpAnalogGroupIn, DigitalGroup_t *ptUpDigitalGroupIn,
                  DigitalGroup_t *ptWarnDigitalGroupIn, uint16_t ObjAccessIn, OBJCONST TSDOINFOENTRYDESC OBJMEM **ppEntryDescOut, 
                  uint8_t *pucUpDigitalSubIndexOut, uint8_t *pucUpAnalogSubIndexOut, uint8_t *pucWarnSubIndexOut)
{
    uint8_t ucUpAnalogCount = 0;   
    uint8_t ucUpDigitalCount = 0;    
    uint8_t ucWarnCount = 0;
    uint8_t ucUpSubIndexCount = 0;
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;
    uint8_t i = 0;
    

    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppEntryDescOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucUpDigitalSubIndexOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucUpAnalogSubIndexOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(pucWarnSubIndexOut);

    *ppEntryDescOut = NULL;
    *pucUpDigitalSubIndexOut = 0;
    *pucUpAnalogSubIndexOut = 0;
    *pucWarnSubIndexOut = 0;

    /* 获取上行模拟量SUBINDEX个数*/
    if (ptUpAnalogGroupIn != NULL)
    {
        ucUpAnalogCount = GetAnalogSubIndexCount(ptUpAnalogGroupIn->ucDataCount, ptUpAnalogGroupIn->ptAnalogInfo);
    }

    /* 获取上行数字量SUBINDEX个数*/
    if (ptUpDigitalGroupIn != NULL)
    {
        ucUpDigitalCount = GetDigitalSubIndexCount(ptUpDigitalGroupIn->ucDataCount, ptUpDigitalGroupIn->ptDigitalInfo);
    }

    /* 获取告警SUBINDEX个数*/
    if (ptWarnDigitalGroupIn != NULL)
    {
        ucWarnCount = GetDigitalSubIndexCount(ptWarnDigitalGroupIn->ucDataCount, ptWarnDigitalGroupIn->ptDigitalInfo);
    }

    /* 初始化SUBINDEX数组 */
    ucUpSubIndexCount = ucUpAnalogCount + ucUpDigitalCount + ucWarnCount;
    if (ucUpSubIndexCount != 0)
    {    
        ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
        /* 初始化第一个subIndex*/
        ptSubIndexArr->DataType = DEFTYPE_UNSIGNED8;
        ptSubIndexArr->BitLength = ET1100_DRIVER_BYTE_SIZE;
        ptSubIndexArr->ObjAccess = ObjAccessIn;
        ptSubIndexArr = ptSubIndexArr + 1;

        /* 初始化其它SUBINDEX */
        for (i=0; i<ucUpSubIndexCount; i++, ptSubIndexArr++)
        {
            ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
            ptSubIndexArr->BitLength = ET1100_DRIVER_DOUBLE_WORD_SIZE;
            ptSubIndexArr->ObjAccess = ObjAccessIn;
        }

        /* 补齐*/
        if ((ucUpDigitalCount + ucWarnCount)%ET1100_DRIVER_WORD_SIZE != 0)
        {
            ptSubIndexArr->DataType = DEFTYPE_UNSIGNED32;
            ptSubIndexArr->BitLength = ET1100_DRIVER_DOUBLE_WORD_SIZE;
            ptSubIndexArr->ObjAccess = ObjAccessIn;
            ptSubIndexArr++;            
        }
        
        /* 结束处理*/
        *ppEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM     *)pucDictionaryCurPtr; 
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArr;

    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    *pucUpDigitalSubIndexOut = ucUpDigitalCount;
    *pucUpAnalogSubIndexOut = ucUpAnalogCount;
    *pucWarnSubIndexOut = ucWarnCount;
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/05                               we016 
******************************************************************/
static ET1100DriverError_e PDOSecondSubIndexAlloc(uint8_t ucFirstSubIndexCountIn, PDOFirstValue_t *ptPDOFirstValueIn, 
                     UINT16 usSecondObjectAccessIn, OBJCONST TSDOINFOENTRYDESC OBJMEM **ppSecondEntryDescOut, uint8_t ucPDOSubIndeStartAddrIn)
{
    TSDOINFOENTRYDESC *ptSubIndexArr = NULL;
    uint32_t *puiFirstValue = NULL;
    uint8_t ucBitLength = 0;    
    uint8_t i = 0;
    uint32_t uiTotalBitLength = 0;


    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptPDOFirstValueIn);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppSecondEntryDescOut);

    if (ucFirstSubIndexCountIn <= 0)
    {
        return E_ETHERCAT_ERROR_INIT_PARA;
    }

    *ppSecondEntryDescOut = NULL;
    
    /* 初始化SECOND SUBINDEX的第一个元素*/
    ptSubIndexArr = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;
    ptSubIndexArr->DataType = DEFTYPE_UNSIGNED8;
    ptSubIndexArr->BitLength = ET1100_DRIVER_BYTE_SIZE;
    ptSubIndexArr->ObjAccess =  ACCESS_READ;
    ptSubIndexArr = ptSubIndexArr + 1;

    /* 根据FirstValue最后一个字节的类型，赋值SecondSubIndex */
    puiFirstValue = ptPDOFirstValueIn->auiFirstValue;
    puiFirstValue = puiFirstValue + ucPDOSubIndeStartAddrIn;
    uiTotalBitLength = 0;
    for (i=0; i<ucFirstSubIndexCountIn; i++, puiFirstValue++, ptSubIndexArr++)
    {
        /* 根据数据类型初始化DataType、BitLength字段*/
        ucBitLength = (uint8_t)((*puiFirstValue)&PDO_LENGTH_IN_FIRST_VALUE);
        uiTotalBitLength = uiTotalBitLength + ucBitLength;
        switch (ucBitLength)
        {
        case ET1100_DRIVER_BIT_SIZE:
        {
            ptSubIndexArr->DataType = DEFTYPE_BOOLEAN;
            break;
        }
        case ET1100_DRIVER_WORD_SIZE:
        {
            ptSubIndexArr->DataType = DEFTYPE_UNSIGNED16;
            break;
        }
        default:
            break;
        }

        /* 初始化BitLength、ObjAccess字段*/
        ptSubIndexArr->BitLength = ucBitLength;             
        ptSubIndexArr->ObjAccess = usSecondObjectAccessIn;

    }   

    /* 补齐*/
    if (uiTotalBitLength%ET1100_DRIVER_WORD_SIZE != 0)
    {
        ptSubIndexArr->DataType = 0x0000;
        ptSubIndexArr->BitLength = ET1100_DRIVER_WORD_SIZE - uiTotalBitLength%ET1100_DRIVER_WORD_SIZE;             
        ptSubIndexArr->ObjAccess = 0;
        ptSubIndexArr++;
    }
    
    /* 结束处理*/
    *ppSecondEntryDescOut = (OBJCONST TSDOINFOENTRYDESC OBJMEM *)pucDictionaryCurPtr;
    pucDictionaryCurPtr = (uint8_t *)(ptSubIndexArr);

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);

    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e SDOValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn)
{
    uint8_t i = 0;
    DictionaryAnalog_t *ptDictionaryAnalog = NULL;
    uint16_t *pusAnalog = NULL;
    uint8_t ucAnalogCount = 0;
    AnalogInfo_t *ptAnalogInfo = NULL;
    uint8_t ucSubIndexCount = 0;


    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptAnalogGroupIn);
    
    *ppValueOut = NULL;
    ptDictionaryAnalog = (DictionaryAnalog_t *)pucDictionaryCurPtr;
    
    ucAnalogCount = ptAnalogGroupIn->ucDataCount;
    ptAnalogInfo = ptAnalogGroupIn->ptAnalogInfo;
    pusAnalog = ptDictionaryAnalog->usAnalog;
    ucSubIndexCount = 0;
    for (i=0; i<ucAnalogCount; i++, ptAnalogInfo++)
    {
        if (ptAnalogInfo->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            *pusAnalog = 0;
            ptAnalogInfo->ucStartBit = 0;
            ptAnalogInfo->pucEtherCATDictionaryAddr = (uint8_t *)pusAnalog;
            pusAnalog = (uint16_t *)(((uint8_t *)pusAnalog) + ptAnalogInfo->ucDataByteLength);
            ucSubIndexCount++;
        }
    }

    ptDictionaryAnalog->usSubIndex0 = ucSubIndexCount;    

    pucDictionaryCurPtr = (uint8_t *)pusAnalog;
    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    *ppValueOut = (void MBXMEM *)ptDictionaryAnalog;

    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e ConfigSDOValueAlloc(void MBXMEM **ppValueOut, ConfigGroup_t *ptConfigGroupIn)
{
    uint8_t *pucValueAddr = 0;

    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptConfigGroupIn);
    
    *ppValueOut = NULL;
    
    pucValueAddr = (ptConfigGroupIn->ptConfigInfo->pucConfigDataStartAddr)-SLAVE_SDO_CONFIG_VALUE_OFFSET;

    *ppValueOut = (void MBXMEM *)pucValueAddr;

    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e SpecialConfigSDOValueAlloc(void MBXMEM **ppValueOut, uint8_t ucSlaveTopoglyIn, ConfigGroup_t *ptConfigGroupIn)
{
    uint8_t *pucValueAddr = NULL;
    uint8_t ucConfigCount = 0;
    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);
    pucValueAddr = (uint8_t *)pucDictionaryCurPtr;

    *ppValueOut = NULL;
    ucConfigCount = ptConfigGroupIn->ucConfigCount;
    gtaSlaveConfigType[ucSlaveTopoglyIn].pucConfigDataStartAddr = pucValueAddr;
    *(uint16_t *)pucValueAddr = gtaSlaveConfigType[ucSlaveTopoglyIn].ucSlaveConfigCount;
    ucConfigCount = ucConfigCount + DICTIONARY_SPECIAL_STATION_AND_IDENT_COUNT;
    pucDictionaryCurPtr = pucDictionaryCurPtr + (ucConfigCount*DICTIONARY_SPECIAL_SDO_CONFIG_SIZE) + DICTIONARY_SPECIAL_SDO_CONFIG_SIZE;
    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);

    *ppValueOut = (void MBXMEM *)pucValueAddr;

    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e DictionarySDONameAlloc(UCHAR **ppNameOut, DictionaryName_e eDictionaryNameIn, 
                                      uint8_t ucSlaveIndexIn, uint8_t *pucSlaveStringCount)
{
    uint8_t *pucDictionaryName = NULL;
    uint8_t ucSlaveStringCount = 0;
    uint16_t usSlaveStringLength = 0;
    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppNameOut);

    *ppNameOut = NULL;
    
    pucDictionaryName = (uint8_t *)pucDictionaryCurPtr;

    switch (eDictionaryNameIn)
    {
    case E_DICTIONARY_NAME_SDO_DIAGNOSIS:
    {
        if (ucSlaveIndexIn == 0)
        {
            strcpy((char *)pucDictionaryName, "Adapter Diagnosis");
        }
        else
        {
            SlaveSDONameAlloc(&pucDictionaryName, ucSlaveIndexIn, E_DICTIONARY_NAME_SDO_DIAGNOSIS, 
                               &ucSlaveStringCount, &usSlaveStringLength);
        }
        break;
    }
    case E_DICTIONARY_NAME_SDO_CONFIG:
    {
        SlaveSDONameAlloc(&pucDictionaryName, ucSlaveIndexIn+1, E_DICTIONARY_NAME_SDO_CONFIG, 
                                   &ucSlaveStringCount, &usSlaveStringLength);
        break;
    }
    case E_DICTIONARY_NAME_SDO_SPECIAL_CONFIG:
    {
        break;
    }
    default:
    {
        return E_ETHERCAT_ERROR_DICTIONARY_NAME_TYPE;
    }
    }

    pucDictionaryCurPtr = pucDictionaryCurPtr + usSlaveStringLength;
    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    *ppNameOut = pucDictionaryName;
    *pucSlaveStringCount = ucSlaveStringCount;
    return E_ETHERCAT_ERROR_NONE;

}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e DictionaryNameAlloc(UCHAR **ppNameOut, DictionaryName_e eDictionaryNameIn, uint8_t ucSlaveIndexIn)
{
    uint8_t ucaDictionaryName[DICTIONARY_NAME_ARR_SIZE];
    uint8_t *pucDictionaryName = NULL;


    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppNameOut);

    *ppNameOut = NULL;
    
    pucDictionaryName = (uint8_t *)pucDictionaryCurPtr;
    memset(ucaDictionaryName, 0, sizeof(ucaDictionaryName));

    switch (eDictionaryNameIn)
    {
    case E_DICTIONARY_NAME_SDO_DIAGNOSIS:
    {
        if (ucSlaveIndexIn == 0)
        {
            strcpy((char *)pucDictionaryName, "Adapter Diagnosis");
        }
        else
        {
            sprintf((char *)ucaDictionaryName, "Slave-%d Diagnosis", ucSlaveIndexIn);
            strcpy((char *)pucDictionaryName, (char const *)ucaDictionaryName);
        }
        break;
    }
    case E_DICTIONARY_NAME_SDO_SPECIAL_CONFIG:
    {
        if (ucSlaveIndexIn == 0)
        {
            strcpy((char *)pucDictionaryName, "Adapter Diagnosis");
        }
        else
        {
            sprintf((char *)ucaDictionaryName, "Slave-%d Diagnosis", ucSlaveIndexIn);
            strcpy((char *)pucDictionaryName, (char const *)ucaDictionaryName);
        }
        break;
    }
    case E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN:
    {
        if (ucSlaveIndexIn == 0)
        {
           strcpy((char *)pucDictionaryName, "Adapter Input");
        }
        else
        {
           sprintf((char *)ucaDictionaryName, "Slave-%d Input", ucSlaveIndexIn);
           strcpy((char *)pucDictionaryName, (char const *)ucaDictionaryName);
        }
        break;
    }
    case E_DICTIONARY_NAME_DOWN_PDO_SERVICE_WARN:
    {
        if (ucSlaveIndexIn == 0)
        {
           return E_ETHERCAT_ERROR_DICTIONARY_NAME_TYPE;
        }
        else
        {
           sprintf((char *)ucaDictionaryName, "Slave-%d Output", ucSlaveIndexIn);
           strcpy((char *)pucDictionaryName, (char const *)ucaDictionaryName);
        }
        break;
    }
    case E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN_MAPPING:
    {
        if (ucSlaveIndexIn == 0)
        {
           strcpy((char *)pucDictionaryName, "Adapter Input Mapping");
        }
        else
        {
           sprintf((char *)ucaDictionaryName, "Slave-%d Input Mapping", ucSlaveIndexIn);
           strcpy((char *)pucDictionaryName, (char const *)ucaDictionaryName);
        }
        break;
    }
    case E_DICTIONARY_NAME_DOWN_PDO_SERVICE_WARN_MAPPING:
    {
        sprintf((char *)ucaDictionaryName, "Slave-%d Output Mapping", ucSlaveIndexIn);
        strcpy((char *)pucDictionaryName, (char const *)ucaDictionaryName);
        break;
    }
    case E_DICTIONARY_NAME_SDO_CONFIGURATION:
    {
        if (ucSlaveIndexIn == 0)
        {
           strcpy((char *)pucDictionaryName, "Module Ident List");
        }
        else
        {
           sprintf((char *)ucaDictionaryName, "Slave-%d TypeName", ucSlaveIndexIn);
           strcpy((char *)pucDictionaryName, (char const *)ucaDictionaryName);
        }
        break;
    }
    default:
    {
        return E_ETHERCAT_ERROR_DICTIONARY_NAME_TYPE;
    }
    }

    pucDictionaryCurPtr = pucDictionaryCurPtr + strlen((char const *)pucDictionaryName) + 1;
    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    *ppNameOut = pucDictionaryName;
    
    return E_ETHERCAT_ERROR_NONE;

}
/******************************************************************
*函数名称:SlaveSDONameAlloc
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2014/12/16                               we014 
******************************************************************/
static ET1100DriverError_e SlaveSDONameAlloc(UCHAR **ppNameOut, uint8_t ucSlaveIndexIn, 
                                   DictionaryName_e eDictionaryNameIn, uint8_t *pucIdCountOut,uint16_t *pusStringLengthOut)
{
    GW_InterfaceResult_e eStatus = E_GW_ERROR_BUTT;
    uint8_t ucInfoRecordStartNum = 0;
    uint8_t ucInfoLengthAddr = 0;
    uint8_t ucOneIDStringLength = 0;
    uint16_t usTempBufferOutOffset = 0;
    uint16_t usTempBufferInOffset = 0;
    uint8_t ucIdConut = 0;
    uint8_t i = 0;
    uint8_t ucTemp[DIVIDE_STRING_LENGTH]={0x00};
    uint8_t ucDiagnoseTemp[DIAGNOSE_SDO_HEAD_LENGTH] = {'-','0','0',' ','D','i','a','g','n','o','s','i','s',0x00};
    uint8_t ucConfigTemp[CONFIG_SDO_HEAD_LENGTH] = {'-','0','0',' ','C','o','n','f','i','g',0x00};
    uint8_t ucStationNumLow=0;

    PRINTF("et1100driver\r\n");
    memset(ucStandardDeviceInfo, 0, sizeof(ucStandardDeviceInfo));
    /*拉取从站信息*/
    switch (eDictionaryNameIn)
    {
    case E_DICTIONARY_NAME_SDO_DIAGNOSIS:
    {
        ucInfoRecordStartNum = READ_SLAVE_DIAGNOSE_ANALOG_INFO_RECORD_NUM_START;
        ucInfoLengthAddr = DIAGNOSE_ANALOG_INFO_LENGTH_ADDR;
        /*偏移模块类型内容长度*/
        usTempBufferOutOffset += gtaSlaveModelScan[ucSlaveIndexIn-1].ucModelLength;
        
        /*赋值字符串'-00 Diagnosis/0'*/
        memcpy(ucStandardDeviceInfo+usTempBufferOutOffset, ucDiagnoseTemp, DIAGNOSE_SDO_HEAD_LENGTH);
        usTempBufferOutOffset = usTempBufferOutOffset + DIAGNOSE_SDO_HEAD_LENGTH;

        break;
    }
    case E_DICTIONARY_NAME_SDO_CONFIG:
    {
        ucInfoRecordStartNum = READ_SLAVE_CONFIG_INFO_RECORD_NUM_START;
        ucInfoLengthAddr = SLAVE_CONFIG_INFO_LENGTH_ADDR;
        /*偏移模块类型内容长度*/
        usTempBufferOutOffset += gtaSlaveModelScan[ucSlaveIndexIn-1].ucModelLength;
        
        /*赋值字符串'-00 Config/0'*/
        memcpy(ucStandardDeviceInfo+usTempBufferOutOffset, ucConfigTemp, CONFIG_SDO_HEAD_LENGTH);
        usTempBufferOutOffset = usTempBufferOutOffset + CONFIG_SDO_HEAD_LENGTH;

        break;
    }
    default:
    {
        return E_ETHERCAT_ERROR_DICTIONARY_NAME_TYPE;
    }
    }    
    memcpy(ucStandardDeviceInfo, &gtaSlaveModelScan[ucSlaveIndexIn-1].ucaModelName, gtaSlaveModelScan[ucSlaveIndexIn-1].ucModelLength);
    
    ucStandardDeviceInfo[gtaSlaveModelScan[ucSlaveIndexIn-1].ucModelLength+1] = ((ucSlaveIndexIn)>>SDO_SLAVE_STATION_GET_HIGH_OFFSET)|SDO_SLAVE_STATION_GET_ASCII;

    ucStationNumLow = ucSlaveIndexIn&0x0F;
    if (ucStationNumLow > 0x09)
    {
        ucStationNumLow = ucStationNumLow - 9;
        ucStationNumLow = ucStationNumLow|SDO_SLAVE_STATION_GET_ASCII_LOW;
    }
    else
    {
        ucStationNumLow = ucStationNumLow|SDO_SLAVE_STATION_GET_ASCII;
    }

    ucStandardDeviceInfo[gtaSlaveModelScan[ucSlaveIndexIn-1].ucModelLength+2] = ucStationNumLow;

    memset(ucSlaveInfoScan, 0 , sizeof(ucSlaveInfoScan));
    
    /*拉取从站信息*/
    eStatus = Modbus485RtuGetSlaveInfo((ucSlaveIndexIn-1), ucSlaveInfoScan, 
                    MAX_DEVICE_INFO_LENGTH, ucInfoRecordStartNum, ucInfoLengthAddr);
    if (E_GW_ERROR_NONE != eStatus)
    {
        return E_ETHERCAT_ERROR_DICTIONARY_NAME_TYPE;
    }
    memset(ucConfigDeviceInfo, 0, sizeof(ucConfigDeviceInfo));
    /*提取从站诊断信息字符串*/
    GetSlaveInfoString(eDictionaryNameIn, ucConfigDeviceInfo, ucSlaveInfoScan);
        
    /*解析字符串内容*/
    /*个数:1,长度:1,字符串:---*/

    /*组装字符串信息*/
    ucIdConut = *(uint8_t *)ucConfigDeviceInfo;
    usTempBufferInOffset = usTempBufferInOffset + sizeof(uint8_t);

    PRINTF("ET1100DRIVER 2478\r\n");

    for(i=0; i<ucIdConut; i++)
    {
        /*长度*/
        ucOneIDStringLength = ucConfigDeviceInfo[usTempBufferInOffset++];

        /*拷贝字符串内容*/
        memcpy(ucStandardDeviceInfo+usTempBufferOutOffset, ucConfigDeviceInfo+usTempBufferInOffset, ucOneIDStringLength);
        
        usTempBufferInOffset = usTempBufferInOffset + ucOneIDStringLength;
        usTempBufferOutOffset = usTempBufferOutOffset + ucOneIDStringLength;

        /*拷贝\000*/
        memcpy(ucStandardDeviceInfo+usTempBufferOutOffset, ucTemp, DIVIDE_STRING_LENGTH);
        usTempBufferOutOffset = usTempBufferOutOffset + DIVIDE_STRING_LENGTH;
    }
    /*\337*/
    memcpy(ucStandardDeviceInfo+usTempBufferOutOffset, ucTemp, DIVIDE_STRING_LENGTH);
    usTempBufferOutOffset = usTempBufferOutOffset + DIVIDE_STRING_LENGTH;

    /*给出名称*/
    memcpy(*ppNameOut, ucStandardDeviceInfo, usTempBufferOutOffset);
    *pucIdCountOut = ucIdConut;
    *pusStringLengthOut = usTempBufferOutOffset;

    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:GetSlaveInfoString
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2014/12/16                               we014 
******************************************************************/
void GetSlaveInfoString(DictionaryName_e eDictionaryNameIn, uint8_t *pucStringBuffOut, 
                                                uint8_t *pucSlaveInfoIn)
{
    uint16_t usTempBufferOutOffset = 0;
    uint16_t usTempBufferInOffset = 0;
    uint16_t usSlaveInfoLength = 0;
    uint16_t usOneIDStringLength = 0;
    uint8_t ucInfoStringOffset = 0;
    uint8_t ucSlaveStringCount = 0;

    switch (eDictionaryNameIn)
    {
    case E_DICTIONARY_NAME_SDO_DIAGNOSIS:
    {
        ucInfoStringOffset = SLAVE_NO_CONFIG_STRING_OFFSET;
        break;
    }
    case E_DICTIONARY_NAME_SDO_CONFIG:
    {
        ucInfoStringOffset = SLAVE_CONFIG_STRING_OFFSET;
        break;
    }
    default:
    {
        return;
    }
    }
    /*获取信息总长度*/
    usSlaveInfoLength = *(uint16_t *)pucSlaveInfoIn;

    usTempBufferOutOffset = usTempBufferOutOffset + sizeof(uint8_t);
    usTempBufferInOffset = usTempBufferInOffset + sizeof(uint16_t);

    while(usTempBufferInOffset<usSlaveInfoLength)
    {
        /*字符串长度*/
        usTempBufferInOffset = usTempBufferInOffset + ucInfoStringOffset;
        usOneIDStringLength = pucSlaveInfoIn[usTempBufferInOffset++];
        pucStringBuffOut[usTempBufferOutOffset++] = usOneIDStringLength;
        /*拷贝字符串*/
        memcpy(pucStringBuffOut+usTempBufferOutOffset, pucSlaveInfoIn+usTempBufferInOffset, usOneIDStringLength);
        /*偏移地址*/
        usTempBufferOutOffset = usTempBufferOutOffset + usOneIDStringLength;
        usTempBufferInOffset = usTempBufferInOffset + usOneIDStringLength;
        ucSlaveStringCount++;
    }
    *(uint8_t *)pucStringBuffOut = ucSlaveStringCount;

    return;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
static uint8_t SecondDigitalValueAlloc(DigitalGroup_t *ptDigitalGroupIn, uint8_t **ppucCurSecondValueInOut, 
                                                    uint8_t *pucDigitalCountOut)
{
    uint8_t *pucDigital = NULL;
    uint8_t ucDitigalCount = 0;
    DigitalInfo_t *ptDigitalInfo = NULL;
    uint8_t ucSubIndexCount = 0;
    uint8_t i = 0;
    uint8_t ucCurSubIndexCount = 0;


    ET1100_DRIVER_0_RETURN_NULL_CHECK(ptDigitalGroupIn);
    ET1100_DRIVER_0_RETURN_NULL_CHECK(ppucCurSecondValueInOut);
    ET1100_DRIVER_0_RETURN_NULL_CHECK(pucDigitalCountOut);
    
    pucDigital = *ppucCurSecondValueInOut;
    ucSubIndexCount = *pucDigitalCountOut;
    *pucDigital = 0;
    
    ucDitigalCount = ptDigitalGroupIn->ucDataCount;
    ptDigitalInfo = ptDigitalGroupIn->ptDigitalInfo;
    ucCurSubIndexCount = 0;
    for (i=0; i<ucDitigalCount; i++, ptDigitalInfo++)
    {
        if (ptDigitalInfo->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            if ((ucSubIndexCount > 0) && (ucSubIndexCount%ET1100_DRIVER_BYTE_SIZE == 0))
            {
                pucDigital++;                
                *pucDigital = 0;
            }
            ptDigitalInfo->ucStartBit = ucSubIndexCount%ET1100_DRIVER_BYTE_SIZE;
            ptDigitalInfo->pucEtherCATDictionaryAddr = pucDigital;
            ucSubIndexCount++;
            ucCurSubIndexCount++;
        }
    }

    *ppucCurSecondValueInOut = pucDigital;
    *pucDigitalCountOut = ucSubIndexCount;
    
    return ucCurSubIndexCount;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
static uint8_t SecondAnalogValueAlloc(AnalogGroup_t *ptAnalogGroupIn, uint8_t **ppucCurSecondValueInOut)
{
    uint16_t *pusAnalog = NULL;
    uint8_t ucAnalogCount = 0;
    AnalogInfo_t *ptAnalogInfo = NULL;
    uint8_t ucSubIndexCount = 0;
    uint8_t i = 0;
    uint8_t ucCurSubIndexCount = 0;


    ET1100_DRIVER_0_RETURN_NULL_CHECK(ptAnalogGroupIn);
    ET1100_DRIVER_0_RETURN_NULL_CHECK(ppucCurSecondValueInOut);
    
    pusAnalog = (uint16_t *)(*ppucCurSecondValueInOut);
    
    ucAnalogCount = ptAnalogGroupIn->ucDataCount;
    ptAnalogInfo = ptAnalogGroupIn->ptAnalogInfo;
    ucSubIndexCount = 0;
    for (i=0; i<ucAnalogCount; i++, ptAnalogInfo++)
    {
        if (ptAnalogInfo->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            *pusAnalog = 0;
            ptAnalogInfo->ucStartBit = 0;
            ptAnalogInfo->pucEtherCATDictionaryAddr = (uint8_t *)pusAnalog;
            pusAnalog = (uint16_t *)(((uint8_t *)pusAnalog) + ptAnalogInfo->ucDataByteLength);
            ucSubIndexCount++;
            ucCurSubIndexCount++;
        }
    }

    if (ucSubIndexCount > 0)
    {
        *ppucCurSecondValueInOut = (uint8_t *)pusAnalog;
    }
    
    return ucCurSubIndexCount;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
static uint8_t PDOFirstDigitalValueAlloc(DigitalGroup_t *ptDigitalGroupIn, uint8_t ucIndexIn, 
                uint8_t ucSubIndexIn, uint16_t usFirstIndexValue, uint32_t **ppuiCurFirstValueInOut)
{
    uint8_t i = 0;
    uint32_t *puiFirstValue = NULL;
    uint8_t ucDigitalCount = 0;
    DigitalInfo_t *ptDigitalInfo = NULL;
    uint8_t ucSubIndexCount = 0;
    uint32_t uiTemp = 0;
    uint32_t ucSubIndex = 0;


    ET1100_DRIVER_0_RETURN_NULL_CHECK(ptDigitalGroupIn);
    ET1100_DRIVER_0_RETURN_NULL_CHECK(ppuiCurFirstValueInOut);
    
    ucSubIndex = ucSubIndexIn;
    puiFirstValue = *ppuiCurFirstValueInOut;
    
    ucDigitalCount = ptDigitalGroupIn->ucDataCount;
    ptDigitalInfo = ptDigitalGroupIn->ptDigitalInfo;
    ucSubIndexCount = 0;
    for (i=0; i<ucDigitalCount; i++, ptDigitalInfo++)
    {
        if (ptDigitalInfo->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            /* SUBINDEX赋值-高2个字节*/
            *puiFirstValue = usFirstIndexValue + ucIndexIn*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM;
            *puiFirstValue = ((*puiFirstValue)<<16);

            /* 顺序赋值-第3个字节*/
            uiTemp = ucSubIndex;
            *puiFirstValue = ((uiTemp<<8) | (*puiFirstValue));

            /* 类型赋值-最后1个字节*/
            *puiFirstValue = (ET1100_DRIVER_BIT_SIZE | (*puiFirstValue));

            /* 结束本次处理*/
            puiFirstValue++;
            ucSubIndexCount++;
            ucSubIndex++;
        }
    }

    *ppuiCurFirstValueInOut = puiFirstValue;
    
    return ucSubIndexCount;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
static uint8_t PDOFirstAnalogValueAlloc(AnalogGroup_t *ptAnalogGroupIn, uint8_t ucIndexIn, 
                uint8_t ucSubIndexIn, uint16_t usFirstIndexValue, uint32_t **ppuiCurFirstValueInOut)
{
    uint8_t i = 0;
    uint32_t *puiFirstValue = NULL;
    uint8_t ucAnalogCount = 0;
    AnalogInfo_t *ptAnalogInfo = NULL;
    uint8_t ucSubIndexCount = 0;
    uint32_t uiTemp = 0;
    uint32_t ucSubIndex = 0;


    ET1100_DRIVER_0_RETURN_NULL_CHECK(ptAnalogGroupIn);
    ET1100_DRIVER_0_RETURN_NULL_CHECK(ppuiCurFirstValueInOut);
    
    ucSubIndex = ucSubIndexIn;
    puiFirstValue = *ppuiCurFirstValueInOut;
    
    ucAnalogCount = ptAnalogGroupIn->ucDataCount;
    ptAnalogInfo = ptAnalogGroupIn->ptAnalogInfo;
    ucSubIndexCount = 0;
    for (i=0; i<ucAnalogCount; i++, ptAnalogInfo++)
    {
        if (ptAnalogInfo->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            /* SUBINDEX赋值-高2个字节*/
            *puiFirstValue = usFirstIndexValue + ucIndexIn*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM;
            *puiFirstValue = ((*puiFirstValue)<<16);

            /* 顺序赋值-第3个字节*/
            uiTemp = ucSubIndex;
            *puiFirstValue = ((uiTemp<<8) | (*puiFirstValue));
            
            switch(ptAnalogInfo->ucDataByteLength)
            {
            case TWO_BYTE_TRANSMIT_TYPE:     /*2字节传输*/
            {
                /* 类型赋值-最后1个字节*/
                *puiFirstValue = (ET1100_DRIVER_WORD_SIZE | (*puiFirstValue));
                break;
            }
            case FOUR_BYTE_TRANSMIT_TYPE:    /*4字节传输*/
            {
                /* 类型赋值-最后1个字节*/
                *puiFirstValue = (ET1100_DRIVER_DOUBLE_WORD_SIZE | (*puiFirstValue));
                break;
            }
            default:
            {
            }
            }
            
            /* 结束本次处理*/
            puiFirstValue++;
            ucSubIndexCount++;
            ucSubIndex++;
        }
    }

    *ppuiCurFirstValueInOut = puiFirstValue;
    
    return ucSubIndexCount;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDOUpSecondDigitalValueAlloc(void MBXMEM **ppValueOut, DigitalGroup_t *ptDigitalGroupIn)
{
    uint8_t ucDigitalCount = 0;
    uint8_t ucUpSubIndexCount = 0;
    PDOSecondValue_t *ptPDOSecondValue = NULL;
    uint8_t *pucCurSecondValue = NULL;
    uint8_t ucDigitalSubIndexCount = 0;
    uint8_t ucPaddingCount = 0;


    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);

    *ppValueOut = NULL;
    ptPDOSecondValue = (PDOSecondValue_t *)pucDictionaryCurPtr;
    pucCurSecondValue = ptPDOSecondValue->aucPDOSecondValue;
    
    if (ptDigitalGroupIn != NULL)
    {
        ucDigitalCount = SecondDigitalValueAlloc(ptDigitalGroupIn, &pucCurSecondValue, &ucDigitalSubIndexCount);
    }

    if (ucDigitalCount !=0)
    {
        pucCurSecondValue = pucCurSecondValue + 1;
    }

    ucUpSubIndexCount = ucDigitalCount;
    if (ucUpSubIndexCount > 0)
    {
        /* 补齐*/
        ucPaddingCount = ET1100_DRIVER_WORD_SIZE - (ucDigitalCount)%ET1100_DRIVER_WORD_SIZE;
        if (ucPaddingCount >= ET1100_DRIVER_BYTE_SIZE)
        {
            *pucCurSecondValue = 0;
            pucCurSecondValue++;
        }
    
        ptPDOSecondValue->usSubIndex0 = ucUpSubIndexCount;
        *ppValueOut = (void MBXMEM *)ptPDOSecondValue;
        pucDictionaryCurPtr = (uint8_t *)pucCurSecondValue;
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDOUpSecondAnalogValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn)
{
    uint8_t ucAnalogCount = 0;
    uint8_t ucUpSubIndexCount = 0;
    PDOSecondValue_t *ptPDOSecondValue = NULL;
    uint8_t *pucCurSecondValue = NULL;

    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);

    *ppValueOut = NULL;
    ptPDOSecondValue = (PDOSecondValue_t *)pucDictionaryCurPtr;
    pucCurSecondValue = ptPDOSecondValue->aucPDOSecondValue;
    
    if (ptAnalogGroupIn != NULL)
    {
        ucAnalogCount = SecondAnalogValueAlloc(ptAnalogGroupIn, &pucCurSecondValue);
    }

    ucUpSubIndexCount = ucAnalogCount;

    if (ucUpSubIndexCount > 0)
    {
        ptPDOSecondValue->usSubIndex0 = ucUpSubIndexCount;
        *ppValueOut = (void MBXMEM *)ptPDOSecondValue;
        pucDictionaryCurPtr = (uint8_t *)pucCurSecondValue;
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDOUpWarnValueAlloc(void MBXMEM **ppValueOut, DigitalGroup_t *ptWarnGroupIn)
{
    uint8_t ucWarnCount = 0;
    uint8_t ucUpSubIndexCount = 0;
    PDOSecondValue_t *ptPDOSecondValue = NULL;
    uint8_t *pucCurSecondValue = NULL;
    uint8_t ucDigitalSubIndexCount = 0;
    uint8_t ucPaddingCount = 0;


    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);

    *ppValueOut = NULL;
    ptPDOSecondValue = (PDOSecondValue_t *)pucDictionaryCurPtr;
    pucCurSecondValue = ptPDOSecondValue->aucPDOSecondValue;
    
    if (ptWarnGroupIn != NULL)
    {
        ucWarnCount = SecondDigitalValueAlloc(ptWarnGroupIn, &pucCurSecondValue, &ucDigitalSubIndexCount);
    }

    if (ucWarnCount != 0)
    {
        pucCurSecondValue = pucCurSecondValue + 1;
    }

    ucUpSubIndexCount = ucWarnCount;
    if (ucUpSubIndexCount > 0)
    {
        /* 补齐*/
        ucPaddingCount = ET1100_DRIVER_WORD_SIZE - (ucWarnCount)%ET1100_DRIVER_WORD_SIZE;
        if (ucPaddingCount >= ET1100_DRIVER_BYTE_SIZE)
        {
            *pucCurSecondValue = 0;
            pucCurSecondValue++;
        }
    
        ptPDOSecondValue->usSubIndex0 = ucUpSubIndexCount;
        *ppValueOut = (void MBXMEM *)ptPDOSecondValue;
        pucDictionaryCurPtr = (uint8_t *)pucCurSecondValue;
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDODownSecondDigitalValueAlloc(void MBXMEM **ppValueOut, DigitalGroup_t *ptDigitalGroupIn)
{
    uint8_t ucDigitalCount = 0;
    uint8_t ucDownSubIndexCount = 0;
    PDOSecondValue_t *ptPDOSecondValue = NULL;
    uint8_t *pucCurSecondValue = NULL;
    uint8_t ucDigitalSubIndexCount = 0;
    uint8_t ucPaddingCount = 0;


    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);

    *ppValueOut = NULL;    
    ptPDOSecondValue = (PDOSecondValue_t *)pucDictionaryCurPtr;
    pucCurSecondValue = ptPDOSecondValue->aucPDOSecondValue;

    if (ptDigitalGroupIn != NULL)
    {
        ucDigitalCount = SecondDigitalValueAlloc(ptDigitalGroupIn, &pucCurSecondValue, &ucDigitalSubIndexCount);
    }

    if (ucDigitalCount != 0)
    {
        pucCurSecondValue = pucCurSecondValue + 1;
    }

    ucDownSubIndexCount = ucDigitalCount;
    if (ucDownSubIndexCount > 0)
    {    
        /* 补齐*/
        ucPaddingCount = ET1100_DRIVER_WORD_SIZE - ucDigitalCount%ET1100_DRIVER_WORD_SIZE;
        if (ucPaddingCount >= ET1100_DRIVER_BYTE_SIZE)
        {
            *pucCurSecondValue = 0;
            pucCurSecondValue++;
        }
    
        ptPDOSecondValue->usSubIndex0 = ucDownSubIndexCount;
        *ppValueOut = (void MBXMEM *)ptPDOSecondValue;
        pucDictionaryCurPtr = (uint8_t *)pucCurSecondValue;
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDODownSecondAnalogValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn)
{
    uint8_t ucAnalogCount = 0;
    uint8_t ucDownSubIndexCount = 0;
    PDOSecondValue_t *ptPDOSecondValue = NULL;
    uint8_t *pucCurSecondValue = NULL;

    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);

    *ppValueOut = NULL;    
    ptPDOSecondValue = (PDOSecondValue_t *)pucDictionaryCurPtr;
    pucCurSecondValue = ptPDOSecondValue->aucPDOSecondValue;

    if (ptAnalogGroupIn != NULL)
    {
        ucAnalogCount = SecondAnalogValueAlloc(ptAnalogGroupIn, &pucCurSecondValue);
    }

    ucDownSubIndexCount = ucAnalogCount;
    if (ucDownSubIndexCount > 0)
    {    
        ptPDOSecondValue->usSubIndex0 = ucDownSubIndexCount;
        *ppValueOut = (void MBXMEM *)ptPDOSecondValue;
        pucDictionaryCurPtr = (uint8_t *)pucCurSecondValue;
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDOUpFirstValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn, 
                                 DigitalGroup_t *ptDigitalGroupIn, DigitalGroup_t *ptWarnGroupIn, uint8_t ucUpIndexIn)
{
    uint8_t ucAnalogCount = 0;
    uint8_t ucDigitalCount = 0;
    uint8_t ucWarnCount = 0; 
    uint8_t ucSubIndex = 0;
    PDOFirstValue_t *ptPDOFirstValue = NULL;
    uint32_t *puiCurFirstValue = NULL;
    uint16_t usSubIndex0 = 0;
    uint8_t ucSubIndexBitSize = 0;
    uint16_t usSubIndexNum = 0;
    
    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);
    *ppValueOut = NULL;
    
    ptPDOFirstValue = (PDOFirstValue_t *)pucDictionaryCurPtr;
    puiCurFirstValue = ptPDOFirstValue->auiFirstValue;

    ucSubIndex = 1;
    if (ptDigitalGroupIn != NULL)
    {
        ucDigitalCount = PDOFirstDigitalValueAlloc(ptDigitalGroupIn, ucUpIndexIn, ucSubIndex, 
                            PDO_SECOND_UP_DICTIONARY_INDEX, &puiCurFirstValue);
        ucSubIndex = ucSubIndex + ucDigitalCount;
    }
    /* 补齐*/
    if (ucDigitalCount%ET1100_DRIVER_WORD_SIZE != 0)
    {
        usSubIndex0 =  usSubIndex0 + 1;
        usSubIndexNum = PDO_SECOND_UP_DICTIONARY_INDEX + ucUpIndexIn*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM;
        *puiCurFirstValue = usSubIndexNum<<16;
    
        *puiCurFirstValue = ((ucDigitalCount+1)<<8) | (*puiCurFirstValue);
    
        ucSubIndexBitSize = ET1100_DRIVER_WORD_SIZE - (ucDigitalCount%ET1100_DRIVER_WORD_SIZE);
        
        *puiCurFirstValue = (ucSubIndexBitSize | (*puiCurFirstValue));
        puiCurFirstValue++;
        ucSubIndex = ucSubIndex +1;
    }

    if (ptAnalogGroupIn != NULL)
    {
        ucAnalogCount = PDOFirstAnalogValueAlloc(ptAnalogGroupIn, ucUpIndexIn, ucSubIndex , 
                        PDO_SECOND_UP_DICTIONARY_INDEX+1, &puiCurFirstValue);
        ucSubIndex = ucSubIndex + ucAnalogCount;
    }

    if (ptWarnGroupIn != NULL)
    {
        ucWarnCount = PDOFirstDigitalValueAlloc(ptWarnGroupIn, ucUpIndexIn, ucSubIndex, 
                        PDO_SECOND_UP_DICTIONARY_INDEX+2, &puiCurFirstValue);
    }
    /* 补齐*/
    if (ucWarnCount%ET1100_DRIVER_WORD_SIZE != 0)
    {
        usSubIndex0 =  usSubIndex0 + 1;
        usSubIndexNum = (PDO_SECOND_UP_DICTIONARY_INDEX+2) + ucUpIndexIn*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM;
        *puiCurFirstValue = usSubIndexNum<<16;
    
        *puiCurFirstValue = ((ucWarnCount+1)<<8) | (*puiCurFirstValue);
    
        ucSubIndexBitSize = ET1100_DRIVER_WORD_SIZE - (ucWarnCount%ET1100_DRIVER_WORD_SIZE);
        
        *puiCurFirstValue = (ucSubIndexBitSize | (*puiCurFirstValue));
        puiCurFirstValue++;
        
    }

    if ((ucAnalogCount + ucDigitalCount + ucWarnCount) > 0)
    {
    
        usSubIndex0 = usSubIndex0 + ucAnalogCount + ucDigitalCount + ucWarnCount;
       
        
        ptPDOFirstValue->usSubIndex0 = usSubIndex0;
        *ppValueOut = (void MBXMEM *)ptPDOFirstValue;
        pucDictionaryCurPtr = (uint8_t *)puiCurFirstValue;
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);

    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDODownFirstValueAlloc(void MBXMEM **ppValueOut, AnalogGroup_t *ptAnalogGroupIn, 
                                 DigitalGroup_t *ptDigitalGroupIn, uint8_t ucDownIndexIn)
{
    uint8_t ucAnalogCount = 0;
    uint8_t ucDigitalCount = 0;
    uint8_t ucSubIndex = 0;
    PDOFirstValue_t *ptPDOFirstValue = NULL;
    uint32_t *puiCurFirstValue = NULL;
    uint16_t usSubIndex0 = 0;


    /* 不检查其它入参，在每种类型的子索引数组生成 的时候检查入参*/    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ppValueOut);
    
    *ppValueOut = NULL;
    ptPDOFirstValue = (PDOFirstValue_t *)pucDictionaryCurPtr;
    puiCurFirstValue = ptPDOFirstValue->auiFirstValue;

    ucSubIndex = 1;

    if (ptDigitalGroupIn != NULL)
    {
        ucDigitalCount = PDOFirstDigitalValueAlloc(ptDigitalGroupIn, ucDownIndexIn, ucSubIndex, 
                            PDO_SECOND_DOWN_DICTIONARY_INDEX, &puiCurFirstValue);
    }
    if (ptAnalogGroupIn != NULL)
    {
        ucAnalogCount = PDOFirstAnalogValueAlloc(ptAnalogGroupIn, ucDownIndexIn, ucSubIndex, 
                        PDO_SECOND_DOWN_DICTIONARY_INDEX+1, &puiCurFirstValue);
        ucSubIndex = ucSubIndex + ucAnalogCount;
    }

    if ((ucAnalogCount + ucDigitalCount) > 0)
    {
        /* 补齐*/
        if (ucDigitalCount%ET1100_DRIVER_WORD_SIZE != 0)
        {
            usSubIndex0 = ucAnalogCount + ucDigitalCount + 1;
            *puiCurFirstValue = ET1100_DRIVER_WORD_SIZE - ucDigitalCount%ET1100_DRIVER_WORD_SIZE;
            puiCurFirstValue = puiCurFirstValue + 1;
        }
        else
        {
            usSubIndex0 = ucAnalogCount + ucDigitalCount;
        }
        
        ptPDOFirstValue->usSubIndex0 = usSubIndex0;
        *ppValueOut = (void MBXMEM *)ptPDOFirstValue;
        pucDictionaryCurPtr = (uint8_t *)puiCurFirstValue;
    }

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);

    return E_ETHERCAT_ERROR_NONE;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/    
static void SetObjectElement(TOBJECT    OBJMEM *pObjectOut, uint16_t IndexIn, uint16_t DataTypeIn, uint16_t ObjFlagsIn)
{
    
    ET1100_DRIVER_NOT_RETURN_NULL_CHECK(pObjectOut);

    memset(pObjectOut, 0, sizeof(TOBJECT OBJMEM));    
    pObjectOut->Index = IndexIn;
    pObjectOut->ObjDesc.DataType = DataTypeIn;
    pObjectOut->ObjDesc.ObjFlags = ObjFlagsIn;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static uint8_t GetAnalogSubIndexCount(uint8_t ucAnalogCountIn, AnalogInfo_t *ptAnalogInfoIn)
{
    uint8_t i = 0;
    uint8_t ucSubIndexCount = 0;
    AnalogInfo_t *ptAnalogInfo = NULL;


    ET1100_DRIVER_0_RETURN_NULL_CHECK(ptAnalogInfoIn);
    
    ucSubIndexCount = 0;
    ptAnalogInfo = ptAnalogInfoIn;
    for (i=0; i<ucAnalogCountIn; i++, ptAnalogInfo++)
    {
        if (ptAnalogInfoIn->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            ucSubIndexCount++;
        }
    }

    return ucSubIndexCount;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static uint8_t GetDigitalSubIndexCount(uint8_t ucDigitalCountIn, DigitalInfo_t *ptDigitalInfoIn)
{
    uint8_t i = 0;
    uint8_t ucSubIndexCount = 0;
    DigitalInfo_t *ptDigitalInfo = NULL;


    ET1100_DRIVER_0_RETURN_NULL_CHECK(ptDigitalInfoIn);
    
    ucSubIndexCount = 0;
    ptDigitalInfo = ptDigitalInfoIn;
    for (i=0; i<ucDigitalCountIn; i++, ptDigitalInfo++)
    {
        if (ptDigitalInfo->EtherCATDictionaryAddrSubindex != DICTIONARY_SUBINDEX_INVALID)
        {
            ucSubIndexCount++;
        }
    }

    return ucSubIndexCount;
}

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e SDODictionaryArrayAlloc(GateWayControl_t *ptGateWayControlIn, SlaveStationControl_t *ptSlaveStationControlIn, 
                                            SlaveConfigControl_t *ptSlaveConfigControlIn, uint8_t ucSlaveCountIn)
{
    TOBJECT    OBJMEM *pSDOObject = NULL;
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t ucAnalogCount = 0;
    AnalogInfo_t *ptAnalogInfo = NULL;
    SlaveStationControl_t *ptSlaveStationControl = NULL;
    SlaveConfigControl_t *ptSlaveConfigControl = NULL;
    uint8_t ucSubIndexCount = 0;
    uint16_t usSDOConfigIndexStart = 0;
    uint8_t ucSlaveConfigTypeFlag = 0;
    
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptGateWayControlIn);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptSlaveStationControlIn);
    
    gpSDOObjectDictionary = (TOBJECT    OBJMEM *)pucDictionaryCurPtr;
    pSDOObject = gpSDOObjectDictionary;

    /* 适配器自身诊断信息*/
    ucAnalogCount = ptGateWayControlIn->tDiagnosisAnalog.ucDataCount;
    ptAnalogInfo = ptGateWayControlIn->tDiagnosisAnalog.ptAnalogInfo;
    ucSubIndexCount = GetAnalogSubIndexCount(ucAnalogCount, ptAnalogInfo);
    if (ucSubIndexCount > 0)
    {
        SetObjectElement(pSDOObject, SDO_ADAPTER_DICTIONARY_INDEX, DEFTYPE_UNSIGNED16, ucSubIndexCount | (OBJCODE_REC << 8));
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
        ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif
    }

    /* 从站诊断信息*/
    ptSlaveStationControl = ptSlaveStationControlIn;
    for (i=0; i<ucSlaveCountIn; i++, ptSlaveStationControl++)
    {
        ucAnalogCount = ptSlaveStationControl->tDiagnosisAnalog.ucDataCount;
        ptAnalogInfo = ptSlaveStationControl->tDiagnosisAnalog.ptAnalogInfo;
        ucSubIndexCount = GetAnalogSubIndexCount(ucAnalogCount, ptAnalogInfo);        
        if (ucSubIndexCount > 0)
        {        
            pSDOObject = pSDOObject + 1;
            SetObjectElement(pSDOObject, (SDO_ADAPTER_DICTIONARY_INDEX+i+1), DEFTYPE_UNSIGNED16, ucSubIndexCount | (OBJCODE_REC << 8));
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
            ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif
        }
    }
    
//    usSDOConfigIndexStart = SDO_ADAPTER_DICTIONARY_INDEX + ucSlaveCountIn + 1;
    usSDOConfigIndexStart = 0x2000;
    /*从站配置信息*/
    ptSlaveConfigControl = ptSlaveConfigControlIn;
    for (i=0; i<ucSlaveCountIn; i++, ptSlaveConfigControl++)
    {
        ucSubIndexCount = ptSlaveConfigControl->tConfigData.ucConfigCount;
        if (ucSubIndexCount > 0)
        {        
            pSDOObject = pSDOObject + 1;
//            SetObjectElement(pSDOObject, usSDOConfigIndexStart++, DEFTYPE_UNSIGNED32, ucSubIndexCount | (OBJCODE_ARR << 8));
            SetObjectElement(pSDOObject, usSDOConfigIndexStart, DEFTYPE_UNSIGNED8, ucSubIndexCount | (OBJCODE_REC << 8));           
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
            ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif
        }
        usSDOConfigIndexStart+=16;
    }

    /*8xx0的对象字典*/
    usSDOConfigIndexStart = SDO_CONFIGURATION_DICTIONARY_INDEX;
    for (i=0; i<MAX_SLAVE_STATION_COUNT; i++)
    {
        pSDOObject = pSDOObject + 1;
        SetObjectElement(pSDOObject, usSDOConfigIndexStart + i*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM, DEFTYPE_RECORD, 1 | (OBJCODE_REC << 8));
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
        ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif
    }
    
     /*f030的对象字典*/
    pSDOObject = pSDOObject + 1;
    SetObjectElement(pSDOObject, 0xF030, DEFTYPE_UNSIGNED32, 32 | (OBJCODE_ARR << 8));
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
    ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif       
   
    /*f050的对象字典*/
    pSDOObject = pSDOObject + 1;
    SetObjectElement(pSDOObject, SDO_DETECTED_MODULE_LIST_INDEX, DEFTYPE_RECORD, 32 | (OBJCODE_REC << 8));
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
    ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif

        /*f080的对象字典*/
    pSDOObject = pSDOObject + 1;
    SetObjectElement(pSDOObject, 0xF080, DEFTYPE_RECORD, 32 | (OBJCODE_REC << 8));
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
    ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif        


    /*给出现在所有从站中带有配置信息的从站类型，和对应的起始站号*/
    ptSlaveConfigControl = ptSlaveConfigControlIn;
    for (i=0; i<ucSlaveCountIn; i++, ptSlaveConfigControl++)
    {
        ucSlaveConfigTypeFlag = 0;
        ucSubIndexCount = ptSlaveConfigControl->tConfigData.ucConfigCount;
        if (ucSubIndexCount > 0)
        {
            for(j=0; j<ucSlaveConfigTypeNum; j++)
            {
                if (gtaSlaveConfigType[j].usSlaveModuleIdent == *(uint32_t *)(guaSlaveModuleList.uiSlaveModuleIdent + i))
                {
                    ucSlaveConfigTypeFlag = 1;
                }
            }

            if (0 == ucSlaveConfigTypeFlag)
            {

                /*初始化结构体*/
                gtaSlaveConfigType[i].ucConfigUpdataFlag = SPECIAL_SDO_NO_UPDATA;
                gtaSlaveConfigType[ucSlaveConfigTypeNum].usSlaveModuleIdent = *(uint32_t *)(guaSlaveModuleList.uiSlaveModuleIdent + i);
                gtaSlaveConfigType[ucSlaveConfigTypeNum].ucSlaveStationNum = i;
                gtaSlaveConfigType[ucSlaveConfigTypeNum].ucSlaveConfigCount = ucSubIndexCount + DICTIONARY_SPECIAL_STATION_AND_IDENT_COUNT;
                ucSlaveConfigTypeNum++;
            }
        }
    }

    /*为每一种带有配置信息的从站类型建立对象字典*/
    ptSlaveConfigControl = ptSlaveConfigControlIn;
    for (i=0; i<ucSlaveConfigTypeNum; i++)
    {
        ptSlaveConfigControl = ptSlaveConfigControlIn + gtaSlaveConfigType[i].ucSlaveStationNum;

        ucSubIndexCount = ptSlaveConfigControl->tConfigData.ucConfigCount;
        if (ucSubIndexCount > 0)
        {        
            pSDOObject = pSDOObject + 1;
            SetObjectElement(pSDOObject, (SDO_SPECIAL_CONFIG_START_INDEX+gtaSlaveConfigType[i].usSlaveModuleIdent), DEFTYPE_UNSIGNED32, (ucSubIndexCount+DICTIONARY_SPECIAL_STATION_AND_IDENT_COUNT) | (OBJCODE_ARR << 8));
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
            ucaSDOSubIndexCount[ucSDOCurSubIndex++] = ucSubIndexCount+1;
#endif
        }
    }
    
    /* 最后一个元素*/
    pSDOObject = pSDOObject + 1;
    memset(pSDOObject, 0, sizeof(TOBJECT    OBJMEM));
    pSDOObject->Index = SDO_FINAL_DICTIONARY_INDEX;

#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
    ucaSDOSubIndexCount[ucSDOCurSubIndex++] = 0;
    ucDictionarySDOCount = pSDOObject - gpSDOObjectDictionary + 1;
#endif

    /* 更新缓冲区当前指针*/
    pucDictionaryCurPtr = (uint8_t *)(pSDOObject + 1);

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);

    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/19                             we014 
******************************************************************/
static ET1100DriverError_e PDODictionaryArrayAlloc(GateWayControl_t *ptGateWayControlIn, SlaveStationControl_t *ptSlaveStationControlIn, 
                                            uint8_t ucSlaveCountIn, DictionaryPDOInfo_t *ptDictionaryPDOInfoOut)
{
    TOBJECT    OBJMEM *pPDOObject = NULL;
    uint8_t i = 0;
    uint8_t ucAnalogCount = 0;
    AnalogInfo_t *ptAnalogInfo = NULL;
    uint8_t ucDigitalCount = 0;
    DigitalInfo_t *ptDigitalInfo = NULL;
    SlaveStationControl_t *ptSlaveStationControl = NULL;
    uint8_t ucUpDigitalCount = 0;
    uint8_t ucUpAnalogCount = 0;
    uint8_t ucDownDigitalCount = 0;
    uint8_t ucDownAnalogCount = 0;
    uint8_t ucWarnCount = 0;
    uint8_t ucUpSubIndexCount = 0;
    uint8_t ucDownSubIndexCount = 0;

    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptGateWayControlIn);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptSlaveStationControlIn);
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptDictionaryPDOInfoOut);
    
    gpPDOObjectDictionary = (TOBJECT    OBJMEM *)pucDictionaryCurPtr;
    pPDOObject = gpPDOObjectDictionary;

    /* 第一个元素: RXPDO */
    SetObjectElement(pPDOObject, PDO_DEFAULT_UP_DICTIONARY_INDEX, DEFTYPE_UNSIGNED16, 0);

    /* 第二个元素: TXPDO */
    pPDOObject = pPDOObject + 1;
    SetObjectElement(pPDOObject, PDO_DEFAULT_DOWN_DICTIONARY_INDEX, DEFTYPE_UNSIGNED16, 0);

    /* Slave */
    ptSlaveStationControl = ptSlaveStationControlIn;
    for (i=0; i<ucSlaveCountIn; i++, ptSlaveStationControl++)
    {
        /* 上行数据处理*/
        ucDigitalCount =  ptSlaveStationControl->tUpBusinessDigital.ucDataCount;
        ptDigitalInfo = ptSlaveStationControl->tUpBusinessDigital.ptDigitalInfo;
        ucUpDigitalCount = GetDigitalSubIndexCount(ucDigitalCount, ptDigitalInfo);

        ucAnalogCount =  ptSlaveStationControl->tUpBusinessAnalog.ucDataCount;
        ptAnalogInfo = ptSlaveStationControl->tUpBusinessAnalog.ptAnalogInfo;
        ucUpAnalogCount = GetAnalogSubIndexCount(ucAnalogCount, ptAnalogInfo);

        ucDigitalCount =  ptSlaveStationControl->tWarnDigital.ucDataCount;
        ptDigitalInfo = ptSlaveStationControl->tWarnDigital.ptDigitalInfo;
        ucWarnCount = GetDigitalSubIndexCount(ucDigitalCount, ptDigitalInfo);

        ucUpSubIndexCount = ucUpDigitalCount + ucUpAnalogCount + ucWarnCount;
        if (ucUpSubIndexCount > 0)
        {         
            /*总索引个数*/
            pPDOObject = pPDOObject + 1;
            SetObjectElement(pPDOObject, PDO_FIRST_UP_DICTIONARY_INDEX+i, DEFTYPE_PDOMAPPING, ucUpSubIndexCount | (OBJCODE_ARR << 8));

            /*上行数字通道数据索引*/
            if (ucUpDigitalCount > 0)
            {
                pPDOObject = pPDOObject + 1;
                SetObjectElement(pPDOObject, PDO_SECOND_UP_DICTIONARY_INDEX+i*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM, DEFTYPE_RECORD, ucUpDigitalCount | (OBJCODE_ARR << 8));
            }
            
            /*上行模拟通道数据索引*/
            if (ucUpAnalogCount > 0)
            {
                pPDOObject = pPDOObject + 1;
                SetObjectElement(pPDOObject, PDO_SECOND_UP_DICTIONARY_INDEX+i*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM+1, DEFTYPE_RECORD, ucUpAnalogCount | (OBJCODE_ARR << 8));
            }

            /*告警数据索引*/
            if (ucWarnCount > 0)
            {
                pPDOObject = pPDOObject + 1;
                SetObjectElement(pPDOObject, PDO_SECOND_UP_DICTIONARY_INDEX+i*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM+2, DEFTYPE_RECORD, ucWarnCount | (OBJCODE_ARR << 8));
            }

            (ptDictionaryPDOInfoOut->ucUpIndexCount)++;
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
            ucaPDOSubIndexCount[ucPDOCurSubIndex++] = ucUpSubIndexCount + 1;
            ucaPDOSubIndexCount[ucPDOCurSubIndex++] = ucUpSubIndexCount + 1;
#endif
        }

        /* 下行数据处理*/        
        ucDigitalCount =  ptSlaveStationControl->tDownBusinessDigital.ucDataCount;
        ptDigitalInfo = ptSlaveStationControl->tDownBusinessDigital.ptDigitalInfo;
        ucDownDigitalCount = GetDigitalSubIndexCount(ucDigitalCount, ptDigitalInfo);

        ucAnalogCount =  ptSlaveStationControl->tDownBusinessAnalog.ucDataCount;
        ptAnalogInfo = ptSlaveStationControl->tDownBusinessAnalog.ptAnalogInfo;
        ucDownAnalogCount = GetAnalogSubIndexCount(ucAnalogCount, ptAnalogInfo);

        ucDownSubIndexCount = ucDownDigitalCount + ucDownAnalogCount;
        if (ucDownSubIndexCount > 0)
        {            
            /*总索引个数*/
            pPDOObject = pPDOObject + 1;
            SetObjectElement(pPDOObject, PDO_FIRST_DOWN_DICTIONARY_INDEX+i, DEFTYPE_PDOMAPPING, ucDownSubIndexCount | (OBJCODE_ARR << 8));

            /*下行数字量*/
            if (ucDownDigitalCount > 0)
            {
                /*通道索引*/
                pPDOObject = pPDOObject + 1;
                SetObjectElement(pPDOObject, PDO_SECOND_DOWN_DICTIONARY_INDEX+i*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM, DEFTYPE_RECORD, ucDownDigitalCount | (OBJCODE_ARR << 8));
            }

            /*下行模拟量*/
            if (ucDownAnalogCount > 0)
            {
                /*通道索引*/
                pPDOObject = pPDOObject + 1;
                SetObjectElement(pPDOObject, PDO_SECOND_DOWN_DICTIONARY_INDEX+i*PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM+1, DEFTYPE_RECORD, ucDownAnalogCount | (OBJCODE_ARR << 8));
            }
            (ptDictionaryPDOInfoOut->ucDownIndexCount)++;
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
            ucaPDOSubIndexCount[ucPDOCurSubIndex++] = ucDownSubIndexCount + 1;
            ucaPDOSubIndexCount[ucPDOCurSubIndex++] = ucDownSubIndexCount + 1;
#endif
        }


    }

    
    /* 最后一个元素*/
    pPDOObject = pPDOObject + 1;
    memset(pPDOObject, 0, sizeof(TOBJECT    OBJMEM));
    pPDOObject->Index = PDO_FINAL_DICTIONARY_INDEX;
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
    ucaPDOSubIndexCount[ucPDOCurSubIndex++] = 0;
    ucDictionaryPDOCount = pPDOObject - gpPDOObjectDictionary + 1;
#endif

    /* 更新缓冲区当前指针*/
    pucDictionaryCurPtr = (uint8_t *)(pPDOObject + 1);
    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);

    return E_ETHERCAT_ERROR_NONE;
}


/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/08/03                               we016 
******************************************************************/
static ET1100DriverError_e PDODictionaryEntryAlloc(DictionaryPDOInfo_t *ptDictionaryPDOInfoIn, uint8_t ucSlaveCountIn, uint8_t ucEntryUpIndexIn, 
         uint8_t ucEntryDownIndexIn, SlaveStationControl_t *ptSlaveStationControlIn)
{
    TSDOINFOENTRYDESC *ptSubIndexArray = NULL;
    PDOEntrySubIndex_t *ptPDOEntryValue = NULL;
    uint16_t *pusEntrySubIndex = NULL;
    uint8_t ucUpIndexCount = 0;
    uint8_t ucDownIndexCount = 0;
    uint8_t i = 0;

    uint8_t ucAnalogCount = 0;
    AnalogInfo_t *ptAnalogInfo = NULL;
    uint8_t ucDigitalCount = 0;
    DigitalInfo_t *ptDigitalInfo = NULL;
    SlaveStationControl_t *ptSlaveStationControl = NULL;
    uint8_t ucUpDigitalCount = 0;
    uint8_t ucUpAnalogCount = 0;
    uint8_t ucDownDigitalCount = 0;
    uint8_t ucDownAnalogCount = 0;
    uint8_t ucWarnCount = 0;
    uint8_t ucUpSubIndexCount = 0;
    uint8_t ucDownSubIndexCount = 0;


    /* 入参检查*/
    ET1100_DRIVER_ERROR_RETURN_NULL_CHECK(ptDictionaryPDOInfoIn);

    /* 获取上下行索引个数*/
    ucUpIndexCount = ptDictionaryPDOInfoIn->ucUpIndexCount;
    ucDownIndexCount = ptDictionaryPDOInfoIn->ucDownIndexCount;

#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
    ucaPDOSubIndexCount[ucEntryUpIndexIn] = (ucUpIndexCount + 1);
    ucaPDOSubIndexCount[ucEntryDownIndexIn] = (ucDownIndexCount + 1);
#endif    

    /* 入口数组中的访问描述赋值*/
    gpPDOObjectDictionary[ucEntryUpIndexIn].ObjDesc.ObjFlags =  (ucUpIndexCount | (OBJCODE_ARR << 8));
    gpPDOObjectDictionary[ucEntryDownIndexIn].ObjDesc.ObjFlags =  (ucDownIndexCount | (OBJCODE_ARR << 8));

    /* 上行数据处理*/
    if (ucUpIndexCount > 0)
    {
        /* 上行数据SUBINDEX赋值*/
        gpPDOObjectDictionary[ucEntryUpIndexIn].pEntryDesc = (OBJCONST TSDOINFOENTRYDESC OBJMEM *)pucDictionaryCurPtr;
        ptSubIndexArray = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;        
        ptSubIndexArray->DataType = DEFTYPE_UNSIGNED8;
        ptSubIndexArray->BitLength = ET1100_DRIVER_BYTE_SIZE;
        ptSubIndexArray->ObjAccess = ACCESS_READ;
        ptSubIndexArray = ptSubIndexArray + 1;
        for (i=0; i<ucUpIndexCount; i++)
        {
            ptSubIndexArray->DataType = DEFTYPE_UNSIGNED16;
            ptSubIndexArray->BitLength = ET1100_DRIVER_WORD_SIZE;
            ptSubIndexArray->ObjAccess = ACCESS_READ;        
            ptSubIndexArray = ptSubIndexArray + 1;
        }        
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArray;

        gpPDOObjectDictionary[ucEntryUpIndexIn].pName = "PDO UP Mapping";

        /* 上行数据VALUE赋值*/
        gpPDOObjectDictionary[ucEntryUpIndexIn].pVarPtr = (void MBXMEM *)pucDictionaryCurPtr;
        ptPDOEntryValue =  (PDOEntrySubIndex_t *)pucDictionaryCurPtr;
        ptPDOEntryValue->usSubIndex0 = ucUpIndexCount;
        pusEntrySubIndex = (uint16_t *)(ptPDOEntryValue->ausEntrySubIndex);

        ptSlaveStationControl = ptSlaveStationControlIn;
        for (i=0; i<ucSlaveCountIn; i++, ptSlaveStationControl++)
        {
            /* 上行数据处理*/
            ucDigitalCount =  ptSlaveStationControl->tUpBusinessDigital.ucDataCount;
            ptDigitalInfo = ptSlaveStationControl->tUpBusinessDigital.ptDigitalInfo;
            ucUpDigitalCount = GetDigitalSubIndexCount(ucDigitalCount, ptDigitalInfo);
        
            ucAnalogCount =  ptSlaveStationControl->tUpBusinessAnalog.ucDataCount;
            ptAnalogInfo = ptSlaveStationControl->tUpBusinessAnalog.ptAnalogInfo;
            ucUpAnalogCount = GetAnalogSubIndexCount(ucAnalogCount, ptAnalogInfo);
        
            ucDigitalCount =  ptSlaveStationControl->tWarnDigital.ucDataCount;
            ptDigitalInfo = ptSlaveStationControl->tWarnDigital.ptDigitalInfo;
            ucWarnCount = GetDigitalSubIndexCount(ucDigitalCount, ptDigitalInfo);
        
            ucUpSubIndexCount = ucUpDigitalCount + ucUpAnalogCount + ucWarnCount;

            if (ucUpSubIndexCount > 0)
            {
                *pusEntrySubIndex = (PDO_FIRST_UP_DICTIONARY_INDEX + i);
                pusEntrySubIndex = pusEntrySubIndex + 1;
            }
        }
        pucDictionaryCurPtr = (uint8_t *)pusEntrySubIndex;
        
    }    
    
    /* 下行数据处理*/
    if (ucDownIndexCount > 0)
    {
        /* 下行数据SUBINDEX赋值*/
        gpPDOObjectDictionary[ucEntryDownIndexIn].pEntryDesc = (OBJCONST TSDOINFOENTRYDESC    OBJMEM *)pucDictionaryCurPtr;
        ptSubIndexArray = (TSDOINFOENTRYDESC *)pucDictionaryCurPtr;        
        ptSubIndexArray->DataType = DEFTYPE_UNSIGNED8;
        ptSubIndexArray->BitLength = ET1100_DRIVER_BYTE_SIZE;
        ptSubIndexArray->ObjAccess = ACCESS_READ;
        ptSubIndexArray = ptSubIndexArray + 1;
        for (i=0; i<ucDownIndexCount; i++)
        {
            ptSubIndexArray->DataType = DEFTYPE_UNSIGNED16;
            ptSubIndexArray->BitLength = ET1100_DRIVER_WORD_SIZE;
            ptSubIndexArray->ObjAccess = ACCESS_READ;        
            ptSubIndexArray = ptSubIndexArray + 1;
        }        
        pucDictionaryCurPtr = (uint8_t *)ptSubIndexArray;

        gpPDOObjectDictionary[ucEntryUpIndexIn].pName = "PDO DOWN Mapping";

        /* 下行数据VALUE赋值*/
        gpPDOObjectDictionary[ucEntryDownIndexIn].pVarPtr = (void MBXMEM *)pucDictionaryCurPtr;
        ptPDOEntryValue =  (PDOEntrySubIndex_t *)pucDictionaryCurPtr;
        ptPDOEntryValue->usSubIndex0 = ucDownIndexCount;
        pusEntrySubIndex = (uint16_t *)(ptPDOEntryValue->ausEntrySubIndex);

        ptSlaveStationControl = ptSlaveStationControlIn;
        for (i=0; i<ucSlaveCountIn; i++, ptSlaveStationControl++)
        {
            /* 下行数据处理*/        
            ucDigitalCount =  ptSlaveStationControl->tDownBusinessDigital.ucDataCount;
            ptDigitalInfo = ptSlaveStationControl->tDownBusinessDigital.ptDigitalInfo;
            ucDownDigitalCount = GetDigitalSubIndexCount(ucDigitalCount, ptDigitalInfo);

            ucAnalogCount =  ptSlaveStationControl->tDownBusinessAnalog.ucDataCount;
            ptAnalogInfo = ptSlaveStationControl->tDownBusinessAnalog.ptAnalogInfo;
            ucDownAnalogCount = GetAnalogSubIndexCount(ucAnalogCount, ptAnalogInfo);

            ucDownSubIndexCount = ucDownDigitalCount + ucDownAnalogCount;

            if (ucDownSubIndexCount > 0)
            {
                *pusEntrySubIndex = (PDO_FIRST_DOWN_DICTIONARY_INDEX + i);
                pusEntrySubIndex = pusEntrySubIndex + 1;
            }
        }
        pucDictionaryCurPtr = (uint8_t *)pusEntrySubIndex;
        
    }    

    ET1100_DRIVER_REMAIN_BUFFER_CHECK(pucDictionaryCurPtr, gucaDictionaryBuffer);
    
    return E_ETHERCAT_ERROR_NONE;
}
    

/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
#ifdef ET1100_DRIVER_DICTIONARY_DEBUG
/* 调试使用，输出对象字典内容*/
static void OutPutDictionary(TOBJECT    OBJMEM *pDictionaryObjectArrayIn, uint8_t ucDictionaryArrayCountIn, uint8_t ucaSubIndexArrayIn[])
{
    uint8_t i = 0;
    uint8_t j = 0;
    TOBJECT    OBJMEM *pDictionaryObject = NULL;
    OBJCONST TSDOINFOENTRYDESC OBJMEM     *ptSubIndexArr = NULL;
    

    ET1100_DRIVER_NOT_RETURN_NULL_CHECK(pDictionaryObjectArrayIn);

    /* 输出对象字典内容*/    
    for (i=0; i<ucDictionaryArrayCountIn; i++)
    {
        pDictionaryObject = &(pDictionaryObjectArrayIn[i]);

        printf("\npPrev=0x%0X, pNext=0x%0X, Index=0x%0X, ObjDesc.DataType=0x%0X, "
            "ObjDesc.ObjFlags=0x%0X, pEntryDesc=0x%0X, pName=0x%0X, pVarPtr=0x%0X, Read=0x%0X, Write=0x%0X, NonVolatileOffset=0x%0X\n",
            pDictionaryObject->pPrev, pDictionaryObject->pNext, pDictionaryObject->Index, pDictionaryObject->ObjDesc.DataType, 
            pDictionaryObject->ObjDesc.ObjFlags, pDictionaryObject->pEntryDesc, pDictionaryObject->pName, pDictionaryObject->pVarPtr, pDictionaryObject->Read,
            pDictionaryObject->Write, pDictionaryObject->NonVolatileOffset);

        /* 输出子索引数组*/
        printf("===SubIndexArray Content===\n");
        ptSubIndexArr = pDictionaryObject->pEntryDesc;
        for (j=0; j<ucaSubIndexArrayIn[i]; j++, ptSubIndexArr++)
        {
            printf("DataType=0x%0X, BitLength=0x%0X, ObjAccess=0x%0X\n", ptSubIndexArr->DataType, ptSubIndexArr->BitLength, ptSubIndexArr->ObjAccess);
        }

        /* 输出名称*/
        printf("===Name:");
        if (pDictionaryObject->pName != NULL)
        {
            printf("%s", pDictionaryObject->pName);
        }
        printf("\n");

        /* 输出SubIndex 个数*/
        printf("===SubIndex Count In Value:");
        if (ucaSubIndexArrayIn[i] > 0)
        {
            printf("%d", *((uint16_t *)(pDictionaryObject->pVarPtr)));
        }
        printf("\n");

    }
    
}
#endif
#if 0
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e CheckConfigurationModuleName(void)
{
    uint8_t i = 0;
    
    /*获取PLC下发的产品型号*/
    for (i=0; i<MAX_SLAVE_STATION_COUNT; i++)
    {
        if (0 != memcmp((char const *)gtaSlaveModuleName[i].ucModuletypeName, (char const *)(ucSlaveModelScan + i*MODULE_NAME_LENGTH), MODULE_NAME_LENGTH))
        {
            return E_ETHERCAT_ERROR_CONFIGURATION;
        }
    }

    return E_ETHERCAT_ERROR_NONE;
}
#endif
/******************************************************************
*函数名称:
*功能描述:
*输入参数:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2013/07/17                               we014 
******************************************************************/
ET1100DriverError_e CheckConfigurationModuleIdent(void)
{
    uint8_t i = 0;
    uint16_t usSlaveModuleIdent = 0;
    /*获取PLC下发的产品型号*/
    for (i=0; i<MAX_SLAVE_STATION_COUNT; i++)
    {
        usSlaveModuleIdent = (*(uint16_t *)gtaSlaveModuleName[i].ucModuletypeName);
        if (usSlaveModuleIdent != *(uint32_t *)(guaSlaveModuleList.uiSlaveModuleIdent + i))
        {
            return E_ETHERCAT_ERROR_CONFIGURATION;
        }
    }

    return E_ETHERCAT_ERROR_NONE;
}
/******************************************************************
*函数名称:SpecialSDOConfigUpdata
*功能描述:
*输出参数:
*返回值:
*其它说明:
*修改日期    版本号   修改人    修改内容
*---------------------------------------------------
*2015/1/29                             we014
******************************************************************/
void SpecialSDOConfigUpdata(void)
{
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t k = 0;
    uint32_t uiSlaveModuleIdent = 0;
    uint8_t ucSlaveConfigCount = 0;
    uint8_t *pucSlaveConfigAddr = NULL;
    uint8_t *pucRealSlaveConfigAddr = NULL;
    ConfigGroup_t *ptConfigData = NULL;
    ConfigInfo_t *ptConfigInfo =NULL;

    if (E_EtherCAT_SDO_CFG_STATUS_DOWN_DATA_ARRIVED == tSDOCfgStatus.eSpecialSDODownDataStatus)
    {
        if (TRUE!= bEcatOutputUpdateRunning)
        {
            return;
        }
        tSDOCfgStatus.eSpecialSDODownDataStatus = E_EtherCAT_SDO_CFG_STATUS_UP_DATA_HAS_READ;

        for (i=0; i<ucSlaveConfigTypeNum; i++)
        {
            gtaSlaveConfigType[i].ucConfigUpdataFlag = SPECIAL_SDO_NO_UPDATA;
            ucSlaveConfigCount = gtaSlaveConfigType[i].ucSlaveConfigCount;
            ucSlaveConfigCount = ucSlaveConfigCount - DICTIONARY_SPECIAL_STATION_AND_IDENT_COUNT;
            pucSlaveConfigAddr = gtaSlaveConfigType[i].pucConfigDataStartAddr;
            uiSlaveModuleIdent = *(uint32_t *)(pucSlaveConfigAddr + DICTIONARY_SPECIAL_SDO_CONFIG_SIZE);

            for (j=0; j<ucSlaveStationCount; j++)
            {
                /*对比需要配置的站号类型是否一致*/
                if (uiSlaveModuleIdent == *(uint32_t *)(guaSlaveModuleList.uiSlaveModuleIdent + j))
                {
                    /*类型一致，拷贝主站发送的配置信息到相应从站缓存区*/
                    ptConfigData = &(gtaSlaveConfigControl[j].tConfigData);
                    ptConfigInfo = ptConfigData->ptConfigInfo;
                    pucRealSlaveConfigAddr = ptConfigInfo->pucConfigDataStartAddr;
                    for(k=0; k<ucSlaveConfigCount; k++)
                    {
                        if (((gtaSlaveConfigType[i].uiMoudleIndexUpdataFlag) >> (k+2))&0x01)
                        {
                            memcpy(pucRealSlaveConfigAddr+k*DICTIONARY_SPECIAL_SDO_CONFIG_SIZE, pucSlaveConfigAddr+DICTIONARY_SPECIAL_STATION_AND_IDENT_SIZE+k*DICTIONARY_SPECIAL_SDO_CONFIG_SIZE, DICTIONARY_SPECIAL_SDO_CONFIG_SIZE);
                        }
                    }
                    gtaSlaveConfigType[i].uiMoudleIndexUpdataFlag = 0;
                }
            }
         }
    }
    return;
}

