/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  ConfigFiles.h
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者: 
*完成日期:  2012/10/12
*
*修改记录1:
*    修改日期:
*    版 本 号:
*    修 改 人:
*    修改内容:
******************************************************************/

#ifndef _CONFIG_FILES_H
#define _CONFIG_FILES_H

/******************************************************************
*                             头文件                              *
******************************************************************/
#include "ComTypes.h"

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
#define INFO_LENTH_SIZE                (2) /*信息长度所占字节数*/
#define ID_SIZE                         (1)  /*ID所占字节数*/
#define PLC_ADDRESS_SIZE               (1)  /*PLC地址所占字节数*/
#define DATA_LENTH_SIZE                (1)  /*数字长度所占字节数*/
#define START_BIT_SIZE                 (1)  /*开始BIT 位所占字节数*/
#define DICTIONYADDR_SUBINDEX_SIZE   (1)  /*对象字典子索引所占字节数*/
#define RESERVE_DATA_SIZE             (1) /*保留信息数据位大小*/
#define DATA_LENTH_MIN                 (0)  /*数据长度最小值*/
#define DIGI_DATA_LENTH                (1) /*数字量数据长度*/
#define ANAL_DATA_LENTH                (2) /*模拟量数据长度*/
#define RESERVE_LENTH                  (1) /*保留*/
#define SLAV_INFO_SINGLE_DATA_SIZE    (4) /*从站信息中描述单个业务数据信息所占字节数*/
#define DOWN_DATA_EXIST                (1) /*下行业务数据存在标记*/
#define UP_DATA_EXIST                  (1) /*上行业务数据存在标记*/
#define ANALOG_SIZE                (ID_SIZE + DATA_LENTH_SIZE + ANAL_DATA_LENTH )
#define DIGITAL_SIZE               (ID_SIZE + DATA_LENTH_SIZE + DIGI_DATA_LENTH )
#define INFO_SIZE                       (8) /*模拟量或数字量缓存区的长度*/
#define DATA_RESERVE                    (ANAL_DATA_LENTH + RESERVE_LENTH*2)

#define GW_INFO_LENTH_SIZE             (2) /*网关信息长度所占字节数*/

#define GW_BASE_INFO_LENTH_SIZE       (2) /*网关基本信息长度所占字节数*/
#define GW_CONFIG_INFO_LENTH_SIZE     (2) /*网关配置信息长度所占字节数*/
#define GW_WARN_INFO_LENTH_SIZE       (2) /*网关告警信息长度所占字节数*/
#define GW_DIAG_INFO_LENTH_SIZE       (2) /*网关诊断信息长度所占字节数*/
#define GW_BASEA_INFO_OFF              (2) /*网关基本信息偏移地址*/
#define GW_BASE_INFO_ID_SIZE           (1) /*网关基本信息ID  所占字节数*/
#define GW_BASE_INFO_ID_LENTH_SIZE    (1) /*网关基本信息内容长度所占字节数*/
#define GW_CONFIG_INFO_ID_SIZE           (1) /*网关配置信息ID  所占字节数*/
#define GW_CONFIG_INFO_ID_CONTENT_SIZE  (4) /*网关配置信息内容所占字节数*/
#define GW_WARN_INFO_ID_SIZE           (1) /*网关告警信息ID  所占字节数*/
#define GW_WARN_INFO_ID_LENTH_SIZE    (1) /*网关告警信息内容长度所占字节数*/
#define GW_WARN_INFO_ID_PLC_ADDRESS_SIZE  (1) /*网关告警信息PLC地址所占字节数*/
#define GW_WARN_START_BIT_SIZE         ( 1 )/*网关告警数据开始bit 位所占字节数*/
#define GW_DIAG_INFO_ID_SIZE           (1) /*网关诊断信息ID  所占字节数*/
#define GW_DIAG_INFO_ID_LENTH_SIZE    (1) /*网关诊断信息内容长度所占字节数*/
#define GW_DIAG_INFO_ID_PLC_ADDRESS_SIZE  (1) /*网关诊断信息PLC地址所占字节数*/
#define GW_DIAG_START_BIT_SIZE         ( 1 )/*网关诊断数据开始bit 位所占字节数*/
#define GW_INFO_DICYIONARY_SUBINDEX_SIZE  (1) /*网关信息对象字典子索引地址所占字节数*/
#define GW_RESERVE_DATA_SIZE             (1) /*保留信息数据位大小*/

#define BASIC_INFO_LENGTH   (11)
#define SLAVE_INFO_LENGTH_BYTE_NUM  (2)
#define MAX_SLAVE_SCAN_INFO_LENGTH   (2048)
/* 网关/从站设备描述文件临时存储数据区 */
#define MAX_DEVICE_INFO_LENGTH 2048    
#define MAX_SLAVE_MODLES_NAME  (192)
#define CONFIG_ID_LENGTH   (1)
#define SLAVE_CONFIG_INDEX_LENGTH   (2)
#define SLAVE_CONFIG_INFO_OFFSET    (8)
#define SLAVE_CONFIG_VALUE_OFFSET   (10)
#define SLAVE_FLASH_CONFIGCOUNT_OFFSET  (7)
#define SLAVE_FLASH_CONFIGCOUNT_LENGTH  (1)
#define CONFIG_ID_AND_VALUE_LENGTH  (5)
#define SLAVE_MODEL_NAME_LENGTH  (6)
#define SLAVE_INFO_LENGTH_START_BYET  (1)
#define SLAVE_TOPOLOGY_AND_INFO_LENGTH  (3)
#define SLVE_MODULE_IDENT_LENGTH  (4)
#define SLAV_TOPOLOGY_SIZE               (1) /*从站拓扑顺序所占字节数*/
#define SLAV_INFO_LENTH_SIZE             (2) /*从站信息长度所占字节数*/
#define SLAV_BASE_INFO_LENTH_SIZE       (2) /*从站基本信息长度所占字节数*/
#define SLAV_CONFIG_INFO_NUM_LENTH_SIZE     (1) /*从站配置信息个数所占字节数*/
#define SLAV_CONFIG_INFO_LENTH_SIZE     (2) /*从站配置信息长度所占字节数*/
#define DOWN_DATA_DIGI_LENTH_SIZE       (2) /*下行业务数字量数据长度所占字节数*/
#define DOWN_DATA_ANAL_LENTH_SIZE       (2) /*下行业务模拟量数据长度所占字节数*/
#define UP_DATA_DIGI_LENTH_SIZE         (2) /*上行业务数字量数据长度所占字节数*/
#define UP_DATA_ANAL_LENTH_SIZE         (2) /*上行业务模拟量数据长度所占字节数*/
#define SLAV_WARN_INFO_LENTH_SIZE       (2) /*从站告警信息长度所占字节数*/
#define SLAV_DIAG_INFO_LENTH_SIZE       (2) /*从站诊断信息长度所占字节数*/
#define SLAV_BASEA_INFO_OFF              (3) /*从站基本信息偏移地址*/
#define SLAV_BASE_INFO_ID_SIZE           (1) /*从站基本信息ID  所占字节数*/
#define SLAV_BASE_INFO_ID_LENTH_SIZE    (1) /*从站基本信息内容长度所占字节数*/

#define SLAV_BASE_INFO_MANUFACTURER_ID_LENTH_SIZE        (1) /*基本信息中厂商ID内容长度*/
#define SLAV_SLAVE_MODLE_LENTH_SIZE        (1) /*从站产品型号长度所占字节*/

#define BASE_INFO_MANUFACTURER_ID        (1) /*基本信息中厂商ID*/
#define BASE_INFO_DEVICE_ID                 (3) /* 设备ID */
#define BASE_INFO_PRODUCT_TYPE            (5) /*基本信息中产品型号*/
#define BASE_INFO_HARDWARE_VERSION_NUM1_ID   (51) /*网关硬件版本号1 ID*/
#define BASE_INFO_HARDWARE_VERSION_NUM2_ID   (52) /*网关硬件版本号2 ID*/
#define BASE_INFO_PRODUCT_BATCH1_ID          (55)/*基本信息中产品批次1 ID*/
#define BASE_INFO_PRODUCT_BATCH2_ID          (56)/*基本信息中产品批次2 ID*/
#define BASE_INFO_PRODUCT_SERIAL_NUM1_ID     (57) /*基本信息中产品序列号1 ID*/
#define BASE_INFO_PRODUCT_SERIAL_NUM2_ID     (58) /*基本信息中产品序列号2 ID*/
/******************************************************************
*                           数据类型                              *
******************************************************************/
typedef struct
{
    uint8_t  *pucGwBaseInfo;/*网关设备描述文件基本信息地址*/ 
    uint8_t  *pucGwConfigInfo;/*网关设备描述文件配置信息地址*/
    uint8_t  *pucGwWarnInfo;/*网关设备描述文件告警信息地址*/
    uint8_t  *pucGwDiagnoInfo;/*网关设备描述文件诊断信息地址*/
} GwInfo_t;

typedef struct
{
     uint8_t  *pucSlaveBaseInfo;/*从站基本信息地址*/ 
     uint8_t  *pucSlaveConfigInfo;/*从站配置信息地址*/
     uint8_t  *pucSlaveDownDigitalDataInfo;/*从站下行数据数字量信息地址*/
     uint8_t  *pucSlaveDownAnalogDataInfo;/*从站下行数据模拟量信息地址*/
     uint8_t  *pucSlaveUpDigitalDataInfo;/*从站上行数据数字量信息地址*/
     uint8_t  *pucSlaveUpAnalogDataInfo;/*从站上行数据模拟量信息地址*/
     uint8_t  *pucSlaveWarnInfo;/*从站告警信息地址*/
     uint8_t  *pucSlaveDiagnoInfo;/*从站诊断信息地址*/
} SlaveInfo_t;

/*消息类型*/
typedef enum
{
    E_GW_BASE_INFO = 0,/*网关基本消息*/
    E_GW_CONFIG_INFO,/*网关配置消息*/
    E_GW_WARN_INFO,/* 网关告警消息 */
    E_GW_DIAGNO_INFO,/* 网关诊断消息 */
    E_GW_INFO_STATE_BUTT
} GWInfoState_e; 

/*文件类型*/
typedef enum
{
   E_GW_STANDARD_FILE = 0,/*标准文件，即设备描述文件*/
   E_GW_CONFIG_FILE,/*配置文件*/
   E_FILE_STATE_BUTT
}GWFileState_e;

/*数据类型*/
typedef enum
{
   E_DOWN_DIGITAL = 0,/*下行数字量数据*/
   E_DOWN_ANALOG,/*下行模拟量数据*/
   E_UP_DIGITAL,/*上行数字量数据*/
   E_UP_ANALOG,/*上行模拟量数据*/
   E_UP_WARN_DIGITAL,/*上行告警数据(数字量)*/
   E_UP_DIAGNO_ANALOG,/*上行诊断数据(模拟量)*/
   E_DATA_STATE_BUTT
}DataState_e;

typedef struct
{
    uint8_t ucSlaveTopologyIndexIn;/*从站拓扑顺序*/
    uint8_t ucReserve[3];
    uint8_t *pucSlaveInfo; /*从站消息地址*/
    DataState_e eDataState; /*数据类型*/    
}SlaveData_t;






/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
GW_InterfaceResult_e ReadConfigFileNumber(uint8_t *pucConfigFileNumberOut,uint16_t ucBufferLengthIn);
GW_InterfaceResult_e ReadGwConfigFile(uint8_t *pucGwDeviceInfoOut, uint16_t ucGwDeviceInfoLengthIn, GwDeviceInfoType_e eReadFlagIn);
GW_InterfaceResult_e ReadSlaveStationCount(uint8_t *pucSlaveCountOut);
GW_InterfaceResult_e ReadSlaveConfigFile(uint8_t *pucSlaveConfigFileOut, uint16_t ucSlaveConfigFileLengthIn, uint8_t ucSlaveTopologyIndexIn);
GW_InterfaceResult_e WriteConfigFileNumber(uint8_t *pucConfigFileNumberIn);
GW_InterfaceResult_e WriteGwConfigFile(uint8_t *pucGwConfigFileIn, uint16_t ucGwConfigFileLengthIn);
GW_InterfaceResult_e WriteSlaveStationCount(uint8_t ucSlaveCountIn);
GW_InterfaceResult_e WriteSlaveCofigFile(uint8_t *pucSlaveConfigFileIn, uint16_t ucSlaveConfigFileLengthIn);
GW_InterfaceResult_e GetInfoLenth( uint8_t *puinfofile, uint16_t uindex, uint16_t *puinfolenth,  uint8_t **ppaddress);
GW_InterfaceResult_e GetConfigData( uint8_t *pucInfofile, uint16_t *uiConfigData );
uint16_t GetFlashWriteLength(uint16_t usConfigFileWriteLengthIn);
GW_InterfaceResult_e GetFlashWriteStartAddr(uint8_t ucaSrcBufferIn[], uint16_t usSrcBufferLengthIn, 
                                                                uint8_t **ppucFlashWriteStartAddrOut);

#endif


