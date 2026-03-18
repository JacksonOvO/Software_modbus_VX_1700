/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  HModbusOptimize.h
*文件标识:
*内容摘要:
*其它说明:
*当前版本:
*作    者: weiguangyu we031
*完成日期:  2014/7/29
*
*修改记录1:
*    修改日期:
*    版 本 号:
*    修 改 人:
*    修改内容:
******************************************************************/
#ifndef __HMODBUSOPTIMIZE_H__
#define __HMODBUSOPTIMIZE_H__

/******************************************************************
*                             头文件                              *
******************************************************************/
#include "MbCommunication.h"
#include "Scan.h"
#include "ComTypes.h"

#pragma once 

/******************************************************************
*                            常量                                 *
******************************************************************/

/******************************************************************
*                           宏定义                                *
******************************************************************/
#define OPTIMIZE_SPACE_SIZE (1024*4) /*优化数据区大小定义:4K*/
#define LOCAL_DATA_SIZE (256)/*本地数据区大小*/
/*动态优化开关状态定义*/
#define SWITCH_ON (1) /*开关打开*/
#define SWITCH_OFF (0)    /*开关关闭*/

/*向从站1发送请求帧1标志定义*/
#define FIRST_FRAME (1) /*向从站发送第一条请求帧*/
#define NOT_FIRST_FRAME (0)

/*首次同步从站1的下行周期数据定义*/
#define FIRST_UPDATA (1) /*首次同步*/
#define NOT_FIRST_UPDATA (0)
/*最大优化分组个数*/
#define MAX_GROUP_COUNT  (4)

/*OptmizeGroup请求帧及响应帧长度定义*/
#define FRAME_LENGTH (255)
/*DMA接收等待时间*/
#define MODBUS_OPTIMIZE_DMA_RECEIVE_TIMEOUT (100)
/* 一个Modbus寄存器中的字节数,2 */
#define MODBUS_OPTIMIZE_REGISTER_BYTE_COUNT     (2)
#define MODBUS_OPTIMIZE_BIT_TOO_BYTE  (7)/*bit转字节*/
/*告警功能码定义*/
#define READ_COIL_FUNC_CODE_WARN (0x41) /*读线圈告警功能码*/
#define WRITE_COIL_FUNC_CODE_WARN (0x4F) /*写线圈告警功能码*/
#define READ_REGISTER_FUNC_CODE_WARN (0x43) /*读寄存器告警功能码*/
#define WRITE_REGISTER_FUNC_CODE_WARN (0x50) /*写寄存器告警功能码*/
#define READ_COIL_FUNC_CODE (0x01)    /*读线圈功能码*/
#define WRITE_COIL_FUNC_CODE (0x0F) /*写线圈功能码*/
#define READ_REGISTER_FUNC_CODE (0x03) /*读寄存器功能码*/
#define WRITE_REGISTER_FUNC_CODE (0x10) /*写寄存器功能码*/


#define  MODBUS_OPTIMIZE_CRC16_NOERR    (0)

/*H-Modbus优化请求帧响应帧初始化相关宏定义*/
#define BIT_NUMB (8) /*一个字节byte的bit个数*/
#define READ_COIL_REQUEST_FRAME_LENGTH (8) /*读线圈请求帧长度*/
#define READ_COIL_REQUEST_FRAME_DATA_LENGTH (0) /*读线圈请求帧请求数据长度*/
#define WRITE_COIL_RESPONCE_FRAME_LENGTH (8) /*写线圈响应帧长度*/
#define WRITE_COIL_RESPONCE_FRAME_DATA_LENGTH (0) /*写线圈响应帧响应数据长度*/
#define READ_REGISTER_REQUEST_FRAME_LENGTH (8) /*读寄存器请求帧长度*/
#define READ_REGISTER_REQUEST_FRAME_DATA_LENGTH (0) /*读寄存器请求帧请求数据长度*/
#define WRITE_REGISTER_RESPONCE_FRAME_LENGTH (8) /*写寄存器响应帧长度*/
#define WRITE_REGISTER_RESPONCE_FRAME_DATA_LENGTH (0) /*写寄存器响应帧响应数据长度*/

#define MODBUS_SLAVE_STARION_AND_CRC_BYTE_NUMB (3) /*业务数据帧中站号+CRC校验码总的字节数*/
#define READ_COIL_REGISTER_PDU_EXCEPT_DATA_NUMB (2) /*HModbus协议读线圈/寄存器PDU单元除请
                                                                                        求数据外的其他部分所占字节数*/
#define WRITE_COIL_REGISTER_PDU_EXCEPT_DATA_NUMB (6) /*HModbus协议写线圈/寄存器PDU单元除请
                                                                                        求数据外的其他部分所占字节数*/
#define REQUEST_FRAME_DATA_OFFSET (7)/*写线圈或寄存器请求帧中业务数据在帧中的偏移量*/


/*函数入参判断宏定义*/
#ifndef MODBUS_OPTIMIZE_NULL_CHECK
#define  MODBUS_OPTIMIZE_NULL_CHECK(FuncPara)  if (NULL == FuncPara) \
                                   { \
                                       return E_OPTIMIZE_HMODBUS_PARA_NULL; \
                                    } 
#endif


/******************************************************************
*                           数据类型                              *
******************************************************************/  
typedef enum
{
    E_OPTIMIZE_HMODBUS_ERR_NONE = 0,/*无错误*/
    E_OPTIMIZE_HMODBUS_PARA_NULL,/*参数空*/
    E_OPTIMIZE_HMODBUS_PARA_ERR,/*参数错*/
    E_OPTIMIZE_HMODBUS_FUNC_CODE,/*功能码错*/
    E_OPTIMIZE_HMODBUS_SLAVE1_FRAME1_PACKAGE,/*首帧组装失败*/
    E_OPTIMIZE_HMODBUS_REU_RES_FRAME_COUNT_ZERO,/*HModbusData的请求帧和响应帧格式都为0*/
    E_OPTIMIZE_HMODBUS_RECIVE_TIMEOUT,/*主站接收从站响应超时*/
    E_OPTIMIZE_HMODBUS_RESPONCE_CONTENT,/*从站响应内容错*/
    E_OPTIMIZE_HMODBUS_REQUEST_FRAME_PACKAGE,/*请求帧组装失败*/
    E_OPTIMIZE_HMODBUS_OPTIMIZE_SPACE_ASSIGN,/*优化空间分配失败*/
    
    E_OPTIMIZE_HMODBUS_BUTT
}PLC_HmodbusOptimize_e;


/*从站单个Group优化控制结构体定义*/
typedef struct
{
    uint16_t usStartID; /*读写线圈起始ID*/
    uint16_t usCount; /*读写线圈或寄存器个数*/
    uint8_t ucFunctionCode;/*功能码*/
    uint8_t ucResevered[3]; /*保留字节*/
    uint8_t *pucFrameReq;   /*业务数据请求帧指针*/   
    uint8_t *pucFrameRsp;   /*业务数据响应帧指针*/
    uint8_t ucFrameReqLength;   /*业务数据请求帧长度*/
    uint8_t ucFrameReqDataLength;   /*业务数据请求帧业务数据长度*/
    uint8_t ucFrameRspLength;   /*业务数据请求帧长度*/
    uint8_t ucFrameRspDataLength;   /*业务数据响应帧业务数据长度*/
    
} OptmizeGroup_t;

/*从站优化控制结构体定义*/
typedef struct
{
    uint8_t ucSlaveStationID; /* 从站编号*/
    uint8_t ucResevered; /*保留字节*/
    uint16_t usGroupCount;/*分组个数*/
    OptmizeGroup_t *ptOptmizeGroup; /*从站优化使用数据区在内存中的起始地址*/
} OptmizeControl_t;


/******************************************************************
*                         全局变量定义                            *
******************************************************************/

/******************************************************************
*                          局部函数声明                            *
******************************************************************/

/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
void HModbusOptimizeInit(void);
PLC_HmodbusOptimize_e SlaveOptimizeInfoPerpare(OptmizeControl_t *ptOptmizeControlInfoIn, SlaveStationControl_t *ptSlaveControlIn,
                                    uint8_t *pucOptmizeSpaceAddressIn);

PLC_HmodbusOptimize_e SingleSlaveHModbusOptimizeInit(uint8_t ucSlaveIndIn,OptmizeControl_t *ptOptmizeControlInfoIn,uint8_t **pucOptmizeSpaceAddressInOut);
PLC_HmodbusOptimize_e OptmizeGroupInfoPerpare(uint8_t ucSlaveIndIn,SlaveStationControl_t *ptSlaveControlIn,
                                                           OptmizeGroup_t *ptOptmizeGroupIn,uint16_t usGroupCountIn);
PLC_HmodbusOptimize_e SingleOptmizeGroupInit(OptmizeGroup_t *ptOptmizeGroupIn);
PLC_HmodbusOptimize_e RequestReponseFrameInit(uint8_t ucSlaveStationIDIn,OptmizeGroup_t *ptOptmizeGroupIn,uint8_t **pucOptmizeSpaceAddressInOut);
PLC_HmodbusOptimize_e HModBusCyclicDataCommcationOptimize(uint8_t ucCurrentSlaveIndexIn, uint8_t ucCurrentOptimizeIndexIn, 
                                uint8_t *pucNextSlaveIndexOut, uint8_t *pucNextOptimizeIndexOut, OptmizeGroup_t **pptOptimizeGroupOut);
PLC_HmodbusOptimize_e ReqFramePackage(uint8_t *ptHModbusDataIn, OptmizeGroup_t *ptOptmizeGroupIn);
PLC_HmodbusOptimize_e RespFrameAnalysis(uint8_t *pucHModbusDataIn, OptmizeGroup_t *ptOptmizeGroupIn,uint8_t *pucUpWarnExistOut);
PLC_HmodbusOptimize_e Htonl(uint8_t *pubRegBuffer, uint16_t usNRegs);
void OptimizeScanSlaveStation(void);
void FindOptimizeGroup(uint8_t ucCurrentSlaveIndexIn, uint8_t ucCurrentOptimizeIndexIn, uint8_t *pucNextSlaveIndexOut, 
                                uint8_t *pucNextOptimizeIndexOut, OptmizeGroup_t **ptOptimizeGroupOut);

void PrepareOptimizeModbusData(uint8_t ucCurrentSlaveIndexIn, uint8_t ucCurrentOptimizeIndexIn, uint8_t **pucModbusDataOut);
PLC_HmodbusOptimize_e UpdateSlaveUpDataToLocalData(uint8_t ucCurrentSlaveIndexIn, uint8_t ucCurrentOptimizeIndexIn, uint8_t *pucModbusDataIn);
GW_InterfaceResult_e SlaveStationDiagnosisHandle (uint8_t ucSlaveTopologyIndexIn, ScanDataStatus_e *peUpDataUpdatedOut);
GW_InterfaceResult_e SlaveStationWarnHandle (uint8_t ucSlaveTopologyIndexIn, ScanDataStatus_e *peUpDataUpdatedOut);
void SlaveStationClearWarn (uint8_t ucSlaveTopologyIndexIn, ScanDataStatus_e *peUpDataUpdatedOut);
static PLC_HmodbusOptimize_e CalcAnalogInfoRegisterCount(uint8_t ucSlaveIndIn,AnalogInfo_t *pAnalogInfoIn,uint8_t ucAnalogDataCountIn,uint16_t *pusRegisterCountOut);
#endif
