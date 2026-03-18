/******************************************************************
*版权所有 (C)2012, 南京埃润技术技术有限公司
*
*文件名称:  MbsInteractive.h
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

#ifndef _MBS_INTERACTIVE_H
#define  _MBS_INTERACTIVE_H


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
/*站号分配网关请求帧大小*/
#define STATION_ALLOC_REQ_FRAME_SIZE    ( 5 )
/*站号分配从站响应帧大小*/
#define STATION_ALLOC_RESP_FRAME_SIZE    ( 13 )
/*从站分配响应偏移地址*/
#define SLAVE_STATIOM_NUM_ALLOC_REQ_OFF ( 1 )
/*从站站号分配结果偏移地址*/
#define SLAVE_STATIOM_NUM_ALLOC_RESULT_OFF ( 2 )
/*站号分配请求*/
#define STATION_NUM_ALLOC_REQ  ( 0x01 )
/*从站站号分配响应*/
#define SLAVE_STATIOM_NUM_ALLOC_REQ ( 0x01 )
/*从站站号分配成功*/
#define SLAVE_STATIOM_NUM_ALLOC_SUCCED ( 0x01 )
/*存在终端电阻*/
#define SLAVE_STATIOM_NUM_ALLOC_TERMINAL_RESISTANCE   ( 0x02 )
/*网关ID 不符合，从站分配失败*/
#define SLAVE_STATIOM_NUM_ALLOC_ERROR_GW_ID_ILLEGAL ( 0x03 )
/*站号不符合要求，从站分配失败*/
#define SLAVE_STATIOM_NUM_ALLOC_ERROR_STATION_NUM_ILLEGAL ( 0x04 )
/*请求类型错误，从站分配失败*/
#define SLAVE_STATIOM_NUM_ALLOC_ERROR_REQ_TYPE_ILLEGAL ( 0x05 )
/*站号不符合要求，从站分配失败*/
#define SLAVE_STATIOM_NUM_ALLOC_ERROR_INIT_MODBUS485_ERROR ( 0x06 )
/* 请求CRC校验失败 */
#define SLAVE_STATIOM_NUM_ALLOC_ERROR_REQUEST_CRC   (0x07)
/*站号分配超时时间*/
#define SLAVE_STATION_NUM_ALLOC_TIMEOUT  ( 2000 )  /*1000 ticks 约1秒*/
/*终端电阻存在标记*/
#define TERMINAL_RESISTANCE_EXIST         ( 0x02 )
/*从站分配多发一次消息*/
#define SEND_MORE   ( 1 )
/*站号分配发送消息最大值*/
#define SLAVE_ALLOC_STATION_NUM_MAX    ( MAX_SLAVE_STATION_COUNT + SLAVE_START_STATION_NUM )







/******************************************************************
*                           数据类型                              *
******************************************************************/

/******************************************************************
*                           全局变量声明                          *
******************************************************************/

/******************************************************************
*                         全局函数声明                            *
******************************************************************/
GW_InterfaceResult_e StationNumberAlloc ( uint8_t ucStationNumberIn);
GW_InterfaceResult_e ConfigSlaveStation(const uint8_t ucSlaveTopologyIndexIn, uint8_t *pucSlaveDeviceInfoIn);
GW_InterfaceResult_e GetSlaveBaseInfo (uint8_t ucSlaveTopologyIndexIn, uint8_t *pucDeviceBuffOut, uint16_t ucDeviceBuffLengthIn);
GW_InterfaceResult_e SlaveStationDownHandle (uint8_t ucSlaveTopologyIndexIn, uint8_t *pucDownWarnExistOut);
GW_InterfaceResult_e SlaveStationUpHandle (uint8_t ucSlaveTopologyIndexIn, ScanDataStatus_e *peUpDataUpdatedOut, uint8_t ucDownWarnExistIn);
GW_InterfaceResult_e SlaveStationOpertationInstruction(uint8_t ucSlaveTopologyIndexIn, SlaveOperationInstruction_e eOperationInstruction);
GW_InterfaceResult_e EtherCATSlaveUpDiagnose(uint8_t ucSlaveTopologyIndexIn, ScanDataStatus_e *peUpDataUpdatedOut);
#endif


