/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  GwInit.h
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

#ifndef _GW_INIT_H
#define  _GW_INIT_H


/******************************************************************
*                             头文件                              *
******************************************************************/
#include <stdint.h> 
#include "ComTypes.h"
#include "ConfigFiles.h"
#include "Scan.h"

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/

/*数据锁名称大小*/
#define PROTECTION_NAME_SIZE   38


/*网关复位之前延时时间单位秒*/
#define GW_RESET_DELAYTIME    5 

/*开启ADC*/
#define  ADC_START  ( 0X01000000 )
/*清零BURST位*/
#define  ADC_CLRAR_BURST ( 0xFFEFFFF )

#define CONFIG_RANGE_LENGTH  (8)
#define SLAVE_CONFIG_LENGTH_BYTE_NUM  (2)
#define MAX_SLAVE_FLASH_INFO_LENGTH  (130)
#define CONFIG_VALUE_LENGTH  (4)
#define SLAVE_FLASH_TOPOLOGY_OFFSET  (0)
#define SLAVE_FLASH_MODEL_NAME_OFFSET  (1)
#define ONE_WERTE_FLASH_LENGTH  (4)
#define SLAVE_CONFIG_VALUE_BIT_NUM   (32)
#define SLAVE_BASIC_INFO_MODULE_NAME_ID   (0x05)
#define SLAVE_BASIC_INFO_MODULE_IDENT_ID   (0xFF)

/******************************************************************
*                           数据类型                              *
******************************************************************/
/* 配置文件信息种类定义 */
typedef enum
{
    E_CONFIG_FILE_INFO_TYPE_CONFIG_FILE_NUMBER = 0, /* 基本信息 */
    E_CONFIG_FILE_INFO_TYPE_GW_BASE, /* 网关基本信息 */
    E_CONFIG_FILE_INFO_TYPE_GW_CONFIG, /* 网关配置信息 */
    E_CONFIG_FILE_INFO_TYPE_GW_WARN, /* 网关告警信息 */
    E_CONFIG_FILE_INFO_TYPE_GW_DIAGNOSIS, /* 网关诊断信息 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_STATION_COUNT, /* 从站个数 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_BASE, /* 从站基本信息 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_CONFIG, /* 从站配置信息 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_SERVICE_DOWN_DIGITAL, /* 业务下行数字量 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_SERVICE_DOWN_ANALOG, /* 业务下行模拟量 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_SERVICE_UP_DIGITAL, /* 业务上行数字量 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_SERVICE_UP_ANALOG, /* 业务上行模拟量 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_WARN, /* 从站告警信息 */
    E_CONFIG_FILE_INFO_TYPE_SLAVE_DIAGNOSIS, /* 从站诊断信息 */
    E_CONFIG_FILE_INFO_TYPE_BUTT
} ConfigFileInfoType_e;
/*相关地址信息定义*/
typedef struct
{
    uint8_t ucMacAddr[MAX_MAC_ADDR_LENGTH]; /* MAC地址 */
    uint8_t ucIPAddr[MAX_IP_ADDR_LENGTH]; /* IP地址 */
    uint8_t ucGateWay[MAX_IP_ADDR_LENGTH]; /* 网关地址（以太网） */
    uint8_t ucSubMask[MAX_IP_ADDR_LENGTH]; /* 子网掩码 */
} GwEthernetInfo_t;

typedef  GW_InterfaceResult_e( *pConfigCB )( uint32_t uiConfigData );

/*配置信息ID */
typedef enum
{
    E_GW_CONFIG_INFO_ID_STATION_NUMBER = 1, /*  网关站号*/
    E_GW_CONFIG_INFO_ID_SLAVE_INTERACTIVE_BAUD=3, /*  网关与从站之间的波特率*/        
    E_GW_CONFIG_INFO_ID_SLAVE_LOST_TIME=4, /*  从站丢失时间*/        
    E_GW_CONFIG_INFO_ID_PLC_LOST_TIME=5, /*  PLC丢失时间*/        
    E_GW_CONFIG_INFO_ID_BUTT
} GWConfigInfoID_e;

typedef struct
{
    const GWConfigInfoID_e ucConfigID; /*需要配置ID*/
    const pConfigCB  pConfigDataCB;/*配置回调函数*/
    const GW_InterfaceResult_e eConfigResult;/*配置失败返回结果*/
} ConfigHandlers_t;

/*拓扑比对类型*/
typedef enum
{
    E_SLAVE_Topology_SAME = 1,
    E_SLAVE_Topology_NO_SAME,
    E_SLAVE_Topology_BUTT
} SlaveTopology_e;

/* 从站设备描述文件基本信息ID定义*/
typedef enum
{
    E_DEVICE_BASE_INFO_ID_VENDOR = 1, /* 厂商ID*/
    E_DEVICE_BASE_INFO_ID_PRODUCT = 5, /* 产品型号*/
    E_DEVICE_BASE_INFO_ID_CHANNEL_COUNT = 101, /* 通道个数*/
    E_DEVICE_BASE_INFO_ID_BUTT
} DeviceBaseInfoID_e;


/******************************************************************
*                           全局变量声明                          *
******************************************************************/
/* BEGIN: Added by , 2012/12/21   PN:由于Modbus 485协议栈只支持单任务，增加使用锁 */
#if (GW_SUPPORT_OS == GW_SUPPORT_UCOSIII && GW_SLAVE_STATION_COMMUNICATION_METHOD == GW_SLAVE_STATION_COMMUNICATION_MODBUS_485_RTU)
//extern OS_MUTEX mModbus485AccessMutex; /* Modbus 485 访问锁*/
#endif
/* END:   Added by , 2012/12/21 */

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
/*声明网关初始化函数*/
GW_InterfaceResult_e GwInit(GWState_e eCurGWState);
GW_InterfaceResult_e ReadFlashGwDeviceInfo(uint8_t *pucGwDeviceInfoOut, uint16_t ucGwDeviceInfoLengthIn, GwDeviceInfoType_e eReadFlagIn);
GW_InterfaceResult_e GetSlaveInfoAddress ( uint8_t *pucSlaveInfoFile, SlaveInfo_t *pSlaveInfo );
/*设置网关状态函数*/
void setGWState( GWState_e GWStatus);
/*系统复位函数*/
void SystemSoftReset(void);
/*从站复位函数*/
void SlaveStationSoftReset(void);
/*ADC初始化*/
void ADC0_Init( void );
void ConfigFileUpdate(void);
/*初始化EtherCAT相关*/
#if (ADAPTER_SUPPORT_TYPE == ADAPTER_SUPPORT_ETHERCAT) 
GW_InterfaceResult_e InitEtherCAT(void);
#endif
GW_InterfaceResult_e GwGetIDLenth( uint8_t *pucIDCurr, uint8_t *ucIDLenth, 
                                     GWInfoState_e eInfoState, GWFileState_e eFileState);
GW_InterfaceResult_e DiagnoseSlaveManufacturerID(void );
GW_InterfaceResult_e ReadFlashGwDeviceBaseInfo(uint8_t *pucGwDeviceInfoOut, uint16_t ucGwDeviceInfoLengthIn, GwDeviceInfoType_e eReadFlagIn);
void ReadFlashConfigInfo(uint8_t *pucSlaveConfigFileOut, uint8_t ucSlaveTopologyIndexIn, 
                                                   uint16_t *pusConfigInfoLengthOut);

GW_InterfaceResult_e AssembleConfigFile( SlaveConfigControl_t *ptSlaveConfigInfoIn ,uint32_t configIn);

#endif


