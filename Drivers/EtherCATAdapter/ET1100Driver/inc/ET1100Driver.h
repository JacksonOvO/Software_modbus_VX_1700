/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称: ET1100Driver.h
*文件标识:
*内容摘要:STF2串口驱动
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

#ifndef _ETHERCAT_DRIVER_H
#define  _ETHERCAT_DRIVER_H

/******************************************************************
*                             头文件                              *
******************************************************************/
#include "stm32f2xx_gpio.h"
#include "stdio.h"
#include "os.h"
#include "ComTypes.h"
#include "ecat_def.h"
#include "Scan.h"
/*新增FSMC文件包含*/
#include "FSMC.h"

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/     
#define SDO_MIN_LENGTH     (0)
#define SDO_UP_MAX_LENGTH     (511 + 1)
#define SDO_DOWN_MAX_LENGTH   (512)

#define ET1100_DRIVER_BIT_SIZE (0x01)
#define ET1100_DRIVER_BYTE_SIZE (0x08)
#define ET1100_DRIVER_WORD_SIZE (0x10)
#define ET1100_DRIVER_DOUBLE_WORD_SIZE (0x20)
#define DICTIONARY_BUFF_SIZE     (50*1024)
#define DICTIONARY_NAME_ARR_SIZE  (32)
#define DICTIONARY_SUBINDEX_INVALID  (0xFF) 

#define SDO_ARRAY_DEFAULT_UP_INDEX   (0)
#define SDO_ARRAY_DEFAULT_DOWN_INDEX   (1)

#define SDO_ADAPTER_DICTIONARY_INDEX   (0x1020)
#define SDO_FINAL_DICTIONARY_INDEX   (0xFFFF)

#define SDO_CONFIGURATION_DICTIONARY_INDEX  (0x8000)
#define SDO_DETECTED_MODULE_LIST_INDEX  (0xF050)

#define SDO_SPECIAL_CONFIG_START_INDEX  (0x5000)

#define PDO_ARRAY_ENTRY_UP_INDEX   (0)
#define PDO_ARRAY_ENTRY_DOWN_INDEX   (1)

#define PDO_DEFAULT_UP_DICTIONARY_INDEX  (0x1C13)
#define PDO_DEFAULT_DOWN_DICTIONARY_INDEX  (0x1C12)

#define PDO_FIRST_UP_DICTIONARY_INDEX  (0x1A00)
#define PDO_SECOND_UP_DICTIONARY_INDEX (0x6000)

#define PDO_FIRST_DOWN_DICTIONARY_INDEX  (0x1600)
#define PDO_SECOND_DOWN_DICTIONARY_INDEX  (0x7000)

#define PDO_FINAL_DICTIONARY_INDEX  (0xFFFF)
#define PDO_PER_MODULE_MDP_DEVICE_INDEX_NUM   (0x10)
#define SDO_ARR_INDEX  (0)
#define PDO_ARR_INDEX  (1)

/* 周期性数据长度在FirstValue中的位置*/
#define PDO_LENGTH_IN_FIRST_VALUE (0x000000FF)

/* 周期性数据SECOND INDEX在FirstValue中的位置*/
#define PDO_SECOND_INDEX_IN_FIRST_VALUE (0xFFFF0000)

/* 周期性数据SECOND INDEX右移个数*/
#define RIGHT_SHIFT_COUNT_FOR_PDO_SECOND_INDEX (16)

/* BIT长度转换成字节长度时，补加数*/
#define BIT_2_BYTE_ADD_NUMBER (7)

/* 除8时，右移个数*/
#define RIGTH_SHIFT_COUNT_FOR_DIVISION_8 (3)

#define MODULE_NAME_LENGTH   (6)

/*IO模拟总线使用宏定义*/
#define GPIOA_CLOCK_ENABLE       RCC_AHB1Periph_GPIOA
#define GPIOB_CLOCK_ENABLE       RCC_AHB1Periph_GPIOB
#define GPIOC_CLOCK_ENABLE       RCC_AHB1Periph_GPIOC
#define GPIOD_CLOCK_ENABLE       RCC_AHB1Periph_GPIOD
#define GPIOE_CLOCK_ENABLE       RCC_AHB1Periph_GPIOE

#define DATA_BUS_GPIO                  GPIOD
#define ADDRESS_BUS_GPIO              GPIOE

#define ET1100_WR_PIN             GPIO_Pin_9
#define ET1100_WR_GPIO            GPIOC

#define ET1100_RD_PIN             GPIO_Pin_1
#define ET1100_RD_GPIO            GPIOA

#define ET1100_CS_PIN             GPIO_Pin_4
#define ET1100_CS_GPIO            GPIOC

#define ET1100_BUSY_PIN           GPIO_Pin_8
#define ET1100_BUSY_GPIO          GPIOC

#define ET1100_ROM_LOADED_PIN    GPIO_Pin_10
#define ET1100_ROM_LOADED_GPIO   GPIOB


#define DATA_PIN                  GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7
#define ADDRESS_PIN               GPIO_Pin_All

/*多字节传输类型宏定义*/
#define TWO_BYTE_TRANSMIT_TYPE  (2)    /*两字节传输类型*/
#define FOUR_BYTE_TRANSMIT_TYPE  (4)    /*四字节传输类型*/
#define EIGHT_BYTE_TRANSMIT_TYPE  (8)    /*八字节传输类型*/
#define SIXTEEN_BYTE_TRANSMIT_TYPE  (16)    /*十六字节传输类型*/

#define DICTIONARY_SPECIAL_SDO_CONFIG_SIZE  (4)
#define DICTIONARY_SPECIAL_STATION_AND_IDENT_COUNT  (1)
#define DICTIONARY_SPECIAL_STATION_AND_IDENT_SIZE (8)

#define SPECIAL_SDO_NO_UPDATA   (0)
#define SPECIAL_SDO_HAVE_UPDATA   (1)

/******************************************************************
*                           数据类型                              *
******************************************************************/
typedef enum  
{
    E_ETHERCAT_ERROR_NONE = 0,                            /* 成功 */
    E_ETHERCAT_ERROR_INIT_PARA,                     /*初始化参数错误*/
    E_ETHERCAT_ERROR_DATA_BUFF_NULL,                /*buffer为空*/
    E_ETHERCAT_ERROR_DATA_LENGTH,                     /*长度错误*/
    E_ETHERCAT_ERROR_CREAT_SEM,                      /*信号量创建失败*/
    E_ETHERCAT_ERROR_SET_UP_FlAG,
    E_ETHERCAT_ERROR_NULL_PARA, /* 函数入参为空*/
    E_ETHERCAT_ERROR_DICTIONARY_BUFFER_NOT_ENOUGH, /* 对象字典缓冲区不足*/
    E_ETHERCAT_ERROR_BIT_LENGTH, /* 对象字典中的比特位长度错误*/
    E_ETHERCAT_ERROR_DICTIONARY_NAME_TYPE, /* 对象字典名称类型错误*/
    E_ETHERCAT_ERROR_GET_DICTIONARY_OBJECT, /* 获取对象字典中的对象失败*/
    E_ETHERCAT_ERROR_CONFIGURATION, /*主站组态信息与从站扫描不一致*/
    E_ETHERCAT_ERROR_BUTT
} ET1100DriverError_e;

typedef enum
{  
    E_EtherCAT_PLC_OFF_LINE = 0,       /* PLC不在线*/
    E_EtherCAT_PLC_ON_LINE,                 /*PLC在线*/
    E_EtherCAT_PLC_SAFE,              /*PLC处于安全状态*/               
    E_EtherCAT_PLC_STATUS_BUTT
}EtherCATPLCStatus_e;

typedef enum
{  
   //E_EtherCAT_SDO_INITIAL_STATUS = 0,      
   //E_EtherCAT_SDO_UPDATA_STATUS,               
   //E_EtherCAT_SDO_KEEP_STATUS,
   E_EtherCAT_SDO_NO_READ = 1,     /*数据未读*/
   E_EtherCAT_SDO_ALREADY_READ,    /*数据已读*/
   E_EtherCAT_SDO_UP_STATUS_BUTT
}SDOUpStatus_e;

/* SDO配置信息上下行状态定义*/
typedef enum
{  
    E_EtherCAT_SDO_CFG_STATUS_NONE = 0,     
    E_EtherCAT_SDO_CFG_STATUS_DOWN_DATA_ARRIVED, /* 下行数据到达*/
    E_EtherCAT_SDO_CFG_STATUS_UP_DATA_HAS_READ,  /* 上行数据被主站读走*/
    E_EtherCAT_SDO_CFG_STATUS_BUTT
} SDOCfgStatus_e;

typedef enum
{
    E_DICTIONARY_NAME_SDO_DIAGNOSIS = 0,
    E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN,   
    E_DICTIONARY_NAME_DOWN_PDO_SERVICE_WARN,
    E_DICTIONARY_NAME_UP_PDO_SERVICE_WARN_MAPPING,   
    E_DICTIONARY_NAME_DOWN_PDO_SERVICE_WARN_MAPPING,
    E_DICTIONARY_NAME_SDO_CONFIG,
    E_DICTIONARY_NAME_SDO_CONFIGURATION,
    E_DICTIONARY_NAME_SDO_SPECIAL_CONFIG,
    E_DICTIONARY_NAME_BUIT
} DictionaryName_e;

typedef struct STRUCT_PACKED {
   uint16_t   usSubIndex0;
   uint8_t   aucSDODefault[1];
} SDODefaultValue_t;

typedef struct {
   uint16_t   usSubIndex0;
   uint16_t   usAnalog[1];
} DictionaryAnalog_t;

typedef struct {
   uint16_t   usSubIndex0;
   uint32_t   usSlaveStationNum;
   uint32_t   usSlaveModuleIdent;
   uint32_t   uiConfig[1];
} DictionarySpecialConfig_t;

typedef struct {
   uint16_t   usSubIndex0;
   uint8_t   *pucConfig;
} DictionaryConfig_t;

typedef struct STRUCT_PACKED {
   uint16_t usSubIndex0;
   uint32_t auiFirstValue[1];
} PDOFirstValue_t;

typedef struct {
   uint16_t   usSubIndex0;
   uint8_t   aucPDOSecondValue[1];
} PDOSecondValue_t;

typedef struct {
   uint16_t   usSubIndex0;
   uint16_t   ausEntrySubIndex[1];
} PDOEntrySubIndex_t;

/* SDO配置数据上下行数据状态*/
typedef struct
{
    SDOCfgStatus_e eSDODownDataStatus;/*接收数据状态标记*/
    SDOCfgStatus_e eSDOUpDataStatus;/*发送数据状态标记*/
    SDOCfgStatus_e eSpecialSDODownDataStatus;/*接收数据状态标记*/
} SDOCfgStatus_t;

typedef struct STRUCT_PACKED
{
    UINT16 usSubindex0;
    UINT8  ucModuletypeName[MODULE_NAME_LENGTH];
}STRUCT_PACKED2
ModuleName_t;
typedef struct STRUCT_PACKED 
{
 UINT16   usSubIndex0;
 UINT32   uiSlaveModuleIdent[MAX_SLAVE_STATION_COUNT];
} STRUCT_PACKED2
SDOTOBJF050;

/******************************************************************
*                           全局变量声明                          *
******************************************************************/
/* SDO配置数据上下行状态*/
extern SDOCfgStatus_t tSDOCfgStatus;

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
ET1100DriverError_e ET1100DriverInit(void);
ET1100DriverError_e EtherCATDictionaryInit(GateWayControl_t *ptGateWayControlInOut, SlaveStationControl_t *ptSlaveStationControlInOut, 
                                               SlaveConfigControl_t *ptSlaveConfigControlIn, uint8_t ucSlaveCountIn);
ET1100DriverError_e SDODictionaryDownRead(uint8_t *pucBufferOut, uint16_t usBufferLengthIn);
ET1100DriverError_e SDODictionaryUpWrite(uint8_t *pucBufferIn, uint16_t usBufferLengthIn);
ET1100DriverError_e SDODictionaryUpFlagSet(SDOUpStatus_e ucUpFlagIn);
ET1100DriverError_e EtherCATMainLoop();
ET1100DriverError_e EtherCATPLCStatusCheck(EtherCATPLCStatus_e * peEtherCATPLCStatusOut);
ET1100DriverError_e GetPDODataLength(uint8_t ucPDOEntryIndexIn, uint16_t *pusPDODataLengthOut);
void SyncPDOData(uint8_t ucEntryIndexIn, uint8_t *pucPDODataInOut, uint16_t usPDODataLengthIn);
void InitPDODataIndex(uint8_t ucEntryIndexIn);
ET1100DriverError_e CheckConfigurationModuleName(void);
ET1100DriverError_e CheckConfigurationModuleIdent(void);
void SpecialSDOConfigUpdata(void);

#endif

