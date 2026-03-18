/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  MbCommunication.h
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
#include "GwOptions.h"

#if GW_SLAVE_STATION_COMMUNICATION_METHOD == GW_SLAVE_STATION_COMMUNICATION_MODBUS_485_RTU    

#ifndef _MB_COMMUNICATION_H_
#define _MB_COMMUNICATION_H_

/******************************************************************
*                             头文件                              *
******************************************************************/
#include <stdint.h> 
#include "ComTypes.h"
#include "Scan.h"

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
#define NO_INFO    ( 0 )  /*没有数据*/
/* 读写寄存器数据区 */
#define MAX_MODBUS_RTU_REG_COUNT ( 64 ) /* 一次读写的最大寄存器个数 */
#define MAX_MODBUS_RTU_COIL_COUNT ( 64 )  /* 一次读写的最大线圈个数 */
#define DOWN_DATA_COIL_START_ID_REG_ADDRESS   ( 9 ) /* 下行业务数据线圈起始 ID寄存器 地址*/
#define RTU_INIT_READ_HOLD_REG_NUM ( 6 )/*RTU 数据交互信息读取初始化接口读保持寄存器个数*/
#define RTU_SLAVE_DEVICE_BASE_READ_HOLD_REG_NUM ( 1 )/*RTU交互获取从站设备描述文件基本信息读保持寄存器个数*/
#define DOWN_DIGITAL_COIL_STAT_ADDRESS_OFF ( 0 ) /*下行数字量线圈起始地址偏移量*/
#define BASE_INFO_LEN_REG_ADDRESS       (1)  /*基本信息长度的寄存器地址*/
#define DOWN_Analog_REG_STAT_ADDRESS_OFF ( 1 ) /*下行模拟量寄存器起始地址偏移量*/
#define UP_DIGITAL_COIL_STAT_ADDRESS_OFF ( 2 ) /*上行数字量线圈起始地址偏移量*/
#define UP_Analog_REG_STAT_ADDRESS_OFF ( 3 ) /*上行模拟量寄存器起始地址偏移量*/
#define WARN_DIGITAL_COIL_STAT_ADDRESS_OFF ( 4 ) /*告警数字量线圈起始地址偏移量*/
#define DIGNOSE_Analog_REG_STAT_ADDRESS_OFF ( 5 ) /*诊断模拟量寄存器起始地址偏移量*/
/*读写文件子请求个数 宏定义*/
#define MBM_READ_FILE_SUB_REQ    1 /*写文件子请求个数*/
/*从站信息文件号记录号定义*/
#define SLAVE_INFO_FILE_NUM     ( 0 )
#define SLAVE_BASE_INFO_RECORD_NUM     ( 0 )
#define SLAVE_CONFIG_INFO_RECORD_NUM   ( 1 )
#define SLAVE_DOWN_DIGITAL_INFO_RECORD_NUM   ( 2 )
#define SLAVE_DOWN_ANALOG_INFO_RECORD_NUM   ( 3 )
#define SLAVE_UP_DIGITAL_INFO_RECORD_NUM   ( 4 )
#define SLAVE_UP_ANALOG_INFO_RECORD_NUM   ( 5 )
#define SLAVE_WARN_DIGITAL_INFO_RECORD_NUM   ( 6 )
#define SLAVE_DIAGNOSE_ANALOG_INFO_RECORD_NUM   ( 7 )

/*读保持寄存器ID*/
#define SLAVE_BASE_INFO_LENGTH_ADDR (1)     /* 从站基本信息长度 */
#define SLAVE_CONFIG_INFO_LENGTH_ADDR   (2)     /* 从站配置信息长度 */
#define DOWN_DIGITAL_DATA_LENGTH_ADDR (3)     /* 下行业务数据(数字量)的长度 */
#define DOWN_ANALOG_DATA_LENGTH_ADDR    (4)     /* 下行业务数据(模拟量)的长度 */
#define UP_DIGITAL_DATA_LENGTH_ADDR (5) /* 上行业务数据(数字量)的长度 */
#define UP_ANALOG_DATA_LENGTH_ADDR  (6) /* 上行业务数据 (模拟量)的长度 */
#define WARN_DIGITAL_INFO_LENGTH_ADDR    (7) /* 告警数据(数字量)的长度 */
#define DIAGNOSE_ANALOG_INFO_LENGTH_ADDR    (8) /* 诊断数据(模拟量)的长度 */

/*从站信息文件号记录号定义*/
#define READ_SLAVE_INFO_FILE_NUM     ( 0 )     
#define READ_SLAVE_BASE_INFO_RECORD_NUM     ( 0 )           
#define READ_SLAVE_CONFIG_INFO_RECORD_NUM_START   ( 1 )     
#define READ_SLAVE_CONFIG_INFO_RECORD_NUM_END     ( 10 )
#define READ_SLAVE_DOWN_DIGITAL_INFO_RECORD_NUM_START   ( 11 ) 
#define READ_SLAVE_DOWN_DIGITAL_INFO_RECORD_NUM_END   ( 20 )
#define READ_SLAVE_DOWN_ANALOG_INFO_RECORD_NUM_START   ( 21 )
#define READ_SLAVE_DOWN_ANALOG_INFO_RECORD_NUM_END   ( 32 )
#define READ_SLAVE_UP_DIGITAL_INFO_RECORD_NUM_START   ( 31 ) 
#define READ_SLAVE_UP_DIGITAL_INFO_RECORD_NUM_END   ( 40 )
#define READ_SLAVE_UP_ANALOG_INFO_RECORD_NUM_START   ( 41 ) 
#define READ_SLAVE_UP_ANALOG_INFO_RECORD_NUM_END   ( 50 )
#define READ_SLAVE_WARN_DIGITAL_INFO_RECORD_NUM_START   ( 51 )  
#define READ_SLAVE_WARN_DIGITAL_INFO_RECORD_NUM_END   ( 60 )
#define READ_SLAVE_DIAGNOSE_ANALOG_INFO_RECORD_NUM_START   ( 61 ) 
#define READ_SLAVE_DIAGNOSE_ANALOG_INFO_RECORD_NUM_END   ( 70 )

/*定义存储从站信息地址大小*/
#define SLAVE_INFO_ADDRESS_ARRAY_SIZE      ( SLAVE_DIAGNOSE_ANALOG_INFO_RECORD_NUM + 1 )
/*信息内容总长度大小*/
#define INFO_TOTAL_LEN_SIZE ( 2 )
#define BYTE_TWO             ( 2 )


#define SLAVERESET_WRITECOILS_STARTID   ( 0 )      /*从站初始化指示，写线圈起始ID*/
#define UPGRADE_WRITECOILS_STARTID           ( 1 )      /* 从站升级指示 线圈起始地址*/
#define NEXT_ALLOC_PREPARE_WRITECOILS_STARTID ( 2 )     /* 下一个从站站号分配准备指示 线圈起始地址*/
#define NEXT_ALLOC_FINISH__WRITECOILS_STARTID ( 3 )      /* 下一个从站站号分配结束指示 线圈起始地址*/
#define SLAVEINDICATE_WRITECOILS_COUNT      ( 1 )      /*从站指示，写线圈个数*/

#define SLAVE_LINK_STATUS_CONNECTED      (0)  /*从站为连接状态*/
#define SLAVE_LINK_STATUS_DISCONNECTED   (1)  /*从站为断开状态*/

/* 从站正常连接时的丢失时间定义*/
#define SLAVE_DISCONNECT_TIME_NONE (0)

/******************************************************************
*                           数据类型                              *
******************************************************************/
/* 从站业务数据发送、接收控制信息 */
typedef struct
{
    uint8_t ucSlaveStationID; /* 从站编号 */
    uint8_t ucReserve[3]; /* 保留3个字节 */
    uint16_t usDownBusinessCoilID; /* 下行业务数字量起始ID*/
    uint16_t usDownBusinessRegID; /* 下行业务模拟量起始ID*/
    uint16_t usUpBusinessCoilID; /* 上行业务数字量起始ID*/
    uint16_t usUpBusinessRegID; /* 上行业务模拟量起始ID*/
    uint16_t usWarnCoilID; /* 告警超始ID*/
    uint16_t usDiagnosisRegID; /* 诊断信息起始ID*/
} Modbus485RtuControlInfo_t;

/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
GW_InterfaceResult_e Modbus485RtuGetInteractiveInfoAndInit( uint8_t ucSlaveTopologyIndexIn );
GW_InterfaceResult_e Modbus485RtuConfigSlaveStation(const uint8_t ucSlaveTopologyIndexIn, uint8_t *pucSlaveConfigFileIn);
GW_InterfaceResult_e Modbus485RtuGetSlaveBaseInfo (uint8_t ucSlaveTopologyIndexIn, uint8_t *pucDeviceBuffOut, uint16_t ucDeviceBuffLengthIn);
GW_InterfaceResult_e Modbus485RtuDownDataHandle (uint8_t ucSlaveTopologyIndexIn, ScanDataType_e eDataTypeIn, uint8_t *pucDownWarnExistOut);
GW_InterfaceResult_e Modbus485RtuUpDataHandle (uint8_t ucSlaveTopologyIndexIn, ScanDataType_e eDataTypeIn, ScanDataStatus_e *peUpDataUpdatedOut, uint8_t *pucWarnExistOut);
GW_InterfaceResult_e Modbus485RtuOperationInstruction (uint8_t ucSlaveTopologyIndexIn, SlaveOperationInstruction_e eOperationInstruction);
GW_InterfaceResult_e  Modbus485RtuGetSlaveInfo (uint8_t ucSlaveTopologyIndexIn, uint8_t *pucDeviceBuffOut, 
                      uint16_t ucDeviceBuffLengthIn,uint8_t ucStartNumRegsIn,uint8_t ucRegAddressIn);
void ClearData(void);
#endif

#endif

